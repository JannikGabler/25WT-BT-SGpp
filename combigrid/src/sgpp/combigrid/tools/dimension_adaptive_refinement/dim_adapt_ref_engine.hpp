// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file dim_adapt_ref_engine.hpp
 * @brief The engine of one dimension-adaptive refinement call (Gerstner-Griebel with bulk
 * marking), independent of the grid type.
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
#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <sgpp/combigrid/miscellaneous/sparse_grid_nodes/sparse_grid_node_handler.hpp>
#include <sgpp/combigrid/multiindices/ct_coeff_mi_closure.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/active_queue.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <utility>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace tools {
namespace dim_adapt_ref {

/**
 * @brief One refinement call: lets the indicator rank the candidates and grows a closure (usually
 * the grid's own, in place) until a criterion stops it.
 *
 * Independent of the grid type: the caller passes the core attributes, the closure and a handler
 * of regular nodes (a @c SparseGrid its own handler, which the engine extends with the closure).
 * The criteria are validated before anything is changed; the caller updates the grid afterwards
 * (order, meta values) if multi-indices were added (@c DimAdaptRefStatistics::addedTensorGrids).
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
class DimAdaptRefEngine {
 public:
  /**
   * @brief Prepares a call on @p closure (every argument must outlive the engine).
   * @param coreAttributes Core attributes of the grid (nodes, counts, domain, boundary offset).
   * @param closure        The set to grow (not empty).
   * @param nodeHandler    Handler of regular nodes from the grid's node cache (updated to the
   *                       closure's levels during the call).
   * @param indicator      The indicator.
   * @param criteria       The criteria.
   * @throws std::invalid_argument if @p criteria are inconsistent or @p closure is empty
   *         (nothing changed).
   */
  DimAdaptRefEngine(const SGCoreAttributes& coreAttributes, CTCoeffMIClosure& closure,
                    misc::SGNodeHandler& nodeHandler, DimAdaptRefIndicator& indicator,
                    DimAdaptRefCriteria criteria);

  /**
   * @brief Runs the call (grows the closure); returns the statistics.
   * @throws whatever the indicator or the node generation throws; @c std::runtime_error if the
   *         indicator returns a negative or NaN value (then the closure may have grown).
   */
  DimAdaptRefStatistics run();

 private:
  /// @name Start of the call
  /// @{
  /// @brief Active = maximal; node handler; point counts; value buffers.
  void buildState();
  /// @brief Extends the node handler to the closure's maximum levels (no-op if they are covered).
  void updateNodes();
  /// @brief The indicator's view of the current state.
  DimAdaptRefContext context() const noexcept;
  /// @brief Computes the values of the active multi-indices and of the root (with a relative
  /// tolerance also of the root's forward neighbours).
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
  /// @brief Whether one of the tolerances holds (the relative one only once the root is refined).
  bool toleranceReached() const;
  /// @brief The output norm of the root's error contributions.
  double rootErrorNorm() const;
  /// @brief The output norm of the summed error contributions of the root's forward neighbours,
  /// i.e. of the error estimate right after the root's refinement (0 without neighbours).
  double firstEstimateNorm() const;
  /// @brief The reference of the relative tolerance: @ref rootErrorNorm, or @ref firstEstimateNorm
  /// if the root's contributions are 0 or only round-off compared with it.
  double relToleranceReference() const;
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

  const SGCoreAttributes& coreAttributes_;  ///< Of the grid.
  DimAdaptRefIndicator& indicator_;         ///< The indicator.
  const DimAdaptRefCriteria criteria_;      ///< The criteria.
  const size_t nDim_;                       ///< Dimensionality.
  const size_t nErr_;                       ///< Error contributions per multi-index.
  const size_t maxBulk_;                    ///< Effective maxBulk.
  const std::vector<LvlType> maxLevel_;     ///< Per dimension: the maximum level.

  CTCoeffMIClosure& closure_;                    ///< The set with its coefficients.
  misc::SGNodeHandler& nodeHandler_;             ///< Regular nodes of the closure.
  std::vector<size_t> pointCounts_;              ///< Per multi-index: grid points (saturating).
  std::vector<uint8_t> active_;                  ///< Per multi-index: active (1) or old (0).
  std::vector<double> ranking_;                  ///< Per multi-index: ranking value.
  std::vector<double> errors_;                   ///< Per multi-index: nErr_ error contributions.
  std::vector<std::vector<size_t>> nodeCounts_;  ///< Per dimension and level: node count.
  ActiveQueue queue_;                            ///< Refinable active multi-indices.
  size_t lvl0Product_ = 0;                       ///< See @ref lvl0Product.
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
