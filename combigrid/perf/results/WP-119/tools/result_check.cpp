// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file result_check.cpp
 * @brief WP-119: digest of SparseGrid::refine results through the public API only (compiles
 * against the WP-119-before and -after snapshots): per configuration the final tensor grids
 * (sequence of (multi-index, coefficient)), the statistics' counts, stop reason, error estimate and
 * ranking value, and the indicator's call counts. Equal output = refinement results unchanged.
 *
 * Indicator: the synthetic profit indicator of micro/dim_adapt_ref (O(d) per multi-index through
 * the context's dense levels), plus a variant whose values depend on a content hash (many ties).
 */

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <limits>
#include <sgpp_combigrid.hpp>
#include <string>
#include <vector>

#include "perf_problems.hpp"

using namespace sgpp::combigrid;  // NOLINT

namespace {

uint64_t mix(uint64_t h, const uint64_t v) {
  h ^= v + 0x9e3779b97f4a7c15ULL + (h << 6) + (h >> 2);
  return h * 0x100000001b3ULL;
}

class ProfitIndicator : public DimAdaptRefIndicator {
 public:
  explicit ProfitIndicator(bool ties) : ties_(ties) {}
  size_t nErrorContributions() const override { return 2; }
  void computeBatch(const DimAdaptRefContext& context, const DimAdaptRefBatch& batch) override {
    nBatches++;
    nComputed += batch.mis.size();
    for (size_t pos = 0; pos < batch.mis.size(); pos++) {
#if __has_include(<sgpp/combigrid/multiindices/mi_downwards_closure.hpp>)
      const LvlMIView mi = context.getMI(batch.mis[pos]);  // WP-119-after
#else
      const LvlMIView mi = context.getLevels(batch.mis[pos]);  // WP-119-before (WP-105 API)
#endif
      double delta = 1.0, newPoints = 1.0;
      uint64_t h = 1;
      for (size_t k = 0; k < mi.size(); k++) {
        h = mix(h, mi[k] + 977 * k);
        if (mi[k] == 0) continue;
        delta *= std::pow(0.25, static_cast<double>(mi[k]) - 1.0) / static_cast<double>(k + 1);
        newPoints *= nNodes(mi[k]) - nNodes(mi[k] - 1);
      }
      double ranking = delta / newPoints;
      if (ties_) ranking = std::ldexp(1.0, -static_cast<int>(h % 7) - static_cast<int>(mi[0]));
      batch.rankingValues[pos] = ranking;
      batch.errorContributions[2 * pos] = delta;
      batch.errorContributions[2 * pos + 1] = 0.5 * delta;
    }
  }
  size_t nBatches = 0, nComputed = 0;

 private:
  static double nNodes(const LvlType lvl) {
    return lvl == 0 ? 1.0 : static_cast<double>((size_t{2} << lvl) + 1);
  }
  bool ties_;
};

void digest(const std::string& name, SGGenInstr& genInstr, const DimAdaptRefCriteria& criteria,
            const bool ties, const int nCalls) {
  SparseGrid grid(genInstr);
  ProfitIndicator indicator(ties);
  for (int call = 0; call < nCalls; call++) {
    const DimAdaptRefStatistics s = grid.refine(indicator, criteria);
    uint64_t h = 0;
    for (size_t tg = 0; tg < grid.nTG(); tg++) {
      const LvlMIView mi = grid.getLevels()[tg];
      for (size_t k = 0; k < mi.size(); k++) h = mix(h, mi[k]);
      h = mix(h, static_cast<uint64_t>(static_cast<int64_t>(grid.getCoefficients()[tg])));
    }
    uint64_t e = 0;
    for (const double v : s.errorEstimate) e = mix(e, std::bit_cast<uint64_t>(v));
    for (const double v : s.rootErrorContributions) e = mix(e, std::bit_cast<uint64_t>(v));
    std::printf(
        "%-28s call %d: nTG %zu hash %016llx | stop %d rounds %zu added %zu req %zu init %zu nMI "
        "%zu nActive %zu err %016llx maxRank %a reset %d | batches %zu computed %zu\n",
        name.c_str(), call, grid.nTG(), static_cast<unsigned long long>(h),
        static_cast<int>(s.stopReason), s.rounds, s.addedTensorGrids, s.requestedPoints,
        s.initialBatchSize, s.nMI, s.nActive, static_cast<unsigned long long>(e), s.maxRankingValue,
        static_cast<int>(s.indicatorReset), indicator.nBatches, indicator.nComputed);
  }
}

}  // namespace

int main() {
  struct Case {
    size_t d;
    LvlType start;
    size_t maxTG;
    size_t maxEval;
    LvlType maxLevel;
    double theta;
    size_t maxBulk;
    double relTol;
    const char* nodes;
    LvlType offset;
  };
  // Every configuration is bounded by maxTensorGrids (memory: run it under a memory cap anyway)
  const std::vector<Case> cases = {
      {1, 0, 30, SIZE_MAX, 18, 0.5, 4, 0, "cc", 1},
      {2, 0, 149, SIZE_MAX, 16, 0.5, 64, 0, "cc", 1},
      {3, 2, 400, SIZE_MAX, 12, 0.5, 16, 0, "equi", 0},
      {5, 1, 2000, 200000, 10, 0.0, 8, 0, "cheb1", 1},
      {5, 0, 2000, SIZE_MAX, 10, 1.0, 1, 1e-4, "cc", 2},
      {10, 0, 4891, SIZE_MAX, 40, 0.5, 64, 0, "cc", 1},
      {20, 2, 3000, SIZE_MAX, 40, 0.5, 64, 0, "cc", 1},
      {50, 0, 17793, SIZE_MAX, 40, 0.5, 64, 0, "cc", 1},
      {100, 0, 22032, SIZE_MAX, 40, 0.5, 64, 0, "cc", 1},
      {100, 1, 8000, 300000, 40, 0.3, 32, 0, "cc", 1},
  };
  for (const Case& c : cases) {
    for (const bool ties : {false, true}) {
      for (const bool mivec : {false, true}) {
        DimAdaptRefCriteria criteria;
        criteria.maxTensorGrids = c.maxTG;
        criteria.maxEvaluations = c.maxEval;
        // Bounded depth: with doubling growth a level-l node line has 2^(l+1) points (repeated
        // calls and the tie variant, whose values do not decay with the level, go deep)
        criteria.maxLevel = {std::min<LvlType>(c.maxLevel, ties ? 8 : 12)};
        criteria.bulkThreshold = c.theta;
        criteria.maxBulk = c.maxBulk;
        criteria.relTolerance = c.relTol;
        const std::string name = "d" + std::to_string(c.d) + "/s" + std::to_string(c.start) + "/" +
                                 c.nodes + "/b" + std::to_string(c.offset) + (ties ? "/ties" : "") +
                                 (mivec ? "/mivec" : "");
        if (mivec) {
          // An anisotropic start set: (start + 1) levels in dim 0, start levels in dim d - 1
          LvlMIVec mis(c.d, 0);
          LvlMI mi(c.d);
          for (LvlType l = 0; l <= c.start + 1; l++) {
            for (size_t k = 0; k < c.d; k++) mi[k] = 0;
            mi[0] = l;
            mis.push_back(mi);
          }
          if (c.d > 1) {
            for (size_t k = 0; k < c.d; k++) mi[k] = 0;
            mi[c.d - 1] = c.start + 1;
            mi[0] = 1;
            mis.push_back(mi);
          }
          MIVecSGGenInstr genInstr(mis);
          perf::configure(genInstr, c.nodes, c.offset, perf::unitDomain(c.d));
          digest(name, genInstr, criteria, ties, 2);
        } else {
          CompleteSGGenInstr genInstr(c.start, c.d);
          perf::configure(genInstr, c.nodes, c.offset, perf::unitDomain(c.d));
          digest(name, genInstr, criteria, ties, 2);
        }
      }
    }
  }
  return 0;
}
