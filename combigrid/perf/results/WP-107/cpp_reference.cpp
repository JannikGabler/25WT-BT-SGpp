// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

// WP-107: C++ reference of the refinement scenarios of python_checks.py. Prints one JSON object
// per refinement call (scenario, call, MI set with coefficients in the grid's canonical order,
// integral of the gain indicator if any, statistics without the times, evaluations so far).
// Build (against the same lib/ as pysgpp; no FMA contraction, so that the source function gives
// the bits of the Python one):
//   g++ -std=c++23 -O1 -ffp-contract=off -fopenmp -Ibase/src -Icombigrid/src \
//       combigrid/perf/results/WP-107/cpp_reference.cpp -Llib -lsgppbase -lsgppcombigrid \
//       -o <scratch>/cpp_reference

#include <atomic>
#include <cmath>
#include <cstdio>
#include <functional>
#include <memory>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/base/exception/dependency_exception.hpp>
#include <sgpp_combigrid.hpp>
#include <string>
#include <vector>

using sgpp::base::DataVector;
using namespace sgpp::combigrid;  // NOLINT

namespace {

std::atomic<size_t> evaluations{0};

double gauss(const DataVector& x) {
  evaluations++;
  double sum = 0.0;
  for (size_t k = 0; k < x.size(); k++) {
    const double a = 4.0 / static_cast<double>((k + 1) * (k + 1));
    const double t = a * (x[k] - 0.3);
    sum += t * t;
  }
  return std::exp(-sum);
}

CompleteSGGenInstr ccInstr(const size_t nDim) {
  CompleteSGGenInstr instr(0, nDim);
  instr.setDomain({0.0, 1.0});
  instr.setNodeFamily(getClenshawCurtisNodes());
  instr.setLvl2GPCntFunc(doublingLvl2GPCntFunction);
  instr.setBoundaryLevelOffset(1);
  return instr;
}

CompleteSGGenInstr equiInstr(const size_t nDim) {
  CompleteSGGenInstr instr(0, nDim);
  instr.setDomain({-1.0, 2.0});
  instr.setNodeFamily(getEquidistantNodes());
  instr.setLvl2GPCntFunc(doublingLvl2GPCntFunction);
  instr.setBoundaryLevelOffset(0);
  return instr;
}

void printVec(const char* name, const std::vector<double>& v) {
  std::printf("\"%s\": [", name);
  for (size_t i = 0; i < v.size(); i++) std::printf("%s%.17g", i ? ", " : "", v[i]);
  std::printf("], ");
}

// The statistics are passed in, so that the integral argument is read after the refinement.
void report(const char* scenario, const size_t call, const SparseGrid& grid,
            const DimAdaptRefStatistics& s, const double integral) {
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
  std::printf("], \"integral\": %.17g, ", integral);
  std::printf("\"stopReason\": %d, \"rounds\": %zu, \"addedTensorGrids\": %zu, ",
              static_cast<int>(s.stopReason), s.rounds, s.addedTensorGrids);
  std::printf("\"requestedPoints\": %zu, \"initialBatchSize\": %zu, \"nMI\": %zu, ",
              s.requestedPoints, s.initialBatchSize, s.nMI);
  std::printf("\"nActive\": %zu, ", s.nActive);
  printVec("errorEstimate", s.errorEstimate);
  printVec("rootErrorContributions", s.rootErrorContributions);
  std::printf("\"maxRankingValue\": %.17g, \"indicatorReset\": %d, ", s.maxRankingValue,
              s.indicatorReset ? 1 : 0);
  std::printf("\"indicatorMemoryBytes\": %zu, \"evaluations\": %zu}\n", s.indicatorMemoryBytes,
              evaluations.load());
}

std::unique_ptr<SourceFunc> cachedOrPlain() {
  try {
    return std::make_unique<CachedSourceFunc>(gauss);
  } catch (const sgpp::base::dependency_exception&) {
    return std::make_unique<SourceFunc>(gauss);
  }
}

}  // namespace

int main() {
  const double NaN = std::nan("");
  {  // gain alone, plain function, tolerance + budget
    evaluations = 0;
    const SourceFunc f(gauss);
    DimAdaptRefQuadGainIndicator gain(f);
    SparseGrid grid(ccInstr(4));
    DimAdaptRefCriteria c;
    c.relTolerance = 1e-6;
    c.maxEvaluations = 3000;
    c.maxBulk = 4;
    {
      const DimAdaptRefStatistics s = grid.refine(gain, c);
      report("gain", 1, grid, s, gain.getIntegral());
    }
  }
  {  // TG point count alone
    evaluations = 0;
    DimAdaptRefTGPointCountIndicator count;
    SparseGrid grid(ccInstr(4));
    DimAdaptRefCriteria c;
    c.maxTensorGrids = 30;
    c.maxBulk = 3;
    {
      const DimAdaptRefStatistics s = grid.refine(count, c);
      report("tgPointCount", 1, grid, s, NaN);
    }
  }
  {  // new points alone
    evaluations = 0;
    DimAdaptRefNewPointsIndicator newPoints;
    SparseGrid grid(ccInstr(4));
    DimAdaptRefCriteria c;
    c.maxEvaluations = 2000;
    c.maxBulk = 2;
    c.bulkThreshold = 0.0;
    {
      const DimAdaptRefStatistics s = grid.refine(newPoints, c);
      report("newPoints", 1, grid, s, NaN);
    }
  }
  {  // composite gain x new points, cached function, repeated calls
    evaluations = 0;
    const std::unique_ptr<SourceFunc> f = cachedOrPlain();
    DimAdaptRefQuadGainIndicator gain(*f);
    DimAdaptRefNewPointsIndicator newPoints;
    DimAdaptRefCompositeProductIndicator profit(gain, newPoints);
    SparseGrid grid(ccInstr(6));
    DimAdaptRefCriteria c;
    c.relTolerance = 1e-10;
    c.maxEvaluations = 1500;
    c.maxBulk = 4;
    for (size_t call = 1; call <= 3; call++) {
      {
        const DimAdaptRefStatistics s = grid.refine(profit, c);
        report("composite", call, grid, s, gain.getIntegral());
      }
    }
    const size_t before = evaluations.load();
    const double q = quadrature(*f, grid);
    std::printf(
        "{\"scenario\": \"composite-quadrature\", \"quadrature\": %.17g, "
        "\"newEvaluations\": %zu}\n",
        q, evaluations.load() - before);
  }
  {  // indicator change between calls: cost first, then gain (on an equidistant shifted domain)
    evaluations = 0;
    const SourceFunc f(gauss);
    DimAdaptRefTGPointCountIndicator count;
    DimAdaptRefQuadGainIndicator gain(f);
    DimAdaptRefCompositeProductIndicator profit(gain, count);
    SparseGrid grid(equiInstr(3));
    DimAdaptRefCriteria c1;
    c1.maxTensorGrids = 10;
    c1.maxBulk = 2;
    {
      const DimAdaptRefStatistics s = grid.refine(count, c1);
      report("change", 1, grid, s, NaN);
    }
    DimAdaptRefCriteria c2;
    c2.maxEvaluations = 2500;
    c2.maxLevel = {4, 3, 2};
    c2.maxBulk = 3;
    {
      const DimAdaptRefStatistics s = grid.refine(profit, c2);
      report("change", 2, grid, s, gain.getIntegral());
    }
  }
  return 0;
}
