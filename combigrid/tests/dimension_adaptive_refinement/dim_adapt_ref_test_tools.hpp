// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file dim_adapt_ref_test_tools.hpp
 * @brief Helpers of the dimension-adaptive refinement tests: a synthetic indicator with known,
 * exactly summable values (powers of two), a naive reference implementation of the refinement
 * algorithm on std::set, grid construction and set helpers.
 */
#pragma once

#include <boost/test/unit_test.hpp>

#include <omp.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <numeric>
#include <optional>
#include <set>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_batch.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_context.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_criteria.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_indicator.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_stop_reason.hpp>
#include <sgpp/combigrid/functions/growth_functions/doubling_growth.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid_base.hpp>
#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/mi_record_map.hpp>
#include <sgpp/combigrid/multiindices/multiindex_vector.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/tools/parallel/for_each_with_scratch.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

#include "../multiindices/ct_coeff_test_oracle.hpp"

namespace dim_adapt_ref_test {

using sgpp::combigrid::CTCoeffMIClosure;
using sgpp::combigrid::CTCoeffType;
using sgpp::combigrid::DimAdaptRefBatch;
using sgpp::combigrid::DimAdaptRefContext;
using sgpp::combigrid::DimAdaptRefCriteria;
using sgpp::combigrid::DimAdaptRefIndicator;
using sgpp::combigrid::DimAdaptRefStopReason;
using sgpp::combigrid::LvlMIVec;
using sgpp::combigrid::LvlMIView;
using sgpp::combigrid::LvlType;
using sgpp::combigrid::NodeFamily;
using sgpp::combigrid::SGCoreAttributes;
using sgpp::combigrid::SparseGridBase;

using MI = std::vector<LvlType>;

/// Sets the number of OpenMP threads for its lifetime.
class ThreadCount {
 public:
  explicit ThreadCount(const int nThreads) : previous_(omp_get_max_threads()) {
    omp_set_num_threads(nThreads);
  }
  ~ThreadCount() { omp_set_num_threads(previous_); }
  ThreadCount(const ThreadCount&) = delete;
  ThreadCount& operator=(const ThreadCount&) = delete;

 private:
  int previous_;
};

/// Grid settings of one test configuration.
struct Settings {
  NodeFamily nodeFamily;
  LvlType boundaryLvlOffset;
  bool unitDomain;
};

inline void configure(SGCoreAttributes& attributes, const Settings& settings) {
  attributes.setNodeFamily(settings.nodeFamily);
  attributes.setGrowthFunction(sgpp::combigrid::DoublingGrowth());
  attributes.setBoundaryLevelOffset(settings.boundaryLvlOffset);
  attributes.setDomain(settings.unitDomain ? std::pair{0.0, 1.0} : std::pair{-0.5, 1.5});
}

/// Grid points of the tensor grid @p mi (doubling growth; boundary nodes from the offset on).
inline size_t pointCount(const MI& mi, const LvlType offset) {
  size_t product = 1;
  for (const LvlType lvl : mi) {
    product *= sgpp::combigrid::DoublingGrowth().nInnerNodes(lvl) + (lvl >= offset ? 2 : 0);
  }
  return product;
}

/**
 * Exponent of the synthetic values of @p mi: a decay per level that differs per dimension plus a
 * pseudo-random 0 ... 2 from the content; equal exponents give equal values (ties).
 */
inline int exponentOf(const LvlMIView mi) {
  int exponent = 0;
  uint64_t h = 0x9e3779b97f4a7c15ULL;
  for (size_t k = 0; k < mi.size(); k++) {
    exponent += static_cast<int>((k % 3 + 1) * mi[k]);
    h = (h ^ (mi[k] + 31 * k)) * 0x100000001b3ULL;
  }
  return exponent + static_cast<int>((h >> 33) % 3);
}

/// Ranking value of @p mi: a power of two (sums of them are exact); the root's is multiplied by
/// @p rootFactor (0: a function that is 0 at the root).
inline double rankingOf(const LvlMIView mi, const double rootFactor = 1.0) {
  const bool isRoot = std::ranges::all_of(mi, [](const LvlType lvl) { return lvl == 0; });
  return std::ldexp(isRoot ? rootFactor : 1.0, -exponentOf(mi));
}

/// Error contribution of @p mi for output @p out.
inline double errorOf(const LvlMIView mi, const size_t out, const double rootFactor = 1.0) {
  return std::ldexp(rankingOf(mi, rootFactor), -static_cast<int>(out));
}

inline LvlMIView viewOf(const MI& mi) { return LvlMIView(mi.data(), mi.size()); }

/**
 * Indicator with the synthetic values above; counts its calls, caches the ranking values per
 * multi-index (to show data kept across calls), checks the context (optional) and throws or
 * returns NaN at a chosen multi-index.
 */
class SyntheticIndicator : public DimAdaptRefIndicator {
 public:
  explicit SyntheticIndicator(const size_t nErr = 1, const double rootFactor = 1.0)
      : nErr_(nErr), rootFactor_(rootFactor) {}

  size_t nErrorContributions() const override { return nErr_; }
  void beginRefinement(const DimAdaptRefContext& context) override {
    if (checkContext && context.closure.size() <= 600) checkPointCounts(context);
    nBegin++;
  }
  void endRefinement(const DimAdaptRefContext&) override { nEnd++; }
  size_t memoryBytes() const override { return cache_.memoryBytes(); }
  void clear() override {
    cache_.clear();
    nClears++;
  }

  void markedOld(const DimAdaptRefContext& context, std::span<const size_t> mis) override {
    for (const size_t idx : mis) BOOST_CHECK(context.active[idx] == 0);
    nMarkedOld += mis.size();
  }

  void computeBatch(const DimAdaptRefContext& context, const DimAdaptRefBatch& batch) override {
    BOOST_REQUIRE_EQUAL(batch.rankingValues.size(), batch.mis.size());
    BOOST_REQUIRE_EQUAL(batch.errorContributions.size(), batch.mis.size() * nErr_);
    if (checkContext && context.closure.size() <= 600) checkInvariants(context, batch);
    std::vector<size_t> fresh;
    for (const size_t idx : batch.mis) {
      if (cache_.find(context, idx) == nullptr) {
        fresh.push_back(idx);
      }
    }
    sgpp::combigrid::tools::parallel::forEachWithScratch(
        fresh.size(), []() { return 0; },
        [&](const size_t pos, int&) { checkFailure(context, fresh[pos]); });
    for (const size_t idx : fresh) cache_.insert(context, idx, 0);
    for (size_t pos = 0; pos < batch.mis.size(); pos++) fill(context, batch, pos);
    nComputed += fresh.size();
    nBatches++;
  }

  bool checkContext = false;  ///< Check the context in every batch (costly).
  std::optional<MI> throwAt;  ///< Throws when computing this multi-index.
  std::optional<MI> nanAt;    ///< Returns NaN for this multi-index.
  size_t nComputed = 0, nBatches = 0, nBegin = 0, nEnd = 0, nMarkedOld = 0, nClears = 0;

 private:
  void checkFailure(const DimAdaptRefContext& context, const size_t idx) const {
    const LvlMIView mi = context.closure.getMI(idx);
    if (throwAt.has_value() && mi == viewOf(*throwAt)) {
      throw std::runtime_error("synthetic indicator failure");
    }
  }

  void fill(const DimAdaptRefContext& context, const DimAdaptRefBatch& batch,
            const size_t pos) const {
    const LvlMIView mi = context.closure.getMI(batch.mis[pos]);
    const bool nan = nanAt.has_value() && mi == viewOf(*nanAt);
    batch.rankingValues[pos] =
        nan ? std::numeric_limits<double>::quiet_NaN() : rankingOf(mi, rootFactor_);
    for (size_t out = 0; out < nErr_; out++) {
      batch.errorContributions[pos * nErr_ + out] = errorOf(mi, out, rootFactor_);
    }
  }

  /// The point counts of every multi-index (those a grid hands over and those the engine adds)
  /// against its tensor grid.
  static void checkPointCounts(const DimAdaptRefContext& context) {
    BOOST_REQUIRE_EQUAL(context.nGP.size(), context.closure.size());
    BOOST_REQUIRE_EQUAL(context.active.size(), context.closure.size());
    for (size_t idx = 0; idx < context.closure.size(); idx++) {
      size_t nGP = 1;
      for (size_t k = 0; k < context.closure.nDim(); k++) {
        nGP *= context.getDomainTensorGrid(idx).nGPInDim(k);
      }
      BOOST_CHECK_EQUAL(context.nGP[idx], nGP);
      BOOST_CHECK_EQUAL(context.active[idx], context.closure.isMaximal(idx) ? 1 : 0);
    }
  }

  /// Lookups, neighbours, point counts, batch order and coefficients (vs. the test oracle).
  static void checkInvariants(const DimAdaptRefContext& context, const DimAdaptRefBatch& batch) {
    for (size_t pos = 0; pos < batch.mis.size(); pos++) {
      const size_t idx = batch.mis[pos];
      const CTCoeffMIClosure& closure = context.closure;
      BOOST_CHECK_EQUAL(closure.find(closure.getMI(idx)), idx);
      if (pos > 0) BOOST_CHECK_GE(context.nGP[batch.mis[pos - 1]], context.nGP[idx]);
      size_t nGP = 1;
      for (size_t k = 0; k < closure.nDim(); k++) {
        nGP *= context.getDomainTensorGrid(idx).nGPInDim(k);
        BOOST_CHECK_EQUAL(context.getUnitTensorGrid(idx).nGPInDim(k),
                          context.getDomainTensorGrid(idx).nGPInDim(k));
        if (closure.getMI(idx)[k] == 0) continue;
        const size_t back = closure.backwardNeighbour(idx, k);
        BOOST_REQUIRE(back != CTCoeffMIClosure::NOT_FOUND);
        BOOST_CHECK(context.active[back] == 0);
        BOOST_CHECK_EQUAL(closure.forwardNeighbour(back, k), idx);
      }
      BOOST_CHECK_EQUAL(context.nGP[idx], nGP);
    }
    const std::vector<CTCoeffType> expected =
        ct_coeff_test_oracle::ctCoeffsOf(context.closure.getMIs());
    BOOST_CHECK(std::ranges::equal(context.closure.getCoefficients(), expected));
  }

  size_t nErr_;
  double rootFactor_;
  sgpp::combigrid::misc::dim_adapt_ref::MIRecordMap<int> cache_;
};

/// The downwards closure of the tensor grids of @p grid (all multi-indices it stores), as a set.
inline std::set<MI> closureOf(const SparseGridBase& grid) {
  const sgpp::combigrid::LvlMIVecView closure =
      grid.getTensorGridMIs(sgpp::combigrid::TGSelection::All);
  std::set<MI> result;
  for (size_t i = 0; i < closure.size(); i++) {
    result.insert(MI(closure[i].data(), closure[i].data() + closure.nDim()));
  }
  return result;
}

/// @p set as an LvlMIVec (in set order).
inline LvlMIVec toMIVec(const std::set<MI>& set, const size_t nDim) {
  LvlMIVec result(nDim, set.size());
  size_t i = 0;
  for (const MI& mi : set) result.setMI(i++, mi);
  return result;
}

/// Result of @ref referenceRefine.
struct ReferenceResult {
  std::set<MI> set;
  DimAdaptRefStopReason reason = DimAdaptRefStopReason::NoCandidates;
  size_t added = 0, requested = 0, rounds = 0, nActive = 0;
  std::vector<double> estimate;
  double maxRanking = 0.0;
  double relToleranceReference = 0.0;
};

/**
 * Naive reference of one refinement call with the synthetic values (std::set, dense multi-indices,
 * full re-sorting every round): the algorithm as documented, written independently of the engine.
 * No time limit.
 */
class ReferenceRefinement {
 public:
  ReferenceRefinement(const std::set<MI>& start, const DimAdaptRefCriteria& criteria,
                      const size_t maxBulk, const size_t nErr, const LvlType offset,
                      const double rootFactor = 1.0)
      : criteria_(criteria),
        maxBulk_(maxBulk),
        nErr_(nErr),
        offset_(offset),
        rootFactor_(rootFactor) {
    for (const MI& mi : start) active_[mi] = isMaximal(mi, start);
    nDim_ = start.begin()->size();
    maxLevel_.assign(nDim_, std::numeric_limits<LvlType>::max());
    if (criteria.maxLevel.size() == nDim_) maxLevel_ = criteria.maxLevel;
    if (criteria.maxLevel.size() == 1) maxLevel_.assign(nDim_, criteria.maxLevel[0]);
  }

  ReferenceResult run() {
    while (!stopReason().has_value()) round();
    result_.reason = *stopReason();
    for (const auto& [mi, active] : active_) {
      result_.set.insert(mi);
      if (active) result_.nActive++;
    }
    result_.estimate = estimate();
    result_.maxRanking = maxActiveRanking();
    result_.relToleranceReference = criteria_.relTolerance > 0 ? relToleranceReference() : 0.0;
    return result_;
  }

 private:
  static bool isMaximal(const MI& mi, const std::set<MI>& set) {
    for (size_t k = 0; k < mi.size(); k++) {
      MI next = mi;
      next[k]++;
      if (set.contains(next)) return false;
    }
    return true;
  }

  /// Some forward neighbour lies within maxLevel in every component.
  bool refinable(const MI& mi) const {
    bool below = false;
    for (size_t k = 0; k < nDim_; k++) {
      if (mi[k] > maxLevel_[k]) return false;
      below = below || mi[k] < maxLevel_[k];
    }
    return below;
  }

  std::vector<double> estimate() const {
    std::vector<double> sum(nErr_, 0.0);
    for (const auto& [mi, active] : active_) {
      for (size_t out = 0; out < nErr_ && active; out++) sum[out] += error(mi, out);
    }
    return sum;
  }

  double ranking(const MI& mi) const { return rankingOf(viewOf(mi), rootFactor_); }
  double error(const MI& mi, const size_t out) const {
    return errorOf(viewOf(mi), out, rootFactor_);
  }

  double maxActiveRanking() const {
    double best = 0.0;
    for (const auto& [mi, active] : active_) {
      if (active) best = std::max(best, ranking(mi));
    }
    return best;
  }

  /// The largest output (the default norm) of the root, or of the sum over the unit multi-indices
  /// of the set if the root is negligible against it.
  double relToleranceReference() const {
    double ofRoot = 0.0, ofUnits = 0.0;
    for (size_t out = 0; out < nErr_; out++) {
      double sum = 0.0;
      for (const auto& [mi, active] : active_) {
        if (std::accumulate(mi.begin(), mi.end(), size_t{0}) == 1) sum += error(mi, out);
      }
      ofUnits = std::max(ofUnits, sum);
      ofRoot = std::max(ofRoot, error(MI(nDim_, 0), out));
    }
    return ofRoot > 1e-14 * ofUnits ? ofRoot : ofUnits;
  }

  bool toleranceReached() const {
    const double largest = std::ranges::max(estimate());
    if (criteria_.absTolerance > 0 && largest <= criteria_.absTolerance) return true;
    const bool rootRefined = !active_.at(MI(nDim_, 0));
    return criteria_.relTolerance > 0 && rootRefined &&
           largest <= criteria_.relTolerance * relToleranceReference();
  }

  /// Refinable active multi-indices, best first (value descending, then lexicographic).
  std::vector<MI> queue() const {
    std::vector<MI> q;
    for (const auto& [mi, active] : active_) {
      if (active && refinable(mi)) q.push_back(mi);
    }
    std::ranges::stable_sort(q, [this](const MI& a, const MI& b) {
      return ranking(a) > ranking(b);
    });  // std::map order = lexicographic, kept for ties
    return q;
  }

  std::optional<DimAdaptRefStopReason> stopReason() const {
    if (budgetStop_.has_value()) return budgetStop_;
    if (result_.added >= criteria_.minTensorGrids && toleranceReached()) {
      return DimAdaptRefStopReason::Tolerance;
    }
    if (queue().empty()) return DimAdaptRefStopReason::NoCandidates;
    if (result_.added >= criteria_.maxTensorGrids) return DimAdaptRefStopReason::MaxTensorGrids;
    if (result_.requested >= criteria_.maxEvaluations) return DimAdaptRefStopReason::MaxEvaluations;
    return std::nullopt;
  }

  void round() {
    const std::vector<MI> q = queue();
    const double best = ranking(q.front());
    const double threshold = criteria_.bulkThreshold > 0 ? criteria_.bulkThreshold * best : 0.0;
    size_t refined = 0;
    for (size_t pos = 0; pos < q.size() && pos < maxBulk_; pos++) {
      if (ranking(q[pos]) < threshold || !refineOne(q[pos])) break;
      refined++;
    }
    if (refined > 0) result_.rounds++;
  }

  bool refineOne(const MI& mi) {
    active_[mi] = false;
    std::vector<MI> candidates;
    size_t points = 0;
    for (size_t k = 0; k < nDim_; k++) {
      MI next = mi;
      next[k]++;
      if (next[k] > maxLevel_[k] || active_.contains(next) || !admissible(next)) continue;
      candidates.push_back(next);
      points += pointCount(next, offset_);
    }
    if (result_.added + candidates.size() > criteria_.maxTensorGrids) {
      budgetStop_ = DimAdaptRefStopReason::MaxTensorGrids;
    } else if (result_.requested + points > criteria_.maxEvaluations) {
      budgetStop_ = DimAdaptRefStopReason::MaxEvaluations;
    }
    if (budgetStop_.has_value()) {
      active_[mi] = true;
      return false;
    }
    for (const MI& c : candidates) active_[c] = true;
    result_.added += candidates.size();
    result_.requested += points;
    return true;
  }

  bool admissible(const MI& mi) const {
    for (size_t j = 0; j < nDim_; j++) {
      if (mi[j] == 0) continue;
      MI back = mi;
      back[j]--;
      const auto it = active_.find(back);
      if (it == active_.end() || it->second) return false;
    }
    return true;
  }

  DimAdaptRefCriteria criteria_;
  size_t maxBulk_, nErr_, nDim_ = 0;
  LvlType offset_;
  double rootFactor_;
  std::vector<LvlType> maxLevel_;
  std::map<MI, bool> active_;
  std::optional<DimAdaptRefStopReason> budgetStop_;
  ReferenceResult result_;
};

}  // namespace dim_adapt_ref_test
