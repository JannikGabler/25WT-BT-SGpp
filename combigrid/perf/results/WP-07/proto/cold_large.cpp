// WP-07: first (cold) and second (warm) interpolate call on generic grids with many nodes per
// dimension; public API only, so the same source builds against every snapshot.
// Usage: cold_large.sh <out-dir> <snapshot>...
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <sgpp_combigrid.hpp>
#include <string>
#include <vector>

namespace cg = sgpp::combigrid;
using sgpp::base::DataVector;

template <typename Grid>
void run(const char* const name, cg::NodeFamily* const family, const size_t d, const cg::LvlType L) {
  cg::CompleteSGGenInstr instr(L, d);
  instr.setNodeFamily(family);
  instr.setLvl2GPCntFunc(cg::doublingLvl2GPCntFunction);
  instr.setBoundaryLevelOffset(0);
  const Grid grid(instr);
  const cg::SourceFunc f([](const DataVector& x) { return std::exp(x[0]); });
  const DataVector point(d, 0.3141);
  std::vector<double> cold, warm;
  for (int i = 0; i < 9; i++) {
    cg::clearGlobalCaches();
    grid.clearCrossCallOperatorDataCache();
    for (std::vector<double>* const times : {&cold, &warm}) {
      const auto t0 = std::chrono::steady_clock::now();
      volatile double r = cg::interpolate(f, point, grid);
      (void)r;
      times->push_back(
          std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count());
    }
  }
  std::ranges::sort(cold);
  std::ranges::sort(warm);
  std::printf("  %-18s cold %9.3f ms   warm %9.3f ms\n",
              (std::string(name) + "/d" + std::to_string(d) + "/L" + std::to_string(L)).c_str(),
              cold[4], warm[4]);
}

int main() {
  cg::NodeFamily* const cheb1 = cg::getFirstTypeChebyshevNodes();
  cg::NodeFamily* const equi = cg::getEquidistantNodes();
  for (const cg::LvlType L : {5u, 6u, 7u, 8u, 10u}) run<cg::SparseGrid>("sg/cheb1", cheb1, 1, L);
  for (const cg::LvlType L : {5u, 6u, 7u, 8u, 9u, 10u}) run<cg::SparseGrid>("sg/cheb1", cheb1, 2, L);
  for (const cg::LvlType L : {6u, 8u, 10u}) run<cg::DeltasSparseGrid>("dsg/equi", equi, 2, L);
}
