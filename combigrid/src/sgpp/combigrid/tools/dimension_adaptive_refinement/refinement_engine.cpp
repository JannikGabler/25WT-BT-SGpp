// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <optional>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_batch.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_criteria.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_indicator.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_stop_reason.hpp>
#include <sgpp/combigrid/grids/sparse_grid_base.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/mi_hash.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/mi_set.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/sparse_mi_entry.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/criteria_validation.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/refinement_engine.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/state_reconstruction.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/tensor_grid_point_counter.hpp>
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

using misc::dim_adapt_ref::MISet;
using misc::dim_adapt_ref::SparseMIEntry;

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

RefinementEngine::RefinementEngine(const SparseGridBase& grid, const bool storesZeroCoeffs,
                                   DimAdaptRefIndicator& indicator,
                                   const DimAdaptRefCriteria& criteria)
    : grid_(checkedGrid(grid, indicator, criteria)),
      storesZeroCoeffs_(storesZeroCoeffs),
      indicator_(indicator),
      criteria_(criteria),
      nDim_(grid.nDim()),
      nErr_(indicator.nErrorContributions()),
      maxBulk_(effectiveMaxBulk(criteria)),
      maxLevel_(maxLevelPerDim(criteria, grid.nDim())),
      set_(grid.nDim()),
      nodes_(grid.getNodeStorage()),
      context_(grid.getCoreAttributes(), set_, active_, nodes_, pointCounts_),
      queue_(set_) {}

RefinementResult RefinementEngine::run() {
  startTime_ = std::chrono::steady_clock::now();
  reconstruct();
  stats_.reconstructionSeconds = elapsedSeconds();
  stats_.indicatorReset = indicator_.adoptCoreAttributes(grid_.getCoreAttributes());
  indicator_.beginRefinement(context_);
  computeInitialBatch();

  std::optional<DimAdaptRefStopReason> reason;
  while (!(reason = checkStop()).has_value()) runRound();

  indicator_.endRefinement(context_);
  finishStatistics(*reason);
  return {collectTensorGrids(), std::move(stats_)};
}

/// @name Start of the call
/// @{

void RefinementEngine::reconstruct() {
  reconstructState(grid_, storesZeroCoeffs_, set_, active_);  // active = maximal
  root_ = set_.find({}, 0);
  updateNodes();
  pointCounts_.resize(set_.size());
  for (uint32_t idx = 0; idx < set_.size(); idx++) {
    pointCounts_[idx] = counter_.count(set_.entries(idx));
  }
  ranking_.assign(set_.size(), 0.0);
  errors_.assign(set_.size() * nErr_, 0.0);
}

/**
 * Per dimension the levels of the set plus one (within maxLevel), so that the point counts of all
 * candidates of the next round are known; regenerated only when the set outgrows the headroom
 * (the node lines come from the grid's storage and are shared).
 */
void RefinementEngine::updateNodes() {
  bool covered = nodes_.nDim() == nDim_;
  LvlMIVec wanted(nDim_, 1);
  for (size_t dim = 0; dim < nDim_; dim++) {
    const LvlType lvl = set_.maxLvl(dim);
    wanted(0, dim) = std::max(lvl, std::min<LvlType>(lvl + 1, maxLevel_[dim]));
    covered = covered && nodes_.maxLvl(dim) >= wanted(0, dim);
  }
  if (covered) return;
  nodes_ =
      sparse_grid_node_generation::genSGNodesHandler(grid_.getCoreAttributes(), wanted,
                                                     /*deltaNodes=*/false, grid_.getNodeStorage());
  counter_ = TensorGridPointCounter(nodes_);
}

/// The active (maximal) multi-indices and the root, the reference of the relative tolerance.
void RefinementEngine::computeInitialBatch() {
  std::vector<size_t> mis;
  for (uint32_t idx = 0; idx < set_.size(); idx++) {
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
  const auto start = std::chrono::steady_clock::now();
  indicator_.computeBatch(context_, {mis, batchRanking_, batchErrors_});
  stats_.indicatorSeconds +=
      std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
  storeBatchValues(mis);
}

void RefinementEngine::storeBatchValues(const std::span<const size_t> mis) {
  for (size_t pos = 0; pos < mis.size(); pos++) {
    const auto idx = static_cast<uint32_t>(mis[pos]);
    checkIndicatorValue(batchRanking_[pos]);
    ranking_[idx] = batchRanking_[pos];
    for (size_t out = 0; out < nErr_; out++) {
      checkIndicatorValue(batchErrors_[pos * nErr_ + out]);
      errors_[idx * nErr_ + out] = batchErrors_[pos * nErr_ + out];
    }
    if (active_[idx] != 0 && isRefinable(idx)) queue_.push(idx, ranking_[idx]);
  }
}

/// Whether some forward neighbour of @p idx is within maxLevel (in every component: a multi-index
/// of the grid beyond maxLevel is not refined).
bool RefinementEngine::isRefinable(const uint32_t idx) const noexcept {
  const LvlMIView lvls = set_.levels(idx);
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

/// Per output the sum of the error contributions of the active multi-indices (in index order).
std::vector<double> RefinementEngine::errorEstimate() const {
  std::vector<double> estimate(nErr_, 0.0);
  for (size_t idx = 0; idx < set_.size(); idx++) {
    if (active_[idx] == 0) continue;
    for (size_t out = 0; out < nErr_; out++) estimate[out] += errors_[idx * nErr_ + out];
  }
  return estimate;
}

double RefinementEngine::maxActiveRankingValue() const noexcept {
  double best = 0.0;
  for (size_t idx = 0; idx < set_.size(); idx++) {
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

/**
 * Marks @p idx old and inserts its admissible forward neighbours, unless they exceed a budget:
 * then @p idx stays active, the budget is recorded and false is returned.
 */
bool RefinementEngine::refineOne(const uint32_t idx) {
  active_[idx] = 0;
  collectCandidates(idx);
  size_t points = 0;
  for (const size_t p : candPoints_) points = saturatingAdd(points, p);
  const size_t nCandidates = candHashes_.size();
  if (nCandidates > criteria_.maxTensorGrids - stats_.addedTensorGrids) {
    budgetStop_ = DimAdaptRefStopReason::MaxTensorGrids;
  } else if (points > criteria_.maxEvaluations - stats_.requestedPoints) {
    budgetStop_ = DimAdaptRefStopReason::MaxEvaluations;
  }
  if (budgetStop_.has_value()) {
    active_[idx] = 1;
    return false;
  }
  insertCandidates();
  markedOld_.push_back(idx);
  return true;
}

/// The forward neighbours of @p idx that are absent, within maxLevel and admissible (@p idx is
/// refinable: its other components are within maxLevel).
void RefinementEngine::collectCandidates(const uint32_t idx) {
  candKeys_.clear();
  candOffsets_.assign(1, 0);
  candHashes_.clear();
  candPoints_.clear();
  const LvlMIView lvls = set_.levels(idx);
  for (size_t dim = 0; dim < nDim_; dim++) {
    const auto dim32 = static_cast<uint32_t>(dim);
    const LvlType lvl = lvls[dim] + 1;
    if (lvl > maxLevel_[dim] || set_.findNeighbour(idx, dim32, lvl) != MISet::NONE) continue;
    buildCandidateKey(idx, dim32, lvl);
    const uint64_t hash = misc::dim_adapt_ref::changedHash(set_.hash(idx), dim, lvl - 1, lvl);
    if (!isAdmissible(dim32, hash)) continue;
    candKeys_.insert(candKeys_.end(), probe_.begin(), probe_.end());
    candOffsets_.push_back(candKeys_.size());
    candHashes_.push_back(hash);
    candPoints_.push_back(counter_.count(probe_));
  }
}

/// Writes the key of multi-index @p idx with component @p dim set to @p lvl > 0 into probe_.
void RefinementEngine::buildCandidateKey(const uint32_t idx, const uint32_t dim,
                                         const LvlType lvl) {
  probe_.clear();
  bool placed = false;
  for (const SparseMIEntry& e : set_.entries(idx)) {
    if (!placed && e.dim >= dim) {
      probe_.push_back({dim, lvl});
      placed = true;
      if (e.dim == dim) continue;
    }
    probe_.push_back(e);
  }
  if (!placed) probe_.push_back({dim, lvl});
}

/// Whether every backward neighbour of the candidate in probe_ (with hash @p hash) except the
/// one in @p dim (the multi-index just marked old) is in the set and old.
bool RefinementEngine::isAdmissible(const uint32_t dim, const uint64_t hash) {
  for (SparseMIEntry& e : probe_) {
    if (e.dim == dim) continue;
    const LvlType lvl = e.lvl;
    const uint64_t backwardHash = misc::dim_adapt_ref::changedHash(hash, e.dim, lvl, lvl - 1);
    e.lvl = lvl - 1;
    const uint32_t j = set_.find(probe_, backwardHash);
    e.lvl = lvl;
    if (j == MISet::NONE || active_[j] != 0) return false;
  }
  return true;
}

void RefinementEngine::insertCandidates() {
  for (size_t c = 0; c < candHashes_.size(); c++) {
    const std::span<const SparseMIEntry> key(candKeys_.data() + candOffsets_[c],
                                             candKeys_.data() + candOffsets_[c + 1]);
    newMIs_.push_back(set_.insert(key, candHashes_[c]));
    active_.push_back(1);
    pointCounts_.push_back(candPoints_[c]);
    ranking_.push_back(0.0);
    errors_.resize(errors_.size() + nErr_, 0.0);
    stats_.requestedPoints = saturatingAdd(stats_.requestedPoints, candPoints_[c]);
  }
  stats_.addedTensorGrids += candHashes_.size();
}

/// @}

/// @name Result
/// @{

void RefinementEngine::finishStatistics(const DimAdaptRefStopReason reason) {
  stats_.stopReason = reason;
  stats_.nMI = set_.size();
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

/// The set's multi-indices in index order (all, or those with a non-zero coefficient).
std::pair<LvlMIVec, std::vector<CTCoeffType>> RefinementEngine::collectTensorGrids() const {
  const std::span<const CTCoeffType> coefficients = set_.coefficients();
  const size_t nTG =
      storesZeroCoeffs_ ? coefficients.size()
                        : coefficients.size() -
                              static_cast<size_t>(std::ranges::count(coefficients, CTCoeffType{0}));
  std::pair<LvlMIVec, std::vector<CTCoeffType>> result{LvlMIVec(nDim_, nTG), {}};
  result.second.reserve(nTG);
  LvlType* out = result.first.data();
  for (uint32_t idx = 0; idx < coefficients.size(); idx++) {
    if (!storesZeroCoeffs_ && coefficients[idx] == 0) continue;
    std::memcpy(out, set_.levels(idx).data(), nDim_ * sizeof(LvlType));
    out += nDim_;
    result.second.push_back(coefficients[idx]);
  }
  return result;
}

/// @}

}  // namespace dim_adapt_ref
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
