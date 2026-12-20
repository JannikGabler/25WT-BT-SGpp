// WP-138: costs of the data layer. (1) Cache hits with a shared_ptr family in the key vs. a raw pointer.
// (2) SG quadrature weights: today's per-call table vs. one batch on a global weight cache (warm / cold).
// (3) Time of the largest rows (what a barrier in front of the tensor-grid loop would cost).
#include <omp.h>
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <memory>
#include <sgpp/combigrid/miscellaneous/data_contexts/quadrature_weight_table.hpp>
#include <sgpp/combigrid/miscellaneous/shared_cache/shared_cache.hpp>
#include <sgpp/combigrid/miscellaneous/sparse_grid_nodes/sparse_grid_node_handler.hpp>
#include <sgpp/combigrid/node_families/equidistant_nodes.hpp>
#include <sgpp/combigrid/node_families/second_type_chebyshev_nodes.hpp>
#include <sgpp/combigrid/tools/parallel/parallel_exception_capture.hpp>
#include <sgpp_combigrid.hpp>
#include <vector>
using namespace sgpp;
using namespace sgpp::combigrid;

struct RawKey {
  const NodeFamily* family; GPCntType nInner; bool boundary;
  bool operator==(const RawKey&) const = default;
};
struct OwningKey {  // equality: same object or (slow path) virtual ==
  std::shared_ptr<const NodeFamily> family; GPCntType nInner; bool boundary;
  bool operator==(const OwningKey& o) const {
    return nInner == o.nInner && boundary == o.boundary && (family == o.family || *family == *o.family);
  }
};
struct Hash {  // counts only: a program uses few families
  template <typename K> size_t operator()(const K& k) const noexcept {
    return (size_t{k.nInner} * 2 + k.boundary) * 0x9E3779B97F4A7C15ull;
  }
};
struct Policy {
  static constexpr size_t MIN_COST_FOR_CONCURRENCY = 4096;
  template <typename K> static size_t cost(const K& k) noexcept { return k.nInner + 2; }
  template <typename K> static size_t valueBytes(const K& k) noexcept { return cost(k) * 8; }
  template <typename K> bool isRetained(const K&) const { return true; }
};
template <typename K> using Cache = misc::SharedCache<K, std::vector<double>, Hash, Policy>;

template <typename F>
double rawUsPerCall(const F& f, const double ms = 8) {
  std::vector<double> t;
  for (int rep = 0; rep < 15; rep++) {
    const auto t0 = std::chrono::steady_clock::now();
    size_t n = 0;
    do { f(); n++; } while (std::chrono::steady_clock::now() - t0 < std::chrono::duration<double, std::milli>(ms));
    t.push_back(std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - t0).count() / n);
  }
  std::ranges::sort(t);
  return t[t.size() / 2];
}

/// Without the cost of the clock reads (steady_clock = HPET here, about 1.9 us)
template <typename F>
double usPerCall(const F& f, const double ms = 8) {
  static const double clock = rawUsPerCall([] { asm volatile("" : : : "memory"); });
  return rawUsPerCall(f, ms) - clock;
}

/// The weights of all (dim, lvl) as handles + pointers: one batch over the distinct keys
template <typename K>
struct Table {
  std::vector<typename Cache<K>::Handle> rows;
  std::vector<const double*> ofSlot;
  template <typename MakeFamily>
  Table(Cache<K>& cache, const SparseGrid& sg, const MakeFamily& fam) {
    const auto& nodes = sg.getSGNodeHandler();
    const auto& ca = sg.getCoreAttributes();
    std::vector<K> keys;
    std::vector<uint32_t> rowOfSlot;
    rowOfSlot.reserve(nodes.nSlots());
    std::vector<int64_t> rowOfLine(nodes.lines().size() * 2, -1);
    for (size_t dim = 0; dim < nodes.nDim(); dim++) {
      for (LvlType lvl = 0; lvl <= nodes.maxLvl(dim); lvl++) {
        const bool b = lvl >= ca.getBoundaryLevelOffset();
        int64_t& row = rowOfLine[2 * nodes.unitLineIdx(dim, lvl) + b];
        if (row < 0) { row = keys.size(); keys.push_back(K{fam(dim), nodes.nNodes(dim, lvl) - (b ? 2 : 0), b}); }
        rowOfSlot.push_back(row);
      }
    }
    rows = cache.getOrGenerate(keys, [](const K& k, size_t) {
      std::vector<double> w(k.nInner + (k.boundary ? 2 : 0));
      k.family->getQuadRule(w.size(), k.boundary)->genWeightsInplace(w);
      return w;
    });
    ofSlot.reserve(rowOfSlot.size());
    for (const uint32_t r : rowOfSlot) ofSlot.push_back(rows[r]->value.data());
  }
};

int main() {
  const int nThreads = omp_get_max_threads();
  std::printf("threads %d\n%-22s %12s %12s %12s %12s %12s\n", nThreads, "grid (us per table)", "today", "raw, hit", "owning, hit", "own., cold", "whole quad()");
  struct C { const char* nodes; size_t d; LvlType L; LvlType b; };
  const SourceFunc one([](const base::DataVector& x) { return x[0]; });
  for (const C c : {C{"cc", 1, 0, 0}, C{"cc", 2, 1, 0}, C{"equi", 2, 1, 0}, C{"cc", 2, 4, 0}, C{"cc", 5, 4, 0}, C{"cc", 10, 4, 0}, C{"equi", 20, 4, 1}, C{"cc", 100, 2, 1}, C{"cc", 2, 12, 0}}) {
    CompleteSGGenInstr gi(c.L, c.d);
    gi.setNodeFamily(c.nodes[0] == 'c' ? getClenshawCurtisNodes() : getEquidistantNodes());
    gi.setLvl2GPCntFunc(doublingLvl2GPCntFunction);
    gi.setBoundaryLevelOffset(c.b);
    const SparseGrid sg(gi);
    Cache<RawKey> raw{Policy{}};
    Cache<OwningKey> own{Policy{}};
    const std::shared_ptr<const NodeFamily> f(std::shared_ptr<void>(), gi.getNodeFamilyForDim(0));
    const auto rawF = [&](size_t dim) { return static_cast<const NodeFamily*>(sg.getCoreAttributes().getNodeFamilyForDim(dim)); };
    const std::shared_ptr<const NodeFamily> f2 = std::shared_ptr<const NodeFamily>(new node_families::EquidistantNodes());
    const std::shared_ptr<const NodeFamily> owned = c.nodes[0] == 'c' ? std::shared_ptr<const NodeFamily>(new node_families::SecondTypeChebyshevNodes()) : f2;
    const std::vector<std::shared_ptr<const NodeFamily>> fams(c.d, owned);
    const auto ownF = [&](size_t dim) { return fams[dim]; };
    double sink = 0;
    const double today = usPerCall([&] {
      const misc::QuadWeightTable t(sg);
      tools::parallel::ParallelExceptionCapture ex;
#pragma omp parallel num_threads(nThreads)
      t.computeAllRows(ex);
      sink += t.weights(0, 0)[0];
    });
    const double rawHit = usPerCall([&] { const Table<RawKey> t(raw, sg, rawF); sink += t.ofSlot[0][0]; });
    const double ownHit = usPerCall([&] { const Table<OwningKey> t(own, sg, ownF); sink += t.ofSlot[0][0]; });
    const double cold = usPerCall([&] { own.clear(); const Table<OwningKey> t(own, sg, ownF); sink += t.ofSlot[0][0]; });
    const double quad = usPerCall([&] { sink += quadrature(one, sg); });
    char name[64];
    std::snprintf(name, sizeof name, "%s d%zu L%u b%u", c.nodes, c.d, c.L, c.b);
    std::printf("%-22s %12.3f %12.3f %12.3f %12.3f %12.3f%s\n", name, today, rawHit, ownHit, cold, quad, sink == 42 ? "!" : "");
  }
  std::printf("\nlargest rows, 1 thread each (ms):");
  for (const unsigned l : {14u, 16u, 18u, 20u}) {
    std::vector<double> w((2u << l) + 1);
    std::printf("  cc L%u %.2f", l, usPerCall([&] { getClenshawCurtisNodes()->getQuadRule(w.size(), true)->genWeightsInplace(w); }, 1) / 1000);
  }
  std::printf("\n");
}
