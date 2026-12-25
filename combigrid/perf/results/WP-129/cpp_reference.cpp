// WP-129: C++ side of python_checks.py: magnitudes, norm values and refinements with the relative norm as
// hexadecimal doubles. Build: g++ -std=c++23 -O2 -fopenmp -Ibase/src -Icombigrid/src <file> -o <out> -Llib
// -lsgppcombigrid -lsgppbase
#include <cstdio>
#include <sgpp_combigrid.hpp>
#include <span>
#include <vector>

using namespace sgpp::combigrid;  // NOLINT
using sgpp::base::DataVector;

// Only +, * : the same bits in Python
void func(const DataVector& x, std::span<double> out) {
  const double a = 1.0 + x[0] * x[0], b = 1.0 + 0.5 * x[1];
  out[0] = a * a * a * b;
  out[1] = -1e-6 * (b * b * b * b + x[2]);
  out[2] = 0.0;
}

void print(const char* name, const auto& values) {
  std::printf("%s", name);
  for (const double v : values) std::printf(" %a", v);
  std::printf("\n");
}

template <typename Grid>
void run(const char* name, const VectorSourceFunc& f, DimAdaptRefIndicator& gain, const VectorNorm& norm) {
  CompleteSGGenInstr instr(0, 3);
  instr.setDomain({-1.0, 2.0});
  instr.setNodeFamily(ClenshawCurtisNodes());
  instr.setGrowthFunction(DoublingGrowth());
  instr.setBoundaryLevelOffset(1);
  Grid grid(instr);
  DimAdaptRefCriteria c;
  c.maxBulk = 8;
  c.maxEvaluations = 3000;
  c.absTolerance = 1e-9;
  c.outputNorm = norm;
  const DimAdaptRefStatistics s = grid.refine(gain, c);
  std::printf("%s %zu %zu", name, s.nMI, s.requestedPoints);
  for (const double e : s.errorEstimate) std::printf(" %a", e);
  std::printf(" %a %a\n", s.errorEstimateNorm, s.maxRankingValue);
}

int main() {
  const VectorSourceFunc f(func, 3);
  const HyperCubeArea domain(3, {-1.0, 2.0});
  const std::vector<double> magnitudes = estimateOutputMagnitudes(f, domain);
  print("magnitudes", magnitudes);
  print("magnitudes10", estimateOutputMagnitudes(f, domain, 10));
  const VectorNorm norm = relativeMaxNorm(magnitudes);
  print("norm", std::vector<double>{norm(std::vector<double>{1.0, 1e-6, 0.5}), norm(std::vector<double>{0.0, 0.0, 0.5})});
  DimAdaptRefQuadGainIndicator quad(f);
  DimAdaptRefInterpGainIndicator interp(f), dsg(f);
  quad.setOutputNorm(norm);
  interp.setOutputNorm(norm);
  dsg.setOutputNorm(norm);
  run<SparseGrid>("quad", f, quad, norm);
  run<SparseGrid>("interp", f, interp, norm);
  run<DeltasSparseGrid>("dsg", f, dsg, norm);
}
