// WP-110: C++ side of python_checks.py: prints refinements with the interpolation gain as hexadecimal doubles.
// Build: g++ -std=c++23 -O2 -fopenmp -Ibase/src -Icombigrid/src <file> -o <out> -Llib -lsgppcombigrid -lsgppbase
#include <cmath>
#include <cstdio>
#include <sgpp_combigrid.hpp>
#include <span>
#include <vector>

using namespace sgpp::combigrid;  // NOLINT
using sgpp::base::DataVector;

double func(const DataVector& x) { return std::exp(x[0]) * (1.0 + x[1] * x[1]) + 0.5 * x[2]; }

template <typename Grid>
void run(const char* name, DimAdaptRefIndicator& gain, const NodeFamily& family) {
  CompleteSGGenInstr instr(0, 3);
  instr.setDomain({-1.0, 2.0});
  instr.setNodeFamily(family);
  instr.setGrowthFunction(DoublingGrowth());
  instr.setBoundaryLevelOffset(1);
  Grid grid(instr);
  DimAdaptRefCriteria c;
  c.maxBulk = 8;
  c.maxEvaluations = 3000;
  DimAdaptRefStatistics s;
  for (int call = 0; call < 2; call++) s = grid.refine(gain, c);
  std::printf("%s %zu %zu", name, s.nMI, s.requestedPoints);
  for (const double e : s.errorEstimate) std::printf(" %a", e);
  std::printf("\n");
}

int main() {
  const SourceFunc f(func);
  const VectorSourceFunc v([](const DataVector& x, std::span<double> out) { out[0] = func(x); out[1] = 1e-3 * x[2] * x[2]; }, 2);
  const std::vector<DataVector> points{DataVector(std::vector<double>{0.1, 0.2, 0.3}), DataVector(std::vector<double>{1.5, -0.7, 0.9})};
  DimAdaptRefInterpGainIndicator a(f), b(f, points), c(v), d(f), e(f);
  c.setOutputNorm(weightedMaxNorm({1.0, 1e3}));
  run<SparseGrid>("scalar", a, ClenshawCurtisNodes());
  run<SparseGrid>("points", b, ClenshawCurtisNodes());
  run<SparseGrid>("vector", c, ClenshawCurtisNodes());
  run<DeltasSparseGrid>("dsg", d, EquidistantNodes());
  run<SparseGrid>("cheb1", e, FirstTypeChebyshevNodes());
}
