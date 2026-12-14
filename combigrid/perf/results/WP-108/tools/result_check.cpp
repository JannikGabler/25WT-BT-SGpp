// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file result_check.cpp
 * @brief WP-108: digest of scalar SparseGrid::refine results with the built-in indicators (and the
 * synthetic two-output profit indicator of WP-120/122 for the engine's tolerance), through the
 * public API only. Compiles against the WP-108-before tree and, with -DWP108_AFTER, the -after tree
 * (getIntegral() returns a DataVector there). Per call: the final tensor grids (sequence of
 * (multi-index, coefficient)), statistics (counts, stop reason, bit patterns of the error estimate,
 * root contributions, ranking value) and the bit pattern of the gain indicator's integral.
 * Equal output = scalar refinement results bitwise unchanged.
 */

#include <omp.h>

#include <bit>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <optional>
#include <sgpp_combigrid.hpp>
#include <string>
#include <vector>

#include "perf_problems.hpp"

using sgpp::base::DataVector;
using namespace sgpp::combigrid;  // NOLINT

namespace {

uint64_t mix(uint64_t h, const uint64_t v) {
  h ^= v + 0x9e3779b97f4a7c15ULL + (h << 6) + (h >> 2);
  return h * 0x100000001b3ULL;
}

uint64_t bitsOf(const double v) { return std::bit_cast<uint64_t>(v); }

double integralOf(const DimAdaptRefQuadGainIndicator& gain) {
#ifdef WP108_AFTER
  return gain.getIntegral()[0];
#else
  return gain.getIntegral();
#endif
}

/// Anisotropic Gauss function with shifted centres.
double gauss(const DataVector& x) {
  double sum = 0.0;
  for (size_t k = 0; k < x.size(); k++) {
    const double a = 4.0 / static_cast<double>((k + 1) * (k + 1));
    const double t = a * (x[k] - 0.3 - 0.05 * static_cast<double>(k % 5));
    sum += t * t;
  }
  return std::exp(-sum);
}

/// Synthetic two-output indicator (engine only; as WP-122's result_check).
class ProfitIndicator : public DimAdaptRefIndicator {
 public:
  size_t nErrorContributions() const override { return 2; }
  void computeBatch(const DimAdaptRefContext& context, const DimAdaptRefBatch& batch) override {
    for (size_t pos = 0; pos < batch.mis.size(); pos++) {
      const LvlMIView mi = context.closure.getMI(batch.mis[pos]);
      double delta = 1.0, newPoints = 1.0;
      for (size_t k = 0; k < mi.size(); k++) {
        if (mi[k] == 0) continue;
        delta *= std::pow(0.25, static_cast<double>(mi[k]) - 1.0) / static_cast<double>(k + 1);
        newPoints *= static_cast<double>((size_t{2} << mi[k]) + 1 - (size_t{2} << (mi[k] - 1)));
      }
      batch.rankingValues[pos] = delta / newPoints;
      batch.errorContributions[2 * pos] = delta;
      batch.errorContributions[2 * pos + 1] = 0.5 * delta;
    }
  }
};

void print(const std::string& name, const int call, const SparseGrid& grid,
           const DimAdaptRefStatistics& s, const double integral) {
  uint64_t h = 0;
  for (size_t tg = 0; tg < grid.nTG(); tg++) {
    const LvlMIView mi = grid.getTensorGridMIs()[tg];
    for (size_t k = 0; k < mi.size(); k++) h = mix(h, mi[k]);
    h = mix(h, static_cast<uint64_t>(static_cast<int64_t>(grid.getCoefficients()[tg])));
  }
  uint64_t e = 0;
  for (const double v : s.errorEstimate) e = mix(e, bitsOf(v));
  for (const double v : s.rootErrorContributions) e = mix(e, bitsOf(v));
  std::printf(
      "%-40s call %d: nTG %zu hash %016llx | stop %d rounds %zu added %zu req %zu init %zu nMI %zu "
      "nActive %zu err %016llx maxRank %a reset %d | integral %a\n",
      name.c_str(), call, grid.nTG(), static_cast<unsigned long long>(h),
      static_cast<int>(s.stopReason), s.rounds, s.addedTensorGrids, s.requestedPoints,
      s.initialBatchSize, s.nMI, s.nActive, static_cast<unsigned long long>(e), s.maxRankingValue,
      static_cast<int>(s.indicatorReset), integral);
}

struct Case {
  size_t d;
  LvlType start;
  const char* nodes;
  LvlType offset;
  bool shifted;
  size_t maxEval;
  double relTol;
};

void builtins(const Case& c, const int nThreads) {
  omp_set_num_threads(nThreads);
  for (const std::string indicatorName : {"gain", "product-new", "product-all"}) {
    for (const bool cached : {false, true}) {
      CompleteSGGenInstr genInstr(c.start, c.d);
      perf::configure(genInstr, c.nodes, c.offset,
                      c.shifted ? HyperCubeArea(c.d, {-0.5, 1.5}) : perf::unitDomain(c.d));
      SparseGrid grid(genInstr);
      const SourceFunc plain(gauss);
      std::optional<CachedSourceFunc> cache;
      if (cached) cache.emplace(gauss);
      const SourceFunc& f = cached ? static_cast<const SourceFunc&>(*cache) : plain;
      DimAdaptRefQuadGainIndicator gain(f);
      DimAdaptRefNewPointsIndicator newPoints;
      DimAdaptRefTGPointCountIndicator tgPoints;
      DimAdaptRefCompositeProductIndicator byNew(gain, newPoints), byAll(gain, tgPoints);
      DimAdaptRefIndicator& indicator = indicatorName == "gain"
                                            ? static_cast<DimAdaptRefIndicator&>(gain)
                                        : indicatorName == "product-new" ? byNew
                                                                         : byAll;
      DimAdaptRefCriteria criteria;
      criteria.maxBulk = 8;
      criteria.maxEvaluations = c.maxEval;
      criteria.relTolerance = c.relTol;
      if (c.d == 1) criteria.maxLevel = {8};
      const std::string name = "d" + std::to_string(c.d) + "/s" + std::to_string(c.start) + "/" +
                               c.nodes + "/b" + std::to_string(c.offset) +
                               (c.shifted ? "/shift" : "") + "/" + indicatorName +
                               (cached ? "/cached" : "/plain") + "/t" + std::to_string(nThreads);
      for (int call = 0; call < 3; call++) {
        const DimAdaptRefStatistics s = grid.refine(indicator, criteria);
        print(name, call, grid, s, integralOf(gain));
      }
    }
  }
}

void synthetic(const size_t d, const double relTol, const double absTol) {
  CompleteSGGenInstr genInstr(0, d);
  perf::configure(genInstr, "cc", 1, perf::unitDomain(d));
  SparseGrid grid(genInstr);
  ProfitIndicator indicator;
  DimAdaptRefCriteria criteria;
  criteria.maxBulk = 16;
  criteria.maxTensorGrids = 3000;
  criteria.maxLevel = {10};
  criteria.relTolerance = relTol;
  criteria.absTolerance = absTol;
  for (int call = 0; call < 2; call++) {
    const DimAdaptRefStatistics s = grid.refine(indicator, criteria);
    print("synthetic/d" + std::to_string(d) + "/rel" + std::to_string(relTol) + "/abs" +
              std::to_string(absTol),
          call, grid, s, 0.0);
  }
}

}  // namespace

int main() {
  const std::vector<Case> cases = {
      {1, 0, "cc", 1, false, 2000, 0.0},     {2, 0, "equi", 0, false, 20000, 0.0},
      {3, 2, "cheb1", 1, true, 20000, 0.0},  {3, 0, "cc", 2, true, 20000, 1e-8},
      {5, 1, "cc", 1, false, 50000, 0.0},    {10, 0, "cc", 1, false, 60000, 1e-6},
      {20, 1, "equi", 1, false, 60000, 0.0},
  };
  for (const int nThreads : {1, 16}) {
    for (const Case& c : cases) builtins(c, nThreads);
  }
  for (const size_t d : {3, 10}) {
    for (const auto& [rel, abs] : {std::pair{1e-4, 0.0}, std::pair{0.0, 1e-5}}) {
      synthetic(d, rel, abs);
    }
  }
  return 0;
}
