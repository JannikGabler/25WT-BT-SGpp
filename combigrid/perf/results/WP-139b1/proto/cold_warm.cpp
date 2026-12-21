// WP-139b1 (from WP-139a): first (cold) and repeated (warm) call of interpolate per level with Chebyshev nodes,
// and the error against a smooth function that the levels >= 4 resolve to round-off.
// Usage: cold_warm <cc | cheb1> <d> <boundary offset, -1 = no boundary> <first level> <last level>
// Grids are built before the timing; cold = all global caches cleared, after a warm-up of the
// process on a small equidistant grid. Stops after the first level whose cold call exceeds 10 s.
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <limits>
#include <sgpp_combigrid.hpp>
#include <vector>
using namespace sgpp;
using namespace sgpp::combigrid;

namespace {
double smooth(const base::DataVector& x) {
  double sum = 0.0;
  for (const double v : x) sum += v;
  return std::exp(0.7 * sum);
}

template <typename F>
double milliseconds(F&& f) {
  const auto start = std::chrono::steady_clock::now();
  f();
  return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count();
}

std::vector<base::DataVector> points(const size_t d) {
  std::vector<base::DataVector> result;
  for (const double t : {0.3217, 0.0004, 0.77, 1.0, 0.0}) {
    base::DataVector p(d);
    for (size_t i = 0; i < d; i++) p[i] = (i % 2 == 0) ? t : 1.0 - 0.83 * t;
    result.push_back(p);
  }
  return result;
}

template <typename Grid>
double run(const CompleteSGGenInstr& instr, const size_t d, const LvlType lvl, const char* type) {
  const Grid grid(instr);
  const SourceFunc f(smooth);
  const auto ps = points(d);
  double value = 0.0;
  const double cold = milliseconds([&] { value = interpolate(f, ps[0], grid); });
  std::vector<double> warm;
  for (int i = 0; i < 15 && (i < 3 || warm[0] < 500); i++) {
    warm.push_back(milliseconds([&] { value = interpolate(f, ps[0], grid); }));
  }
  std::nth_element(warm.begin(), warm.begin() + warm.size() / 2, warm.end());
  double maxError = 0.0;
  for (const auto& p : ps) maxError = std::max(maxError, std::fabs(interpolate(f, p, grid) - smooth(p)));
  std::printf("%-4s d%zu L%-2u n=%-7u cold %10.3f ms  warm %9.3f ms  max error %.1e\n", type, d, lvl,
              doublingLvl2GPCntFunction(lvl), cold, warm[warm.size() / 2], maxError);
  std::fflush(stdout);
  return cold;
}
}  // namespace

int main(int argc, char** argv) {
  if (argc != 6) return 1;
  const bool cc = argv[1][1] == 'c';
  const size_t d = std::atoi(argv[2]);
  const int offset = std::atoi(argv[3]);
  const auto makeInstr = [&](const LvlType lvl, NodeFamily* family) {
    CompleteSGGenInstr instr(lvl, d);
    instr.setNodeFamily(family);
    instr.setLvl2GPCntFunc(doublingLvl2GPCntFunction);
    instr.setBoundaryLevelOffset(offset < 0 ? std::numeric_limits<LvlType>::max() : offset);
    return instr;
  };
  {
    const CompleteSGGenInstr warmUp = makeInstr(6, getEquidistantNodes());
    const SourceFunc f(smooth);
    for (int i = 0; i < 5; i++) interpolate(f, points(d)[0], SparseGrid(warmUp));
    interpolate(f, points(d)[0], DeltasSparseGrid(warmUp));
  }
  for (LvlType lvl = std::atoi(argv[4]); lvl <= static_cast<LvlType>(std::atoi(argv[5])); lvl++) {
    const CompleteSGGenInstr instr = makeInstr(lvl, cc ? getClenshawCurtisNodes() : getFirstTypeChebyshevNodes());
    clearGlobalCaches();
    const double sg = run<SparseGrid>(instr, d, lvl, "SG");
    clearGlobalCaches();
    const double dsg = cc ? run<DeltasSparseGrid>(instr, d, lvl, "DSG") : 0.0;  // cheb1: not nested
    if (std::max(sg, dsg) > 10000.0) break;
  }
}
