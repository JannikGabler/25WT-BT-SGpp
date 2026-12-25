// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <cassert>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <sgpp/combigrid/constants.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_batch.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_criteria.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_indicator.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_stop_reason.hpp>
#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <sgpp/combigrid/miscellaneous/sparse_grid_nodes/sparse_grid_node_handler.hpp>
#include <sgpp/combigrid/multiindices/ct_coeff_mi_closure.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/criteria_validation.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/dim_adapt_ref_engine.hpp>
#include <sgpp/combigrid/tools/numerics/saturating_arithmetic.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace tools {
namespace dim_adapt_ref {

namespace {

constexpr size_t SATURATED = std::numeric_limits<size_t>::max();

// Throws if an indicator value is negative or NaN.
void checkIndicatorValue(const double value) {
  if (!(value >= 0.0)) {
    throw std::runtime_error("Returned a negative or NaN value.");
  }
}

/// The output norm of @p values (checked like an indicator value).
double normOf(const VectorNorm& norm, const std::span<const double> values) {
  const double value = norm(values);
  if (!(value >= 0.0)) {
    throw std::runtime_error("DimAdaptRefCriteria::outputNorm returned a negative or NaN value.");
  }
  return value;
}

// Throws if @p closure cannot be refined (empty) and validates @p criteria.
void checkInputs(const CTCoeffMIClosure& closure, const DimAdaptRefIndicator& indicator,
                 const DimAdaptRefCriteria& criteria) {
  if (closure.size() == 0) {
    throw std::invalid_argument("The grid has no tensor grids");
  }

  validateCriteria(criteria, closure.nDim(), indicator.nErrorContributions());
}

}  // namespace

DimAdaptRefEngine::DimAdaptRefEngine(const SGCoreAttributes& coreAttributes,
                                     CTCoeffMIClosure& closure, misc::SGNodeHandler& nodeHandler,
                                     DimAdaptRefIndicator& indicator, DimAdaptRefCriteria criteria)
    : coreAttributes_(coreAttributes),
      indicator_(indicator),
      criteria_(std::move(criteria)),
      nDim_(closure.nDim()),
      nErr_(indicator.nErrorContributions()),
      maxBulk_(effectiveMaxBulk(criteria_)),
      maxLevel_(maxLevelPerDim(criteria_, closure.nDim())),
      closure_(closure),
      nodeHandler_(nodeHandler),
      nodeCounts_(closure.nDim()),
      queue_(closure_) {
  assert(coreAttributes.nDim() == nDim_ && !nodeHandler.deltaNodes());
  checkInputs(closure_, indicator_, criteria_);  // criteria was moved into criteria_
}

DimAdaptRefStatistics DimAdaptRefEngine::run() {
  startTime_ = std::chrono::steady_clock::now();

  buildState();
  stats_.preparationSeconds = elapsedSeconds();
  stats_.indicatorReset = indicator_.adoptCoreAttributes(coreAttributes_);
  indicator_.beginRefinement(context());
  computeInitialBatch();

  std::optional<DimAdaptRefStopReason> reason;
  while (!(reason = checkStop()).has_value()) runRound();

  indicator_.endRefinement(context());
  finishStatistics(*reason);
  return std::move(stats_);
}

/// @name Start of the call
/// @{

// Active = maximal (the closure's flags; its index is built at the first refinement of a grid,
// then kept). Point counts in O(nnz) per multi-index (see @ref pointCount).
void DimAdaptRefEngine::buildState() {
  const size_t nMI = closure_.size();

  const std::span<const uint8_t> maximal = closure_.getMaximalFlags();
  active_.assign(maximal.begin(), maximal.end());
  probe_.assign(nDim_, 0);

  root_ = closure_.find(probe_);
  assert(root_ != CTCoeffMIClosure::NOT_FOUND);

  updateNodes();
  lvl0Product_ = lvl0Product();
  pointCounts_.resize(nMI);
  for (size_t idx = 0; idx < nMI; idx++) {
    pointCounts_[idx] = pointCount(closure_.getMI(idx));
  }

  ranking_.assign(nMI, 0.0);
  errors_.assign(nMI * nErr_, 0.0);
}

// The node lines come from the handler's storage; the lines it holds are reused (a no-op if the
// closure has no new levels, e.g. at the start of a call on a grid's own handler).
void DimAdaptRefEngine::updateNodes() { nodeHandler_.update(coreAttributes_, closure_.maxLvls()); }

/// Rebuilt for every hook: the views of the growing vectors move.
DimAdaptRefContext DimAdaptRefEngine::context() const noexcept {
  return {coreAttributes_, closure_, nodeHandler_, active_, pointCounts_};
}

// The active (maximal) multi-indices and the reference of the relative tolerance: the root and its
// forward neighbours (a root that is still active has none; its refinement computes them).
void DimAdaptRefEngine::computeInitialBatch() {
  std::vector<size_t> mis;
  for (size_t idx = 0; idx < closure_.size(); idx++) {
    if (active_[idx] != 0) {
      mis.push_back(idx);
    }
  }

  if (active_[root_] == 0) {
    mis.push_back(root_);

    for (size_t dim = 0; dim < nDim_ && criteria_.relTolerance > 0.0; dim++) {
      const size_t idx = closure_.forwardNeighbour(root_, dim);

      if (idx != CTCoeffMIClosure::NOT_FOUND && active_[idx] == 0) {
        mis.push_back(idx);
      }
    }
  }

  stats_.initialBatchSize = mis.size();
  computeBatch(mis);
}

/// @}

/// @name Indicator values
/// @{

void DimAdaptRefEngine::computeBatch(std::vector<size_t>& mis) {
  std::ranges::sort(mis, [this](const size_t a, const size_t b) {
    return pointCounts_[a] != pointCounts_[b] ? pointCounts_[a] > pointCounts_[b] : a < b;
  });

  batchRanking_.assign(mis.size(), 0.0);
  batchErrors_.assign(mis.size() * nErr_, 0.0);

  const auto start = std::chrono::steady_clock::now();

  indicator_.computeBatch(context(), {mis, batchRanking_, batchErrors_});
  stats_.indicatorSeconds +=
      std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
  storeBatchValues(mis);
}

void DimAdaptRefEngine::storeBatchValues(const std::span<const size_t> mis) {
  for (size_t pos = 0; pos < mis.size(); pos++) {
    const size_t idx = mis[pos];

    checkIndicatorValue(batchRanking_[pos]);
    ranking_[idx] = batchRanking_[pos];

    for (size_t out = 0; out < nErr_; out++) {
      checkIndicatorValue(batchErrors_[pos * nErr_ + out]);
      errors_[idx * nErr_ + out] = batchErrors_[pos * nErr_ + out];
    }

    if (active_[idx] != 0 && isRefinable(idx)) {
      queue_.push(idx, ranking_[idx]);
    }
  }
}

// A multi-index of the grid beyond maxLevel in some component is not refined.
bool DimAdaptRefEngine::isRefinable(const size_t idx) const noexcept {
  const LvlMIView lvls = closure_.getMI(idx);
  bool below = false;

  for (size_t dim = 0; dim < nDim_; dim++) {
    if (lvls[dim] > maxLevel_[dim]) return false;
    below = below || lvls[dim] < maxLevel_[dim];
  }

  return below;
}

/// @}

/// @name Stopping
/// @{

// Checked before every round; budgets that a round could not fit stop first.
std::optional<DimAdaptRefStopReason> DimAdaptRefEngine::checkStop() const {
  if (budgetStop_.has_value()) return budgetStop_;
  if (elapsedSeconds() >= criteria_.maxSeconds) return DimAdaptRefStopReason::MaxSeconds;
  if (stats_.addedTensorGrids >= criteria_.minTensorGrids && toleranceReached()) {
    return DimAdaptRefStopReason::Tolerance;
  }
  if (queue_.empty()) return DimAdaptRefStopReason::NoCandidates;
  if (stats_.addedTensorGrids >= criteria_.maxTensorGrids) {
    return DimAdaptRefStopReason::MaxTensorGrids;
  }
  if (stats_.requestedPoints >= criteria_.maxEvaluations) {
    return DimAdaptRefStopReason::MaxEvaluations;
  }
  return std::nullopt;
}

// While the root is active, the error estimate is the root's contribution itself: nothing to
// compare it with (an estimate of 0 would hold for every relative tolerance).
bool DimAdaptRefEngine::toleranceReached() const {
  const bool absolute = criteria_.absTolerance > 0.0;
  const bool relative = criteria_.relTolerance > 0.0 && active_[root_] == 0;
  if (!absolute && !relative) {
    return false;
  }

  const double error = normOf(criteria_.outputNorm, errorEstimate());

  return (absolute && error <= criteria_.absTolerance) ||
         (relative && error <= criteria_.relTolerance * relToleranceReference());
}

// Recomputed per check, like the reference (both are fixed within a call once the root is
// refined).
double DimAdaptRefEngine::rootErrorNorm() const {
  return normOf(criteria_.outputNorm, std::span(errors_).subspan(root_ * nErr_, nErr_));
}

double DimAdaptRefEngine::firstEstimateNorm() const {
  std::vector<double> estimate(nErr_, 0.0);

  for (size_t dim = 0; dim < nDim_; dim++) {
    const size_t idx = closure_.forwardNeighbour(root_, dim);

    if (idx != CTCoeffMIClosure::NOT_FOUND) {
      for (size_t out = 0; out < nErr_; out++) {
        estimate[out] += errors_[idx * nErr_ + out];
      }
    }
  }

  return normOf(criteria_.outputNorm, estimate);
}

double DimAdaptRefEngine::relToleranceReference() const {
  const double root = rootErrorNorm(), firstEstimate = firstEstimateNorm();
  return root <= constants::dim_adapt_ref::UNUSABLE_ROOT_RATIO * firstEstimate ? firstEstimate
                                                                               : root;
}

/// Summed in index order.
std::vector<double> DimAdaptRefEngine::errorEstimate() const {
  std::vector<double> estimate(nErr_, 0.0);
  for (size_t idx = 0; idx < closure_.size(); idx++) {
    if (active_[idx] != 0) {
      for (size_t out = 0; out < nErr_; out++) {
        estimate[out] += errors_[idx * nErr_ + out];
      }
    }
  }
  return estimate;
}

double DimAdaptRefEngine::maxActiveRankingValue() const noexcept {
  double best = 0.0;
  for (size_t idx = 0; idx < closure_.size(); idx++) {
    if (active_[idx] != 0) {
      best = std::max(best, ranking_[idx]);
    }
  }
  return best;
}

double DimAdaptRefEngine::elapsedSeconds() const {
  return std::chrono::duration<double>(std::chrono::steady_clock::now() - startTime_).count();
}

/// @}

/// @name Rounds
/// @{

void DimAdaptRefEngine::runRound() {
  selectBulk();
  markedOld_.clear();
  newMIs_.clear();

  size_t pos = 0;
  while (pos < bulk_.size() && refineOne(bulk_[pos])) {
    pos++;
  }
  for (; pos < bulk_.size(); pos++) {
    queue_.push(bulk_[pos], ranking_[bulk_[pos]]);
  }

  if (!markedOld_.empty()) {  // a budget stopped the round before any refinement
    stats_.rounds++;
    indicator_.markedOld(context(), markedOld_);

    if (!newMIs_.empty()) {
      updateNodes();
      computeBatch(newMIs_);
    }
  }
}

/// The best queued multi-indices: value at least theta times the best one, at most maxBulk.
void DimAdaptRefEngine::selectBulk() {
  bulk_.clear();

  const double threshold =
      criteria_.bulkThreshold > 0.0 ? criteria_.bulkThreshold * queue_.topValue() : 0.0;

  while (!queue_.empty() && bulk_.size() < maxBulk_ && queue_.topValue() >= threshold) {
    bulk_.push_back(queue_.pop());
  }
}

/// Marks @p idx old; if its candidates exceed a budget, @p idx stays active and the budget is
/// recorded.
bool DimAdaptRefEngine::refineOne(const size_t idx) {
  active_[idx] = 0;
  collectCandidates(idx);
  size_t points = 0;

  for (const auto& candidate : candidates_) {
    points = numerics::saturatingAdd(points, candidate.second);
  }

  if (candidates_.size() > criteria_.maxTensorGrids - stats_.addedTensorGrids) {
    budgetStop_ = DimAdaptRefStopReason::MaxTensorGrids;
  } else if (points > criteria_.maxEvaluations - stats_.requestedPoints) {
    budgetStop_ = DimAdaptRefStopReason::MaxEvaluations;
  }

  if (budgetStop_.has_value()) {
    active_[idx] = 1;
    return false;
  } else {
    insertCandidates(idx);
    markedOld_.push_back(idx);
    return true;
  }
}

/// probe_ holds the levels of @p idx (one component raised while a candidate is checked).
void DimAdaptRefEngine::collectCandidates(const size_t idx) {
  candidates_.clear();
  const LvlMIView lvls = closure_.getMI(idx);
  probe_.assign(lvls.begin(), lvls.end());
  support_.clear();

  for (size_t dim = 0; dim < nDim_; dim++) {
    if (lvls[dim] != 0) {
      support_.push_back(dim);
    }
  }

  for (size_t dim = 0; dim < nDim_; dim++) {
    const LvlType lvl = probe_[dim] + 1;

    if (lvl <= maxLevel_[dim]) {
      assert(closure_.findNeighbour(idx, dim, lvl) == CTCoeffMIClosure::NOT_FOUND);  // invariant

      probe_[dim] = lvl;
      const bool admissible =
          isAdmissible(dim, mi::changedHash(closure_.hash(idx), dim, lvl - 1, lvl));
      probe_[dim] = lvl - 1;

      if (admissible) {
        candidates_.emplace_back(dim, candidatePoints(idx, dim));
      }
    }
  }
}

/// The candidate's backward neighbour in @p dim is the multi-index just marked old; the others
/// lie in the dimensions of the parent's support.
bool DimAdaptRefEngine::isAdmissible(const size_t dim, const uint64_t hash) {
  for (const size_t k : support_) {
    if (k != dim) {
      const LvlType lvl = probe_[k];
      probe_[k] = lvl - 1;
      const size_t back = closure_.find(probe_, mi::changedHash(hash, k, lvl, lvl - 1));
      probe_[k] = lvl;

      if (back == CTCoeffMIClosure::NOT_FOUND || active_[back] != 0) {
        return false;
      }
    }
  }
  return true;
}

/// n(l + 1) / n(l) times the parent's count; recomputed if n(l) = 0 or the parent saturated.
size_t DimAdaptRefEngine::candidatePoints(const size_t idx, const size_t dim) {
  const LvlType lvl = probe_[dim];
  const size_t parent = pointCounts_[idx], from = nodeCount(dim, lvl);

  if (from != 0 && parent != SATURATED) {
    return numerics::saturatingMultiply(parent / from, nodeCount(dim, lvl + 1));
  }

  probe_[dim] = lvl + 1;
  const size_t points = pointCount(probe_);
  probe_[dim] = lvl;
  return points;
}

void DimAdaptRefEngine::insertCandidates(const size_t idx) {
  for (const auto& [dim, points] : candidates_) {
    newMIs_.push_back(closure_.insertNeighbour(idx, dim, closure_.getMI(idx)[dim] + 1));
    active_.push_back(1);
    pointCounts_.push_back(points);
    ranking_.push_back(0.0);
    errors_.resize(errors_.size() + nErr_, 0.0);
    stats_.requestedPoints = numerics::saturatingAdd(stats_.requestedPoints, points);
  }
  stats_.addedTensorGrids += candidates_.size();
}

/// @}

/// @name Point counts
/// @{

/// The regular nodes of the level (as @c misc::SGNodeHandler has them, without generating them).
size_t DimAdaptRefEngine::nodeCount(const size_t dim, const LvlType lvl) {
  std::vector<size_t>& counts = nodeCounts_[dim];

  while (counts.size() <= lvl) {
    counts.push_back(coreAttributes_.nNodes(dim, static_cast<LvlType>(counts.size())));
  }
  return counts[lvl];
}

/// The exact product of the level-0 node counts, or 0 if it overflows or has a factor 0.
size_t DimAdaptRefEngine::lvl0Product() {
  size_t product = 1;
  for (size_t dim = 0; dim < nDim_; dim++) {
    const size_t count = nodeCount(dim, 0);

    if (count == 0 || product > SATURATED / count) return 0;

    product *= count;
  }
  return product;
}

/**
 * The exact level-0 product divided by the level-0 counts of the non-zero components times their
 * counts: O(nnz) multiplications (refinement sets in high dimensions are sparse; all d factors per
 * multi-index made the state preparation at d = 100 2x slower); all d factors only if the level-0
 * product is not exact.
 */
size_t DimAdaptRefEngine::pointCount(const std::span<const LvlType> mi) {
  size_t product = 1;

  if (lvl0Product_ == 0) {
    for (size_t dim = 0; dim < nDim_; dim++) {
      product = numerics::saturatingMultiply(product, nodeCount(dim, mi[dim]));
    }
    return product;
  }

  size_t zeroPart = lvl0Product_;
  const LvlType* const lvls = mi.data();

  for (size_t dim = 0; dim < nDim_; dim++) {
    if (lvls[dim] != 0) {
      zeroPart /= nodeCounts_[dim][0];
      product = numerics::saturatingMultiply(product, nodeCount(dim, lvls[dim]));
    }
  }
  return numerics::saturatingMultiply(zeroPart, product);
}

/// @}

void DimAdaptRefEngine::finishStatistics(const DimAdaptRefStopReason reason) {
  stats_.stopReason = reason;
  stats_.nMI = closure_.size();
  stats_.nActive = static_cast<size_t>(std::ranges::count(active_, uint8_t{1}));

  if (nErr_ > 0) {
    stats_.errorEstimate = errorEstimate();
    stats_.rootErrorContributions.assign(errors_.begin() + root_ * nErr_,
                                         errors_.begin() + (root_ + 1) * nErr_);
    stats_.errorEstimateNorm = normOf(criteria_.outputNorm, stats_.errorEstimate);
    stats_.rootErrorNorm = rootErrorNorm();
    stats_.relToleranceReference = criteria_.relTolerance > 0.0 ? relToleranceReference() : 0.0;
  }

  stats_.maxRankingValue = maxActiveRankingValue();
  stats_.indicatorMemoryBytes = indicator_.memoryBytes();
  stats_.seconds = elapsedSeconds();
}

}  // namespace dim_adapt_ref
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
