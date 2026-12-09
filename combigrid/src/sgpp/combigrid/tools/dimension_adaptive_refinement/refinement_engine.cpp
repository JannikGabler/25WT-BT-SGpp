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
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_batch.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_criteria.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_indicator.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_stop_reason.hpp>
#include <sgpp/combigrid/grids/sparse_grid_base.hpp>
#include <sgpp/combigrid/miscellaneous/hashing/mi_hash.hpp>
#include <sgpp/combigrid/multiindices/ct_coeff_mi_closure.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/criteria_validation.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/refinement_engine.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/refinement_result.hpp>
#include <sgpp/combigrid/tools/numerics/saturating_arithmetic.hpp>
#include <sgpp/combigrid/tools/sparse_grid_generation/sparse_grid_node_generation.hpp>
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

/// Throws if an indicator value is negative or NaN.
void checkIndicatorValue(const double value) {
  if (!(value >= 0.0)) {
    throw std::runtime_error("Returned a negative or NaN value");
  }
}

/// Throws if @p grid cannot be refined (no tensor grids) and validates @p criteria.
const SparseGridBase& checkedGrid(const SparseGridBase& grid, const DimAdaptRefIndicator& indicator,
                                  const DimAdaptRefCriteria& criteria) {
  if (grid.nTG() == 0) throw std::invalid_argument("The grid has no tensor grids");
  validateCriteria(criteria, grid.nDim(), indicator.nErrorContributions());
  return grid;
}

}  // namespace

RefinementResult refine(const SparseGridBase& grid, DimAdaptRefIndicator& indicator,
                        const DimAdaptRefCriteria& criteria) {
  return RefinementEngine(grid, indicator, criteria).run();
}

RefinementEngine::RefinementEngine(const SparseGridBase& grid, DimAdaptRefIndicator& indicator,
                                   DimAdaptRefCriteria criteria)
    : grid_(checkedGrid(grid, indicator, criteria)),
      indicator_(indicator),
      criteria_(std::move(criteria)),
      nDim_(grid.nDim()),
      nErr_(indicator.nErrorContributions()),
      maxBulk_(effectiveMaxBulk(criteria_)),
      maxLevel_(maxLevelPerDim(criteria_, grid.nDim())),
      closure_(grid.nDim()),
      nodeCounts_(grid.nDim()),
      nodeHandler_(grid.getNodeStorage()),
      context_(grid.getCoreAttributes(), closure_, nodeHandler_, active_),
      queue_(closure_) {}

RefinementResult RefinementEngine::run() {
  startTime_ = std::chrono::steady_clock::now();
  buildState();
  stats_.reconstructionSeconds = elapsedSeconds();
  stats_.indicatorReset = indicator_.adoptCoreAttributes(grid_.getCoreAttributes());
  indicator_.beginRefinement(context_);
  computeInitialBatch();

  std::optional<DimAdaptRefStopReason> reason;
  while (!(reason = checkStop()).has_value()) runRound();

  indicator_.endRefinement(context_);
  finishStatistics(*reason);
  return {std::move(closure_), std::move(stats_)};
}

/// @name Start of the call
/// @{

/// The closure adds the missing backward neighbours of the grid's tensor grids with coefficient
/// 0 (a SparseGrid stores exactly its non-zero ones; a DeltasSparseGrid is closed already).
void RefinementEngine::buildState() {
  closure_ = CTCoeffMIClosure(grid_.getLevels(), grid_.getCoefficients());
  const size_t nMI = closure_.size();
  active_.resize(nMI);
  for (size_t idx = 0; idx < nMI; idx++) active_[idx] = closure_.isMaximal(idx) ? 1 : 0;
  probe_.assign(nDim_, 0);
  root_ = closure_.find(probe_);
  assert(root_ != CTCoeffMIClosure::NOT_FOUND);
  updateNodes();
  lvl0Product_ = lvl0Product();
  pointCounts_.resize(nMI);
  for (size_t idx = 0; idx < nMI; idx++) pointCounts_[idx] = pointCount(closure_[idx]);
  ranking_.assign(nMI, 0.0);
  errors_.assign(nMI * nErr_, 0.0);
}

/// The node lines come from the grid's storage; the lines the old handler holds are reused.
void RefinementEngine::updateNodes() {
  bool covered = nodeHandler_.nDim() == nDim_;
  for (size_t dim = 0; covered && dim < nDim_; dim++) {
    covered = nodeHandler_.maxLvl(dim) >= closure_.maxLvl(dim);
  }
  if (covered) return;
  LvlMIVec maxima(nDim_, 1);
  for (size_t dim = 0; dim < nDim_; dim++) maxima(0, dim) = closure_.maxLvl(dim);
  nodeHandler_ = sparse_grid_node_generation::genSGNodesHandler(
      grid_.getCoreAttributes(), maxima, /*deltaNodes=*/false, grid_.getNodeStorage());
}

/// The active (maximal) multi-indices and the root, the reference of the relative tolerance.
void RefinementEngine::computeInitialBatch() {
  std::vector<size_t> mis;
  for (size_t idx = 0; idx < closure_.size(); idx++) {
    if (active_[idx] != 0) mis.push_back(idx);
  }
  if (active_[root_] == 0) mis.push_back(root_);
  stats_.initialBatchSize = mis.size();
  computeBatch(mis);
}

/// @}

/// @name Indicator values
/// @{

void RefinementEngine::computeBatch(std::vector<size_t>& mis) {
  std::ranges::sort(mis, [this](const size_t a, const size_t b) {
    return pointCounts_[a] != pointCounts_[b] ? pointCounts_[a] > pointCounts_[b] : a < b;
  });
  batchRanking_.assign(mis.size(), 0.0);
  batchErrors_.assign(mis.size() * nErr_, 0.0);
  closure_.coefficients();  // a lazy strategy computes here, before concurrent reads
  const auto start = std::chrono::steady_clock::now();
  indicator_.computeBatch(context_, {mis, batchRanking_, batchErrors_});
  stats_.indicatorSeconds +=
      std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
  storeBatchValues(mis);
}

void RefinementEngine::storeBatchValues(const std::span<const size_t> mis) {
  for (size_t pos = 0; pos < mis.size(); pos++) {
    const size_t idx = mis[pos];
    checkIndicatorValue(batchRanking_[pos]);
    ranking_[idx] = batchRanking_[pos];
    for (size_t out = 0; out < nErr_; out++) {
      checkIndicatorValue(batchErrors_[pos * nErr_ + out]);
      errors_[idx * nErr_ + out] = batchErrors_[pos * nErr_ + out];
    }
    if (active_[idx] != 0 && isRefinable(idx)) queue_.push(idx, ranking_[idx]);
  }
}

/// A multi-index of the grid beyond maxLevel in some component is not refined.
bool RefinementEngine::isRefinable(const size_t idx) const noexcept {
  const LvlMIView lvls = closure_[idx];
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

/// Checked before every round; budgets that a round could not fit stop first.
std::optional<DimAdaptRefStopReason> RefinementEngine::checkStop() const {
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

bool RefinementEngine::toleranceReached() const {
  const double rel = criteria_.relTolerance, abs = criteria_.absTolerance;
  if (rel <= 0.0 && abs <= 0.0) return false;
  const std::vector<double> estimate = errorEstimate();
  for (size_t out = 0; out < nErr_; out++) {
    if (estimate[out] > std::max(rel * errors_[root_ * nErr_ + out], abs)) return false;
  }
  return true;
}

/// Summed in index order.
std::vector<double> RefinementEngine::errorEstimate() const {
  std::vector<double> estimate(nErr_, 0.0);
  for (size_t idx = 0; idx < closure_.size(); idx++) {
    if (active_[idx] == 0) continue;
    for (size_t out = 0; out < nErr_; out++) estimate[out] += errors_[idx * nErr_ + out];
  }
  return estimate;
}

double RefinementEngine::maxActiveRankingValue() const noexcept {
  double best = 0.0;
  for (size_t idx = 0; idx < closure_.size(); idx++) {
    if (active_[idx] != 0) best = std::max(best, ranking_[idx]);
  }
  return best;
}

double RefinementEngine::elapsedSeconds() const {
  return std::chrono::duration<double>(std::chrono::steady_clock::now() - startTime_).count();
}

/// @}

/// @name Rounds
/// @{

void RefinementEngine::runRound() {
  selectBulk();
  markedOld_.clear();
  newMIs_.clear();
  size_t pos = 0;
  while (pos < bulk_.size() && refineOne(bulk_[pos])) pos++;
  for (; pos < bulk_.size(); pos++) queue_.push(bulk_[pos], ranking_[bulk_[pos]]);
  if (markedOld_.empty()) return;  // a budget stopped the round before any refinement

  stats_.rounds++;
  indicator_.markedOld(context_, markedOld_);
  if (newMIs_.empty()) return;
  updateNodes();
  computeBatch(newMIs_);
}

/// The best queued multi-indices: value at least theta times the best one, at most maxBulk.
void RefinementEngine::selectBulk() {
  bulk_.clear();
  const double threshold =
      criteria_.bulkThreshold > 0.0 ? criteria_.bulkThreshold * queue_.topValue() : 0.0;
  while (!queue_.empty() && bulk_.size() < maxBulk_ && queue_.topValue() >= threshold) {
    bulk_.push_back(queue_.pop());
  }
}

/// Marks @p idx old; if its candidates exceed a budget, @p idx stays active and the budget is
/// recorded.
bool RefinementEngine::refineOne(const size_t idx) {
  active_[idx] = 0;
  collectCandidates(idx);
  size_t points = 0;
  for (const auto& candidate : candidates_)
    points = numerics::saturatingAdd(points, candidate.second);
  if (candidates_.size() > criteria_.maxTensorGrids - stats_.addedTensorGrids) {
    budgetStop_ = DimAdaptRefStopReason::MaxTensorGrids;
  } else if (points > criteria_.maxEvaluations - stats_.requestedPoints) {
    budgetStop_ = DimAdaptRefStopReason::MaxEvaluations;
  }
  if (budgetStop_.has_value()) {
    active_[idx] = 1;
    return false;
  }
  insertCandidates(idx);
  markedOld_.push_back(idx);
  return true;
}

/// probe_ holds the levels of @p idx (one component raised while a candidate is checked).
void RefinementEngine::collectCandidates(const size_t idx) {
  candidates_.clear();
  const LvlMIView lvls = closure_[idx];
  probe_.assign(lvls.begin(), lvls.end());
  support_.clear();
  for (size_t dim = 0; dim < nDim_; dim++) {
    if (lvls[dim] != 0) support_.push_back(dim);
  }
  for (size_t dim = 0; dim < nDim_; dim++) {
    const LvlType lvl = probe_[dim] + 1;
    if (lvl > maxLevel_[dim]) continue;
    assert(closure_.findNeighbour(idx, dim, lvl) == CTCoeffMIClosure::NOT_FOUND);  // invariant
    probe_[dim] = lvl;
    const bool admissible =
        isAdmissible(dim, misc::mi_hash::changedHash(closure_.hash(idx), dim, lvl - 1, lvl));
    probe_[dim] = lvl - 1;
    if (admissible) candidates_.emplace_back(dim, candidatePoints(idx, dim));
  }
}

/// The candidate's backward neighbour in @p dim is the multi-index just marked old; the others
/// lie in the dimensions of the parent's support.
bool RefinementEngine::isAdmissible(const size_t dim, const uint64_t hash) {
  for (const size_t k : support_) {
    if (k == dim) continue;
    const LvlType lvl = probe_[k];
    probe_[k] = lvl - 1;
    const size_t back = closure_.find(probe_, misc::mi_hash::changedHash(hash, k, lvl, lvl - 1));
    probe_[k] = lvl;
    if (back == CTCoeffMIClosure::NOT_FOUND || active_[back] != 0) return false;
  }
  return true;
}

/// n(l + 1) / n(l) times the parent's count; recomputed if n(l) = 0 or the parent saturated.
size_t RefinementEngine::candidatePoints(const size_t idx, const size_t dim) {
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

void RefinementEngine::insertCandidates(const size_t idx) {
  for (const auto& [dim, points] : candidates_) {
    newMIs_.push_back(closure_.insertNeighbour(idx, dim, closure_[idx][dim] + 1));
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

/// Regular nodes: the count function's inner nodes plus the two boundary nodes from the boundary
/// level offset on (as @c genSGNodesHandler has them, without generating them).
size_t RefinementEngine::nodeCount(const size_t dim, const LvlType lvl) {
  std::vector<size_t>& counts = nodeCounts_[dim];
  const SGCoreAttributes& attributes = grid_.getCoreAttributes();
  while (counts.size() <= lvl) {
    const auto next = static_cast<LvlType>(counts.size());
    const bool boundary = sparse_grid_node_generation::includesBoundary(attributes, next, false);
    counts.push_back(static_cast<size_t>(attributes.getLvl2GPCntFuncForDim(dim)(next)) +
                     (boundary ? 2 : 0));
  }
  return counts[lvl];
}

/// The exact product of the level-0 node counts, or 0 if it overflows or has a factor 0.
size_t RefinementEngine::lvl0Product() {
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
 * counts: O(nnz) multiplications (refinement sets in high dimensions are sparse); all d factors
 * only if the level-0 product is not exact.
 */
size_t RefinementEngine::pointCount(const std::span<const LvlType> mi) {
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
    if (lvls[dim] == 0) continue;
    zeroPart /= nodeCounts_[dim][0];
    product = numerics::saturatingMultiply(product, nodeCount(dim, lvls[dim]));
  }
  return numerics::saturatingMultiply(zeroPart, product);
}

/// @}

void RefinementEngine::finishStatistics(const DimAdaptRefStopReason reason) {
  stats_.stopReason = reason;
  stats_.nMI = closure_.size();
  stats_.nActive = static_cast<size_t>(std::ranges::count(active_, uint8_t{1}));
  if (nErr_ > 0) {
    stats_.errorEstimate = errorEstimate();
    stats_.rootErrorContributions.assign(errors_.begin() + root_ * nErr_,
                                         errors_.begin() + (root_ + 1) * nErr_);
  }
  stats_.maxRankingValue = maxActiveRankingValue();
  stats_.indicatorMemoryBytes = indicator_.memoryBytes();
  stats_.seconds = elapsedSeconds();
}

}  // namespace dim_adapt_ref
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
