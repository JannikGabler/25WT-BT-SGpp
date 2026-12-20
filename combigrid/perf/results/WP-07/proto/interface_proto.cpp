// WP-07 checkpoint: prototypes of the interface options on top of an unchanged library snapshot.
// Build + run: run.sh. Prints ns / us per call (median of repeated samples).
//
// P  "prepared method": a virtual returns, for a node line + boundary choice, a shared
//    InterpolationMethod that holds the weights; no new evaluation overloads.
// O  "opaque data": the method returns a data object, passed to a new basisValues overload.
// Fetch: single key per virtual call, or one batch per operator call.
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <functional>
#include <memory>
#include <optional>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/miscellaneous/data_scratches/global_interpolation_scratch.hpp>
#include <sgpp/combigrid/miscellaneous/operators/value_types/scalar_values.hpp>
#include <sgpp/combigrid/miscellaneous/shared_cache/shared_cache.hpp>
#include <sgpp/combigrid/node_cache/node_line_key_hash.hpp>
#include <sgpp/combigrid/operators/global_interpolation/global_interpolation.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/getters/barycentric_formula_getter.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/tools/data_vector/normalization.hpp>
#include <sgpp/combigrid/tools/numerics/compensated_sum_tools.hpp>
#include <sgpp/combigrid/tools/operators/global_interpolation/interpolation_methods/default_methods/barycentric_formula.hpp>
#include <sgpp/combigrid/tools/operators/weighted_sum/weighted_sum_tools.hpp>
#include <sgpp/combigrid/tools/parallel/parallel_exception_capture.hpp>
#include <vector>

#include "../../../../benchmarks/perf/perf_problems.hpp"

namespace cg = sgpp::combigrid;
namespace perf = sgpp::combigrid::perf;
using sgpp::base::DataVector;
using Clock = std::chrono::steady_clock;

// ---------------------------------------------------------------------------- cache
struct CompactKey {  // (family, inner count, boundary choice)
  const cg::NodeFamily* family = nullptr;
  cg::GPCntType nInner = 0;
  bool boundary = false;
  bool operator==(const CompactKey&) const = default;
};
struct CompactHash {
  size_t operator()(const CompactKey& k) const noexcept {
    return (reinterpret_cast<size_t>(k.family) ^ (size_t{k.nInner} << 1 | k.boundary)) *
           0x9E3779B97F4A7C15ULL;
  }
};
struct LineKey {  // the node line's key + boundary choice
  cg::NodeLineKey line;
  bool boundary = false;
  bool operator==(const LineKey&) const = default;
};
struct LineHash {
  size_t operator()(const LineKey& k) const noexcept {
    return cg::NodeLineKeyHash()(k.line) * 2 + k.boundary;
  }
};
size_t inner(const CompactKey& k) { return k.nInner; }
size_t inner(const LineKey& k) { return k.line.nInnerNodes; }
template <typename Key>
struct Policy {
  static constexpr size_t MIN_COST_FOR_CONCURRENCY = 1 << 14;
  static size_t cost(const Key& k) noexcept { return inner(k) * inner(k); }
  static size_t valueBytes(const Key& k) noexcept { return inner(k) * 8; }
  bool isRetained(const Key&) const { return true; }
};

// ---------------------------------------------------------------------------- method
void evaluate(const double pos, const std::span<const double> nodes, const double* const w,
              const std::span<double> out) {
  double denominator = 0.0;
  for (size_t i = 0; i < nodes.size(); i++) {
    out[i] = w[i] / (pos - nodes[i]);
    denominator += out[i];
  }
  for (double& v : out) v /= denominator;
}

class Prepared : public cg::InterpolationMethod {  // option P: the cached value itself
 public:
  Prepared() = default;
  explicit Prepared(std::vector<double> w) : w_(std::move(w)) {}
  double interpolate(double, std::span<const double>, std::span<const double>) const override {
    return 0;
  }
  void basisValues(const double pos, const std::span<const double> nodes,
                   const std::span<double> out) const override {
    if (!hasTrivialBasisValues(pos, nodes, out)) evaluate(pos, nodes, w_.data(), out);
  }

 private:
  std::vector<double> w_;
};

struct Opaque {  // option O
  virtual ~Opaque() = default;
  std::vector<double> w;
};
class WithOverload : public Prepared {
 public:
  virtual void basisValues(const double pos, const std::span<const double> nodes,
                           const Opaque* const data, const std::span<double> out) const {
    if (!hasTrivialBasisValues(pos, nodes, out)) evaluate(pos, nodes, data->w.data(), out);
  }
};

template <typename Key, typename Hash>
using Cache = cg::misc::SharedCache<Key, Prepared, Hash, Policy<Key>>;
auto& compactCache = *new Cache<CompactKey, CompactHash>({});
auto& lineCache = *new Cache<LineKey, LineHash>({});

using Method = std::shared_ptr<const cg::InterpolationMethod>;

Prepared generate(const cg::NodeLine& line, const bool boundary) {
  return Prepared(cg::tools::barycentricFormulaWeights(line.nodes(boundary)));
}
Method prepareOne(const cg::NodeLine& line, const bool boundary) {  // the virtual, one line
  const CompactKey key{line.key().nodeFamily, line.key().nInnerNodes, boundary};
  auto item = std::move(compactCache.getOrGenerate(
      {&key, 1}, [&](const CompactKey&, size_t) { return generate(line, boundary); })[0]);
  const cg::InterpolationMethod* const method = &item->value;
  return Method(std::move(item), method);
}
Method prepareOneLineKey(const cg::NodeLine& line, const bool boundary) {
  const LineKey key{line.key(), boundary};
  auto item = std::move(lineCache.getOrGenerate(
      {&key, 1}, [&](const LineKey&, size_t) { return generate(line, boundary); })[0]);
  const cg::InterpolationMethod* const method = &item->value;
  return Method(std::move(item), method);
}
Method prepareOwn(const cg::NodeLine& line, const bool boundary) {  // computed, not cached
  return std::make_shared<const Prepared>(generate(line, boundary));
}

// ---------------------------------------------------------------------------- operator
enum class Fetch { NONE, SINGLE, SINGLE_LINE_KEY, BATCH, OWN_N3, OWN_N5, OWN_N9 };

/// Per slot of the grid its method (owned by handles), fetched once per distinct (line, boundary).
struct MethodTable {
  std::vector<const cg::InterpolationMethod*> ofSlot;
  std::vector<Method> handles;
};
MethodTable fetchMethods(const cg::SparseGrid& sg, const Fetch fetch) {
  const cg::misc::SGNodeHandler& nodes = sg.getSGNodeHandler();
  MethodTable table;
  table.ofSlot.resize(nodes.nSlots());
  std::vector<const cg::InterpolationMethod*> ofLine(2 * nodes.lines().size(), nullptr);
  std::vector<CompactKey> keys;
  std::vector<std::pair<const cg::NodeLine*, uint32_t>> lineOfKey;
  for (size_t dim = 0; dim < nodes.nDim(); dim++) {
    const cg::NodeFamily* const family = sg.getCoreAttributes().getNodeFamilyForDim(dim);
    for (cg::LvlType lvl = 0; lvl <= nodes.maxLvl(dim); lvl++) {
      const size_t n = nodes.unitNodes(dim, lvl).size();
      const uint32_t lineIdx = nodes.unitLineIdx(dim, lvl);
      const cg::NodeLine& line = nodes.lines()[lineIdx];
      const bool boundary = n == line.nStoredNodes();
      const cg::InterpolationMethod*& method = ofLine[2 * lineIdx + boundary];
      if (method == nullptr) {
        method = family->getInterpolationMethod(n);
        if (fetch != Fetch::NONE && method == cg::getBarycentricFormula() && n > 2) {
          const size_t own = fetch == Fetch::OWN_N3   ? 3
                             : fetch == Fetch::OWN_N5 ? 5
                             : fetch == Fetch::OWN_N9 ? 9
                                                      : 0;
          if (fetch == Fetch::BATCH) {
            keys.push_back({line.key().nodeFamily, line.key().nInnerNodes, boundary});
            lineOfKey.push_back({&line, 2 * lineIdx + boundary});
          } else {
            table.handles.push_back(n <= own ? prepareOwn(line, boundary)
                                    : fetch == Fetch::SINGLE_LINE_KEY
                                        ? prepareOneLineKey(line, boundary)
                                        : prepareOne(line, boundary));
            method = table.handles.back().get();
          }
        }
      }
      table.ofSlot[nodes.slotIdx(dim, lvl)] = method;
    }
  }
  if (!keys.empty()) {
    auto items = compactCache.getOrGenerate(keys, [&](const CompactKey& key, const size_t i) {
      return generate(*lineOfKey[i].first, key.boundary);
    });
    for (size_t i = 0; i < keys.size(); i++) {
      const cg::InterpolationMethod* const method = &items[i]->value;
      ofLine[lineOfKey[i].second] = method;
      table.handles.emplace_back(std::move(items[i]), method);
    }
    for (size_t dim = 0; dim < nodes.nDim(); dim++) {
      for (cg::LvlType lvl = 0; lvl <= nodes.maxLvl(dim); lvl++) {
        const uint32_t l = nodes.unitLineIdx(dim, lvl);
        table.ofSlot[nodes.slotIdx(dim, lvl)] =
            ofLine[2 * l + (nodes.unitNodes(dim, lvl).size() == nodes.lines()[l].nStoredNodes())];
      }
    }
  }
  return table;
}

void fill(const DataVector& x, const cg::TensorGridView& tg, const cg::SparseGrid& sg,
          const MethodTable* const table, cg::misc::GlobalInterpScratch& scratch) {
  scratch.basisValues.resize(tg.sumOfGPCntsPerDim());
  size_t offset = 0;
  for (size_t dim = 0; dim < tg.nDim(); dim++) {
    const std::span<const double> nodes = tg.nodesInDim(dim);
    const cg::InterpolationMethod* const method =
        table != nullptr
            ? table->ofSlot[sg.getSGNodeHandler().slotIdx(dim, tg.getLevels()[dim])]
            : sg.getCoreAttributes().getNodeFamilyForDim(dim)->getInterpolationMethod(nodes.size());
    method->basisValues(x[dim], nodes, {scratch.basisValues.data() + offset, nodes.size()});
    scratch.rows.weightsOfDim[dim] = scratch.basisValues.data() + offset;
    offset += nodes.size();
  }
}

/// The SparseGrid operator; @p fetch empty: today's code path.
double interpolateProto(const cg::SourceFunc& f, const DataVector& point, const cg::SparseGrid& sg,
                        const std::optional<Fetch> fetch) {
  const DataVector x = cg::tools::normalizeDataVector(point, sg.getCoreAttributes().getDomain());
  std::optional<MethodTable> table;
  if (fetch) table = fetchMethods(sg, *fetch);
  const size_t nTG = sg.nTG();
  std::vector<double> values(nTG);
  cg::tools::parallel::ParallelExceptionCapture exceptions;
#pragma omp parallel
  {
    auto scratch = exceptions.construct<cg::misc::GlobalInterpScratch>(
        sg.nDim(), sg.getMaxTGSumOverGPCntsPerDim(), size_t{0});
#pragma omp for schedule(dynamic) nowait
    for (size_t i = 0; i < nTG; i++) {
      exceptions.run([&]() {
        fill(x, sg.getUnitTensorGrid(i).tensorGrid, sg, table ? &*table : nullptr, *scratch);
        cg::tools::weighted_sum::setUpIterDims(sg.getDomainTensorGrid(i).tensorGrid, scratch->rows);
        values[i] = cg::tools::weighted_sum::sumOverRows(cg::misc::ScalarValues(f), scratch->rows);
      });
    }
  }
  exceptions.rethrowIfFailed();
  return cg::tools::numerics::compensatedDotProduct<double>(sg.getCoefficients(), values);
}

// ---------------------------------------------------------------------------- measurement
double sink = 0;
template <typename F>
double nsPerCall(F&& f) {
  size_t n = 1;
  double t = 0;
  while (true) {
    const auto t0 = Clock::now();
    for (size_t i = 0; i < n; i++) f();
    t = std::chrono::duration<double, std::nano>(Clock::now() - t0).count();
    if (t > 2e6) break;
    n *= 2;
  }
  std::vector<double> samples;
  for (int s = 0; s < 25; s++) {
    const auto t0 = Clock::now();
    for (size_t i = 0; i < n; i++) f();
    samples.push_back(std::chrono::duration<double, std::nano>(Clock::now() - t0).count() / n);
  }
  std::ranges::nth_element(samples, samples.begin() + 12);
  return samples[12];
}

void perCallTable() {
  std::printf(
      "\n1D, ns per call (cheb1 nodes without boundary)\n%6s %10s %9s %9s %9s %9s %9s %9s\n", "n",
      "generic", "P eval", "O eval", "fetch", "fetch LK", "own", "weights");
  cg::NodeCache& nodeCache = cg::getGlobalNodeCache();
  const WithOverload overload;
  for (const cg::GPCntType n : {3u, 5u, 7u, 9u, 17u, 33u, 65u, 129u}) {
    const cg::NodeLine line = nodeCache.getLine({cg::getFirstTypeChebyshevNodes(), n});
    const auto nodes = line.nodes(false);
    std::vector<double> out(n);
    const Method method = prepareOne(line, false);
    Opaque data;
    data.w = cg::tools::barycentricFormulaWeights(nodes);
    const cg::InterpolationMethod* const generic = cg::getBarycentricFormula();
    const auto use = [&]() { sink += out[0]; };
    std::printf("%6u %10.1f %9.1f %9.1f %9.1f %9.1f %9.1f %9.1f\n", n,
                nsPerCall([&]() { generic->basisValues(0.3141, nodes, out), use(); }),
                nsPerCall([&]() { method->basisValues(0.3141, nodes, out), use(); }),
                nsPerCall([&]() { overload.basisValues(0.3141, nodes, &data, out), use(); }),
                nsPerCall([&]() { sink += prepareOne(line, false).use_count(); }),
                nsPerCall([&]() { sink += prepareOneLineKey(line, false).use_count(); }),
                nsPerCall([&]() { sink += prepareOwn(line, false).use_count(); }),
                nsPerCall([&]() { sink += cg::tools::barycentricFormulaWeights(nodes)[0]; }));
  }
}

void operatorTable() {
  std::printf("\nWhole SparseGrid interpolate, 1 point, warm cache, us per call (%d threads)\n",
              omp_get_max_threads());
  std::printf("%-12s %4s %8s %8s %8s %8s %8s %8s %8s %8s %8s\n", "grid", "nTG", "library", "today",
              "table", "single", "single LK", "batch", "own<=3", "own<=5", "own<=9");
  struct Case {
    const char* nodes;
    size_t d;
    cg::LvlType L;
  };
  for (const Case c :
       {Case{"equi", 1, 0}, Case{"equi", 1, 3}, Case{"equi", 2, 1}, Case{"equi", 3, 2},
        Case{"equi", 2, 3}, Case{"equi", 3, 5}, Case{"equi", 2, 7}, Case{"cheb1", 2, 1},
        Case{"cheb1", 5, 4}, Case{"cheb1", 3, 6}, Case{"cc", 1, 0}, Case{"cc", 2, 1},
        Case{"cc", 3, 3}, Case{"cc", 8, 2}}) {
    const cg::HyperCubeArea domain = perf::shiftedDomain(c.d);
    cg::CompleteSGGenInstr instr(c.L, c.d);
    perf::configure(instr, c.nodes, 0, domain);
    const cg::SparseGrid sg(instr);
    const cg::SourceFunc f(perf::cosProd);
    const DataVector point = perf::randomPoints(domain, 1, 97)[0];
    const double expected = cg::interpolate(f, point, sg);
    std::printf("%-6sd%zu/L%-2u %4zu %8.2f", c.nodes, c.d, c.L, sg.nTG(),
                nsPerCall([&]() { sink += cg::interpolate(f, point, sg); }) * 1e-3);
    for (const std::optional<Fetch> fetch :
         {std::optional<Fetch>(), std::optional(Fetch::NONE), std::optional(Fetch::SINGLE),
          std::optional(Fetch::SINGLE_LINE_KEY), std::optional(Fetch::BATCH),
          std::optional(Fetch::OWN_N3), std::optional(Fetch::OWN_N5),
          std::optional(Fetch::OWN_N9)}) {
      std::printf(" %8.2f",
                  nsPerCall([&]() { sink += interpolateProto(f, point, sg, fetch); }) * 1e-3);
      const double value = interpolateProto(f, point, sg, fetch);
      if (std::memcmp(&value, &expected, 8) != 0) std::printf("(!%.1e)", value - expected);
    }
    std::printf("\n");
  }
}

int main(const int argc, char** argv) {
  if (argc > 1 && std::strcmp(argv[1], "1d") == 0) perCallTable();
  operatorTable();
  return sink == 0.12345;
}
