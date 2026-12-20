// WP-07: stand-alone copies of the SparseGrid interpolate driver on tiny cc grids (16 threads) that
// differ only in how the calling thread stores the method table; which part of it costs time?
// Links against snapshot WP-07-after.
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <optional>
#include <sgpp/combigrid/miscellaneous/data_contexts/interpolation_method_table.hpp>
#include <sgpp/combigrid/miscellaneous/data_scratches/global_interpolation_scratch.hpp>
#include <sgpp/combigrid/tools/data_vector/normalization.hpp>
#include <sgpp/combigrid/tools/numerics/compensated_sum_tools.hpp>
#include <sgpp/combigrid/tools/operators/global_interpolation/global_interpolation_tools.hpp>
#include <sgpp/combigrid/tools/parallel/parallel_exception_capture.hpp>
#include <sgpp_combigrid.hpp>
#include <string>
#include <vector>
namespace cg = sgpp::combigrid;
using Table = cg::misc::InterpMethodTable;

[[gnu::noinline]] std::vector<double> estimate(const cg::SourceFunc& f,
                                               const sgpp::base::DataVector& x,
                                               const cg::SparseGrid& sg, const Table& methods) {
  std::vector<double> values(sg.nTG());
  const size_t nTG = sg.nTG();
  cg::tools::parallel::ParallelExceptionCapture exceptions;
#pragma omp parallel
  {
    auto scratch = exceptions.construct<cg::misc::GlobalInterpScratch>(
        sg.nDim(), sg.getMaxTGSumOverGPCntsPerDim(), size_t{0});
#pragma omp for schedule(dynamic) nowait
    for (size_t i = 0; i < nTG; i++) {
      exceptions.run([&]() {
        values[i] = cg::tools::global_interpolation::processTensorGrid(
            f, x, sg.getDomainTensorGrid(i).tensorGrid, sg.getUnitTensorGrid(i).tensorGrid, methods,
            *scratch);
      });
    }
  }
  exceptions.rethrowIfFailed();
  return values;
}
enum Variant { KEPT, PER_CALL, PER_CALL_BEFORE_VALUES, KEPT_PLUS_MALLOC16, KEPT_PLUS_MALLOC100, N };
double interpolate(const cg::SourceFunc& f, const sgpp::base::DataVector& p, const cg::SparseGrid& sg,
                   const Variant v) {
  static const Table* kept = nullptr;
  static const cg::SparseGrid* keptFor = nullptr;
  if (keptFor != &sg) keptFor = &sg, kept = new Table(sg.getCoreAttributes(), sg.getSGNodeHandler());
  const sgpp::base::DataVector x =
      cg::tools::normalizeDataVector(p, sg.getCoreAttributes().getDomain());
  std::optional<Table> own;
  void* block = nullptr;
  if (v == PER_CALL || v == PER_CALL_BEFORE_VALUES) own.emplace(sg.getCoreAttributes(), sg.getSGNodeHandler());
  if (v == KEPT_PLUS_MALLOC16) block = std::malloc(16);
  if (v == KEPT_PLUS_MALLOC100) block = std::malloc(100);
  asm volatile("" : : "r"(block) : "memory");
  const std::vector<double> values = estimate(f, x, sg, own ? *own : *kept);
  const double result = cg::tools::numerics::compensatedDotProduct<double>(sg.getCoefficients(), values);
  std::free(block);
  return result;
}
int main() {
  const char* names[N] = {"table kept", "table per call", "table per call (2)", "kept + malloc(16)", "kept + malloc(100)"};
  for (const auto& [d, L] : {std::pair<size_t, cg::LvlType>{1, 0}, {1, 6}, {2, 1}}) {
    auto* instr = new cg::CompleteSGGenInstr(L, d);
    instr->setNodeFamily(cg::getClenshawCurtisNodes());
    instr->setLvl2GPCntFunc(cg::doublingLvl2GPCntFunction);
    instr->setBoundaryLevelOffset(0);
    const auto& sg = *new cg::SparseGrid(*instr);
    const cg::SourceFunc f([](const sgpp::base::DataVector& x) { return x[0]; });
    const sgpp::base::DataVector p(d, 0.3141);
    for (int round = 0; round < 2; round++) {
      std::printf("d%zu L%u:", d, L);
      const auto time = [&](auto&& call) {
        std::vector<double> samples;
        for (int s = 0; s < 11; s++) {
          const auto t0 = std::chrono::steady_clock::now();
          for (int i = 0; i < 3000; i++) { volatile double r = call(); (void)r; }
          samples.push_back(std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - t0).count() / 3000);
        }
        std::ranges::sort(samples);
        return samples[5];
      };
      std::printf(" library %.2f", time([&]() { return cg::interpolate(f, p, sg); }));
      for (int v = 0; v < N; v++)
        std::printf(" | %s %.2f", names[v], time([&]() { return interpolate(f, p, sg, Variant(v)); }));
      std::printf("\n");
    }
  }
}
