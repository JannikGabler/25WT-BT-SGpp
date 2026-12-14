// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

// WP-108: C++ reference of the vector-valued refinement scenarios of python_checks.py. Prints one
// JSON object per refinement call (scenario, call, MI set with coefficients in the grid's canonical
// order, the gain indicator's integrals, statistics without the times incl. the two norms,
// evaluations so far). Build (against the same lib/ as pysgpp; no FMA contraction, so that the
// source function gives the bits of the Python one):
//   g++ -std=c++23 -O1 -ffp-contract=off -fopenmp -Ibase/src -Icombigrid/src \
//       combigrid/perf/results/WP-108/cpp_reference.cpp -Llib -lsgppbase -lsgppcombigrid \
//       -o <scratch>/cpp_reference

#include <atomic>
#include <cmath>
#include <cstdio>
#include <memory>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/base/exception/dependency_exception.hpp>
#include <sgpp_combigrid.hpp>
#include <span>
#include <vector>

using sgpp::base::DataVector;
using namespace sgpp::combigrid;  // NOLINT

namespace {

std::atomic<size_t> evaluations{0};

/// Output k: a Gauss function centred at 0.3 + 0.1 k, scaled by 10^-k.
void gaussOutputs(const DataVector& x, std::span<double> out) {
  evaluations++;
  for (size_t k = 0; k < out.size(); k++) {
    double sum = 0.0;
    const double centre = 0.3 + 0.1 * static_cast<double>(k);
    for (size_t j = 0; j < x.size(); j++) {
      const double a = 4.0 / static_cast<double>((j + 1) * (j + 1));
      const double t = a * (x[j] - centre);
      sum += t * t;
    }
    out[k] = std::exp(-sum) * std::pow(10.0, -static_cast<double>(k));
  }
}

double gauss0(const DataVector& x) {
  double out = 0.0;
  gaussOutputs(x, std::span(&out, 1));
  return out;
}

CompleteSGGenInstr instr(const size_t nDim, const bool equi) {
  CompleteSGGenInstr genInstr(0, nDim);
  genInstr.setDomain(equi ? std::pair{-1.0, 2.0} : std::pair{0.0, 1.0});
  genInstr.setNodeFamily(equi ? getEquidistantNodes() : getClenshawCurtisNodes());
  genInstr.setLvl2GPCntFunc(doublingLvl2GPCntFunction);
  genInstr.setBoundaryLevelOffset(equi ? 0 : 1);
  return genInstr;
}

void printVec(const char* name, const std::vector<double>& v) {
  std::printf("\"%s\": [", name);
  for (size_t i = 0; i < v.size(); i++) std::printf("%s%.17g", i ? ", " : "", v[i]);
  std::printf("], ");
}

void report(const char* scenario, const size_t call, const SparseGrid& grid,
            const DimAdaptRefStatistics& s, const DataVector& integral) {
  std::printf("{\"scenario\": \"%s\", \"call\": %zu, \"mis\": [", scenario, call);
  const CTCoeffMIClosure& closure = grid.getCTCoeffMIClosure();
  for (size_t i = 0; i < closure.size(); i++) {
    std::printf("%s[", i ? ", " : "");
    for (size_t d = 0; d < closure.nDim(); d++) {
      std::printf("%s%u", d ? ", " : "", closure.getMI(i)[d]);
    }
    std::printf("]");
  }
  std::printf("], \"coefficients\": [");
  for (size_t i = 0; i < closure.size(); i++) {
    std::printf("%s%d", i ? ", " : "", closure.getCoefficient(i));
  }
  std::printf("], ");
  printVec("integral", std::vector<double>(integral.begin(), integral.end()));
  std::printf("\"stopReason\": %d, \"rounds\": %zu, \"addedTensorGrids\": %zu, ",
              static_cast<int>(s.stopReason), s.rounds, s.addedTensorGrids);
  std::printf("\"requestedPoints\": %zu, \"initialBatchSize\": %zu, \"nMI\": %zu, ",
              s.requestedPoints, s.initialBatchSize, s.nMI);
  std::printf("\"nActive\": %zu, ", s.nActive);
  printVec("errorEstimate", s.errorEstimate);
  printVec("rootErrorContributions", s.rootErrorContributions);
  std::printf("\"errorEstimateNorm\": %.17g, \"rootErrorNorm\": %.17g, ", s.errorEstimateNorm,
              s.rootErrorNorm);
  std::printf("\"maxRankingValue\": %.17g, \"indicatorReset\": %d, ", s.maxRankingValue,
              s.indicatorReset ? 1 : 0);
  std::printf("\"indicatorMemoryBytes\": %zu, \"evaluations\": %zu}\n", s.indicatorMemoryBytes,
              evaluations.load());
}

std::unique_ptr<VectorSourceFunc> cachedOrPlain(const size_t m) {
  try {
    return std::make_unique<CachedVectorSourceFunc>(gaussOutputs, m);
  } catch (const sgpp::base::dependency_exception&) {
    return std::make_unique<VectorSourceFunc>(gaussOutputs, m);
  }
}

}  // namespace

int main() {
  {  // vector gain alone (default max norms), tolerance + budget
    evaluations = 0;
    const VectorSourceFunc f(gaussOutputs, 3);
    DimAdaptRefQuadGainIndicator gain(f);
    SparseGrid grid(instr(4, false));
    DimAdaptRefCriteria c;
    c.relTolerance = 1e-4;
    c.maxEvaluations = 20000;
    c.maxBulk = 4;
    const DimAdaptRefStatistics s = grid.refine(gain, c);
    report("vec-gain", 1, grid, s, gain.getIntegral());
  }
  {  // composite with a cached vector function, weighted ranking, sum tolerance, repeated calls
    evaluations = 0;
    const std::unique_ptr<VectorSourceFunc> f = cachedOrPlain(3);
    DimAdaptRefQuadGainIndicator gain(*f);
    gain.setOutputNorm(weightedMaxNorm({1.0, 10.0, 100.0}));
    DimAdaptRefNewPointsIndicator newPoints;
    DimAdaptRefCompositeProductIndicator profit(gain, newPoints);
    SparseGrid grid(instr(5, false));
    DimAdaptRefCriteria c;
    c.relTolerance = 1e-10;
    c.maxEvaluations = 1500;
    c.maxBulk = 4;
    c.outputNorm = sumNorm();
    for (size_t call = 1; call <= 3; call++) {
      const DimAdaptRefStatistics s = grid.refine(profit, c);
      report("vec-composite", call, grid, s, gain.getIntegral());
    }
    const size_t before = evaluations.load();
    const DataVector q = quadrature(*f, grid);
    std::printf("{\"scenario\": \"vec-composite-quadrature\", ");
    printVec("quadrature", std::vector<double>(q.begin(), q.end()));
    std::printf("\"newEvaluations\": %zu}\n", evaluations.load() - before);
  }
  {  // equidistant shifted domain, euclidean ranking, absolute tolerance, maxLevel
    evaluations = 0;
    const VectorSourceFunc f(gaussOutputs, 2);
    DimAdaptRefQuadGainIndicator gain(f);
    gain.setOutputNorm(euclideanNorm());
    DimAdaptRefTGPointCountIndicator count;
    DimAdaptRefCompositeProductIndicator profit(gain, count);
    SparseGrid grid(instr(3, true));
    DimAdaptRefCriteria c;
    c.absTolerance = 1e-3;
    c.maxEvaluations = 20000;
    c.maxLevel = {5, 4, 3};
    c.maxBulk = 3;
    const DimAdaptRefStatistics s = grid.refine(profit, c);
    report("vec-equi", 1, grid, s, gain.getIntegral());
  }
  {  // scalar function: the integral is a vector of one value
    evaluations = 0;
    const SourceFunc f(gauss0);
    DimAdaptRefQuadGainIndicator gain(f);
    SparseGrid grid(instr(3, false));
    DimAdaptRefCriteria c;
    c.maxEvaluations = 2000;
    c.maxBulk = 4;
    const DimAdaptRefStatistics s = grid.refine(gain, c);
    report("scalar-gain", 1, grid, s, gain.getIntegral());
  }
  return 0;
}
