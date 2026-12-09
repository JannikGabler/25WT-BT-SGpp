// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file refinement_engine.hpp
 * @brief The engine of one dimension-adaptive refinement call (Gerstner-Griebel with bulk
 * marking): state, selection, admissibility, budgets and stopping.
 */
#pragma once

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_context.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_criteria.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_indicator.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_statistics.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_stop_reason.hpp>
#include <sgpp/combigrid/grids/sparse_grid_base.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/mi_set.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/sparse_mi_entry.hpp>
#include <sgpp/combigrid/miscellaneous/sparse_grid_nodes/sparse_grid_nodes_handler.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/active_queue.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/refinement_result.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/tensor_grid_point_counter.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <utility>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace tools {
namespace dim_adapt_ref {

/**
 * @brief One refinement call: rebuilds the state from the grid, lets the indicator rank the
 * candidates and grows the multi-index set until a criterion stops it (see @c refine).
 *
 * <b>State.</b> The downwards-closed set (@c misc::dim_adapt_ref::MISet with incremental
 * coefficients), split into old and active multi-indices (active = candidates for refinement;
 * at the start the maximal multi-indices of the grid's set), the indicator's values per
 * multi-index, the queue of the refinable active multi-indices and the nodes of every
 * (dimension, level) of the set plus one level of headroom (for the point counts of candidates).
 *
 * <b>Round.</b> Select the bulk (queue order, value at least @f$\theta@f$ times the best, at most
 * maxBulk); refine its members in that order: mark old, collect the admissible forward neighbours
 * (all backward neighbours in the set and old, within maxLevel), insert them unless that would
 * exceed a budget (then the member stays active and the call stops after the round); inform the
 * indicator (@c markedOld) and compute the new multi-indices in one batch, largest first.
 *
 * Serial; the indicator may parallelize its batches. Not reusable: one object per call.
 */
class RefinementEngine {
 public:
  /**
   * @brief Prepares a call on @p grid (all arguments must outlive the engine).
   * @throws std::invalid_argument if @p criteria are inconsistent or @p grid has no tensor grids.
   */
  RefinementEngine(const SparseGridBase& grid, bool storesZeroCoeffs,
                   DimAdaptRefIndicator& indicator, const DimAdaptRefCriteria& criteria);

  /// @brief Runs the call; returns the refined set and the statistics.
  RefinementResult run();

 private:
  // TODO: Documentation of the private operations is missing (at least a @brief)
  /// @name Start of the call
  /// @{
  void reconstruct();
  void updateNodes();
  void computeInitialBatch();
  /// @}

  /// @name Indicator values
  /// @{
  void computeBatch(std::vector<size_t>& mis);
  void storeBatchValues(std::span<const size_t> mis);
  bool isRefinable(uint32_t idx) const noexcept;
  /// @}

  /// @name Stopping
  /// @{
  std::optional<DimAdaptRefStopReason> checkStop() const;
  bool toleranceReached() const;
  std::vector<double> errorEstimate() const;
  double maxActiveRankingValue() const noexcept;
  double elapsedSeconds() const;
  /// @}

  // TODO: Change uint32_t to size_t?
  /// @name Rounds
  /// @{
  void runRound();
  void selectBulk();
  bool refineOne(uint32_t idx);
  void collectCandidates(uint32_t idx);
  void buildCandidateKey(uint32_t idx, uint32_t dim, LvlType lvl);
  bool isAdmissible(uint32_t dim, uint64_t hash);
  void insertCandidates();
  /// @}

  /// @name Result
  /// @{
  void finishStatistics(DimAdaptRefStopReason reason);
  std::pair<LvlMIVec, std::vector<CTCoeffType>> collectTensorGrids() const;
  /// @}

  const SparseGridBase& grid_;       ///< The grid (read only).
  const bool storesZeroCoeffs_;      ///< Whether the result keeps coefficient-0 MIs.
  DimAdaptRefIndicator& indicator_;  ///< The indicator.
  // TODO: Hold a copy instead of a reference?
  const DimAdaptRefCriteria& criteria_;  ///< The criteria.
  const size_t nDim_;                    ///< Dimensionality.
  const size_t nErr_;                    ///< Error contributions per multi-index.
  const size_t maxBulk_;                 ///< Effective maxBulk.
  const std::vector<LvlType> maxLevel_;  ///< Per dimension: the maximum level.

  misc::dim_adapt_ref::MISet set_;   ///< The multi-index set.
  std::vector<uint8_t> active_;      ///< Per multi-index: active (1) or old (0).
  std::vector<size_t> pointCounts_;  ///< Per multi-index: grid points of its tensor grid.
  std::vector<double> ranking_;      ///< Per multi-index: ranking value.
  std::vector<double> errors_;       ///< Per multi-index: nErr_ error contributions.
  misc::SGNodesHandler nodes_;       ///< Nodes of the set with headroom.
  TensorGridPointCounter counter_;   ///< Point counts from @ref nodes_.
  DimAdaptRefContext context_;       ///< The indicator's view of the members above.
  ActiveQueue queue_;                ///< Refinable active multi-indices.
  uint32_t root_ = 0;                ///< Index of the root multi-index.

  std::optional<DimAdaptRefStopReason> budgetStop_;        ///< Set when a budget stopped a round.
  std::vector<uint32_t> bulk_;                             ///< Scratch: the bulk of a round.
  std::vector<size_t> markedOld_;                          ///< Scratch: refined in a round.
  std::vector<size_t> newMIs_;                             ///< Scratch: added in a round.
  std::vector<misc::dim_adapt_ref::SparseMIEntry> probe_;  ///< Scratch: a candidate key.
  std::vector<misc::dim_adapt_ref::SparseMIEntry> candKeys_;  ///< Candidates: keys.
  std::vector<size_t> candOffsets_;                           ///< Candidates: key offsets.
  std::vector<uint64_t> candHashes_;                          ///< Candidates: hashes.
  std::vector<size_t> candPoints_;                            ///< Candidates: grid points.
  std::vector<double> batchRanking_;  ///< Buffer of a batch: ranking values.
  std::vector<double> batchErrors_;   ///< Buffer of a batch: error contributions.

  DimAdaptRefStatistics stats_;                      ///< Statistics of the call.
  std::chrono::steady_clock::time_point startTime_;  ///< Start of the call.
};

}  // namespace dim_adapt_ref
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
