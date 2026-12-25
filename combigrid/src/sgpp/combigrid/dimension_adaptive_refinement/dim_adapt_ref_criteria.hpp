// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file dim_adapt_ref_criteria.hpp
 * @brief Stopping criteria and bulk-marking parameters of a dimension-adaptive refinement call.
 */
#pragma once

#include <cstddef>
#include <limits>
#include <sgpp/combigrid/functions/norms/default_norms.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <vector>

namespace sgpp {
namespace combigrid {

/**
 * @brief Stopping criteria and bulk-marking parameters of one refinement call
 * (@c SparseGridBase::refine); a plain struct, every field has a default.
 *
 * The call stops as soon as one criterion holds (@c DimAdaptRefStopReason). At least one
 * criterion that bounds the call must be set (a tolerance, @ref maxTensorGrids,
 * @ref maxEvaluations, @ref maxSeconds or a finite @ref maxLevel in every dimension), else
 * @c refine throws @c std::invalid_argument; so it does for inconsistent values and for a
 * tolerance with an indicator without error contributions.
 *
 * - The budgets @ref maxTensorGrids, @ref maxEvaluations and @ref maxSeconds count per call
 *   (what this call adds / requests / spends), so an iterative use gets a new budget per call.
 *   @ref maxTensorGrids and @ref maxEvaluations are never exceeded: a selected multi-index whose
 *   refinement would exceed one is not refined, and the call stops.
 * - @ref minTensorGrids only delays the tolerance stop; the budgets always stop.
 * - Set a budget next to a tolerance: without one, a call whose tolerance lies below the round-off
 *   of the function values does not end.
 * - Vector-valued functions: the tolerance compares norms over the outputs (@ref outputNorm). For
 *   outputs of very different magnitudes, use @c relativeMaxNorm here and in the indicator.
 *
 * @code
 * DimAdaptRefCriteria criteria;
 * criteria.relTolerance = 1e-6;
 * criteria.maxEvaluations = 100000;
 * criteria.absTolerance = 1e-12;
 * // Avoid a call that ends without any refinement (e.g. the root's contributions is nearly 0).
 * criteria.minTensorGrids = 1;
 * grid.refine(indicator, criteria);
 * @endcode
 */
struct DimAdaptRefCriteria {
  /// @name Tolerances (0: off)
  /// The call stops as soon as one of them holds for @f$\|\eta\|@f$: @f$\eta@f$ is the error
  /// estimate per output (the sum of the error contributions of the active multi-indices) and
  /// @f$\|\cdot\|@f$ the @ref outputNorm (the identity for one output, e.g. a scalar function; the
  /// default maximum stops when every output meets the threshold of the largest). They need an
  /// indicator with error contributions (@c DimAdaptRefIndicator::nErrorContributions).
  ///
  /// @warning The estimate only knows the grid points and the multi-indices refined so far. One
  /// with the contribution 0 is refined after all others, so a tolerance may be met although a part
  /// of the function was never seen: a function that is 0 on every line through the center parallel
  /// to an axis (e.g. @f$x_0^2 x_1^2@f$ on @f$[-1, 1]^2@f$) ends after the first refinement, and of
  /// @f$\sin(2 \pi x_0) \exp(x_1)@f$ on @f$[0, 1]^2@f$ the influence of @f$x_1@f$ is missed (0 for
  /// @f$x_0 = 1/2@f$). If in doubt, compare with @ref bulkThreshold = 0, which also refines such
  /// multi-indices (1 to 9 times the evaluations for functions without this problem).
  /// @{

  /// Relative tolerance: holds if @f$\|\eta\| \leq \mathrm{relTolerance} \cdot
  /// \|e_{\vec{0}}\|@f$ with the error contributions @f$e_{\vec{0}}@f$ of the root (the first
  /// increment: the size of the function at the coarsest grid, e.g. its value at the center of the
  /// domain). If the root's contributions are 0 or only round-off, it is relative to the error
  /// estimate right after the root's refinement instead (the sum over the root's forward
  /// neighbours). Not checked before the root is refined. The reference used is
  /// @c DimAdaptRefStatistics::relToleranceReference.
  /// @note Never met for quadrature if the integral is 0 by symmetry (e.g. @f$x_0@f$ on
  /// @f$[-1, 1]@f$): all contributions are round-off. Set @ref absTolerance or a budget.
  double relTolerance = 0.0;
  /// Absolute tolerance: holds if @f$\|\eta\| \leq \mathrm{absTolerance}@f$.
  /// @warning Also checked on a grid with only the root, where the estimate is the size of the
  /// function at the root's points: if it is 0 or small there, the call ends without a refinement,
  /// also if a relative tolerance is set. Set @ref minTensorGrids to 1 for the first call then.
  double absTolerance = 0.0;
  /// Norm over the outputs of the error estimate and of the root's contributions (not empty; it
  /// must accept @c nErrorContributions values; see @c VectorNorm). Also gives
  /// @c DimAdaptRefStatistics::errorEstimateNorm / @c rootErrorNorm.
  VectorNorm outputNorm = maxNorm();

  /// @}

  /// @name Budgets of the call
  /// @{

  /// The tolerances do not stop the call before this many multi-indices were added by it (counted
  /// per call: a further call on a grid that already meets the tolerance refines it again).
  size_t minTensorGrids = 0;
  /// At most this many multi-indices are added by the call (to the downwards-closed set; a
  /// @c SparseGrid stores only those with a non-zero coefficient).
  size_t maxTensorGrids = std::numeric_limits<size_t>::max();
  /// At most this many grid points are requested by the call: the sum of the grid points of the
  /// tensor grids of the added multi-indices (what an indicator evaluates without a cache; with
  /// a cached source function the real evaluations are fewer, see its statistics).
  size_t maxEvaluations = std::numeric_limits<size_t>::max();
  /// Wall time of the call in seconds, checked between rounds (a round may exceed it; the result
  /// then depends on the machine and its load).
  double maxSeconds = std::numeric_limits<double>::infinity();

  /// @}

  /// @name Set restriction
  /// @{

  /// Maximum level per component: empty = unlimited, one entry = all dimensions, else one entry
  /// per dimension. Multi-indices beyond it are never added (the grid's own may exceed it).
  std::vector<LvlType> maxLevel;

  /// @}

  /// @name Bulk marking
  /// Per round, the active multi-indices with a ranking value of at least
  /// bulkThreshold times the largest one are refined, at most maxBulk of them (ties: the
  /// lexicographically smaller multi-index first).
  /// @{

  /// Threshold @f$\theta \in [0, 1]@f$ (1: only the best ones; 0: up to maxBulk per round).
  double bulkThreshold = 0.5;
  /// Maximum number of multi-indices refined per round (0: 4 times the number of OpenMP threads,
  /// which makes the result depend on the thread count; set it to get the same result with any
  /// number of threads).
  size_t maxBulk = 0;

  /// @}
};

}  // namespace combigrid
}  // namespace sgpp
