// WP-144: C++ side of python_checks.py: refinements of functions that are 0 at the root, statistics as hexadecimal doubles.
// Build: g++ -std=c++23 -O2 -fopenmp -Ibase/src -Icombigrid/src <file> -o <out> -Llib -lsgppcombigrid -lsgppbase
#include <cstdio>
#include <sgpp_combigrid.hpp>
#include <string>

using namespace sgpp::combigrid;  // NOLINT
using sgpp::base::DataVector;

// Only +, -, *: the same bits in Python; 0 at the center (0, 0, 0)
double func(const DataVector& x) { return (x[0] + 0.5 * x[1] + 0.25 * x[2]) * (1.0 + x[0]) * (2.0 + x[1] * x[1]); }

template <typename Grid>
void run(const std::string& name, DimAdaptRefIndicator& gain, double rel, double abs, size_t min) {
  CompleteSGGenInstr instr(0, 3);
  instr.setDomain({-1.0, 1.0});
  instr.setNodeFamily(ClenshawCurtisNodes());
  instr.setBoundaryLevelOffset(1);
  Grid grid(instr);
  DimAdaptRefCriteria c;
  c.relTolerance = rel; c.absTolerance = abs; c.minTensorGrids = min; c.maxBulk = 4; c.maxEvaluations = 20000;
  const DimAdaptRefStatistics s = grid.refine(gain, c);
  std::printf("%s %d %zu %zu %a %a %a\n", name.c_str(), static_cast<int>(s.stopReason), s.nMI, s.requestedPoints, s.errorEstimateNorm, s.rootErrorNorm, s.relToleranceReference);
}

int main() {
  const SourceFunc f(func);
  DimAdaptRefQuadGainIndicator quad(f);
  DimAdaptRefInterpGainIndicator interp(f);
  run<SparseGrid>("quad", quad, 1e-6, 0, 0);
  run<SparseGrid>("interp", interp, 1e-6, 0, 0);
  run<DeltasSparseGrid>("dsg", interp, 1e-6, 0, 0);
  run<SparseGrid>("absolute", quad, 1e-6, 1e-9, 0);
  run<SparseGrid>("min", quad, 1e-6, 1e-9, 1);
}
