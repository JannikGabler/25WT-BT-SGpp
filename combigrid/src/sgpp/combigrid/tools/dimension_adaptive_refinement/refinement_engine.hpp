// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file refinement_engine.hpp
 * @brief The engine of one dimension-adaptive refinement call (Gerstner-Griebel with bulk
 * marking) and its entry point @c refine, shared by the grid types.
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
#include <sgpp/combigrid/miscellaneous/sparse_grid_nodes/sparse_grid_nodes_handler.hpp>
#include <sgpp/combigrid/multiindices/ct_coeff_mi_closure.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/active_queue.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/refinement_result.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <utility>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace tools {
namespace dim_adapt_ref {

/**
 * @brief Runs one refinement call on the tensor grids of @p grid without changing it: returns the
 * grown downwards closure with its coefficients and the statistics.
 *
 * Independent of the grid type: the engine works on the downwards closure of the grid's tensor
 * grids with their coefficients (0 for multi-indices the grid does not store: a @c SparseGrid
 * stores exactly those with a non-zero coefficient). Everything that can throw (criteria, engine,
 * indicator, node generation) runs here, before the grid is changed.
 *
 * @throws std::invalid_argument for inconsistent criteria or an empty grid; whatever the
 * indicator or the node generation throws; @c std::runtime_error if the indicator returns a
 * negative or NaN value.
 */
RefinementResult refine(const SparseGridBase& grid, DimAdaptRefIndicator& indicator,
                        const DimAdaptRefCriteria& criteria);

/**
 * @brief One refinement call (see @ref refine): builds the closure of the grid, lets the indicator
 * rank the candidates and grows the closure until a criterion stops it.
 *
 * <b>State.</b> The closure with its coefficients (@c CTCoeffMIClosure), split into old and
 * active multi-indices (active = candidates for refinement; at the start the maximal ones), the
 * indicator's values and the grid points per multi-index, the queue of the refinable active
 * multi-indices and the nodes of every (dimension, level) of the closure.
 *
 * <b>Round.</b> Select the bulk (queue order, value at least @f$\theta@f$ times the best, at most
 * maxBulk); refine its members in that order: mark old, collect the admissible forward neighbours
 * (within maxLevel, all backward neighbours old), insert them unless that would exceed a budget
 * (then the member stays active and the call stops after the round); inform the indicator
 * (@c markedOld), extend the nodes to the new levels and compute the new multi-indices in one
 * batch, largest first.
 *
 * <b>Invariant.</b> An active multi-index has no forward neighbour in the closure (a candidate
 * needs all its backward neighbours old; the active ones of the start are maximal), so the
 * forward neighbours of a refined multi-index need no lookup.
 *
 * Serial; the indicator may parallelize its batches. Not reusable: one object per call.
 */
class RefinementEngine {
 public:
  /**
   * @brief Prepares a call on @p grid (@p grid and @p indicator must outlive the engine).
   * @throws std::invalid_argument if @p criteria are inconsistent or @p grid has no tensor grids.
   */
  RefinementEngine(const SparseGridBase& grid, DimAdaptRefIndicator& indicator,
                   DimAdaptRefCriteria criteria);

  /// @brief Runs the call; returns the grown closure and the statistics.
  RefinementResult run();

 private:
  /// @name Start of the call
  /// @{
  /// @brief Builds the closure of the grid; active = maximal; point counts; value buffers.
  void buildState();
  /// @brief Extends the nodes to the closure's maximum levels (no-op if they are covered).
  void updateNodes();
  /// @brief Computes the values of the active multi-indices and of the root.
  void computeInitialBatch();
  /// @}

  /// @name Indicator values
  /// @{
  /// @brief Sorts @p mis largest first, lets the indicator compute them, stores the values.
  void computeBatch(std::vector<size_t>& mis);
  /// @brief Checks and stores the batch buffers; queues the refinable active multi-indices.
  void storeBatchValues(std::span<const size_t> mis);
  /// @brief Whether @p idx is within maxLevel and has a forward neighbour within it.
  bool isRefinable(size_t idx) const noexcept;
  /// @}

  /// @name Stopping
  /// @{
  /// @brief The reason to stop before the next round, if any.
  std::optional<DimAdaptRefStopReason> checkStop() const;
  /// @brief Whether the tolerance holds for every output.
  bool toleranceReached() const;
  /// @brief Per output: the sum of the error contributions of the active multi-indices.
  std::vector<double> errorEstimate() const;
  /// @brief The largest ranking value of an active multi-index (0 if none).
  double maxActiveRankingValue() const noexcept;
  /// @brief Seconds since the start of @ref run.
  double elapsedSeconds() const;
  /// @}

  /// @name Rounds
  /// @{
  /// @brief Selects the bulk, refines it and computes the new multi-indices.
  void runRound();
  /// @brief Pops the bulk of the round from the queue.
  void selectBulk();
  /// @brief Refines @p idx unless its candidates exceed a budget (then returns false).
  bool refineOne(size_t idx);
  /// @brief Collects the admissible forward neighbours of @p idx as (dimension, points).
  void collectCandidates(size_t idx);
  /// @brief Whether the backward neighbours of the candidate in @ref probe_ (hash @p hash) except
  /// the one in @p dim are in the closure and old.
  bool isAdmissible(size_t dim, uint64_t hash);
  /// @brief Grid points of the forward neighbour of @p idx in @p dim (O(1) from those of @p idx).
  size_t candidatePoints(size_t idx, size_t dim);
  /// @brief Inserts the candidates of @p idx.
  void insertCandidates(size_t idx);
  /// @}

  /// @name Point counts
  /// @{
  /// @brief Number of nodes of (dimension @p dim, level @p lvl) (count function + boundary rule).
  size_t nodeCount(size_t dim, LvlType lvl);
  /// @brief The exact product of the level-0 node counts, or 0 if it is not exact.
  size_t lvl0Product();
  /// @brief Grid points of the tensor grid @p mi (saturating; needs @ref lvl0Product_).
  size_t pointCount(std::span<const LvlType> mi);
  /// @}

  /// @brief Fills the statistics at the end of the call.
  void finishStatistics(DimAdaptRefStopReason reason);

  const SparseGridBase& grid_;           ///< The grid (read only).
  DimAdaptRefIndicator& indicator_;      ///< The indicator.
  const DimAdaptRefCriteria criteria_;   ///< The criteria.
  const size_t nDim_;                    ///< Dimensionality.
  const size_t nErr_;                    ///< Error contributions per multi-index.
  const size_t maxBulk_;                 ///< Effective maxBulk.
  const std::vector<LvlType> maxLevel_;  ///< Per dimension: the maximum level.

  CTCoeffMIClosure closure_;                     ///< The set with its coefficients.
  std::vector<uint8_t> active_;                  ///< Per multi-index: active (1) or old (0).
  std::vector<size_t> pointCounts_;              ///< Per multi-index: grid points.
  std::vector<double> ranking_;                  ///< Per multi-index: ranking value.
  std::vector<double> errors_;                   ///< Per multi-index: nErr_ error contributions.
  std::vector<std::vector<size_t>> nodeCounts_;  ///< Per dimension and level: node count.
  size_t lvl0Product_ = 0;                       ///< See @ref lvl0Product.
  misc::SGNodesHandler nodeHandler_;             ///< Nodes of the closure.
  DimAdaptRefContext context_;                   ///< The indicator's view of the members above.
  ActiveQueue queue_;                            ///< Refinable active multi-indices.
  size_t root_ = 0;                              ///< Index of the root multi-index.

  std::optional<DimAdaptRefStopReason> budgetStop_;    ///< Set when a budget stopped a round.
  std::vector<size_t> bulk_;                           ///< Scratch: the bulk of a round.
  std::vector<size_t> markedOld_;                      ///< Scratch: refined in a round.
  std::vector<size_t> newMIs_;                         ///< Scratch: added in a round.
  std::vector<std::pair<size_t, size_t>> candidates_;  ///< Scratch: (dimension, points).
  std::vector<LvlType> probe_;                         ///< Scratch: a candidate's levels.
  std::vector<size_t> support_;                        ///< Scratch: non-zero dims of a parent.
  std::vector<double> batchRanking_;                   ///< Buffer of a batch: ranking values.
  std::vector<double> batchErrors_;                    ///< Buffer of a batch: error contributions.

  DimAdaptRefStatistics stats_;                      ///< Statistics of the call.
  std::chrono::steady_clock::time_point startTime_;  ///< Start of the call.
};

}  // namespace dim_adapt_ref
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
