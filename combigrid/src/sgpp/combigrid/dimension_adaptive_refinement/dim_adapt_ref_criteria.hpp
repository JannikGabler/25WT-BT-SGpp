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
 * - Vector-valued functions: the tolerance compares norms over the outputs (@ref outputNorm). For
 *   outputs of very different magnitudes, use @c relativeMaxNorm here and in the indicator.
 *
 * @code
 * DimAdaptRefCriteria criteria;
 * criteria.relTolerance = 1e-6;
 * criteria.maxEvaluations = 100000;
 * grid.refine(indicator, criteria);
 * @endcode
 */
struct DimAdaptRefCriteria {
  /// @name Tolerance (0: off)
  /// The call stops when @f$\|\eta\| \leq \max(\mathrm{relTolerance} \cdot \|e_{\vec{0}}\|,
  /// \mathrm{absTolerance})@f$: @f$\eta@f$ is the error estimate per output (the sum of the error
  /// contributions of the active multi-indices), @f$e_{\vec{0}}@f$ the root's error contributions
  /// (the first increment) and @f$\|\cdot\|@f$ the @ref outputNorm (the identity for one output,
  /// e.g. a scalar function; the default maximum stops when every output meets the threshold of
  /// the largest). Needs an indicator with error contributions
  /// (@c DimAdaptRefIndicator::nErrorContributions).
  /// @{

  /// Relative tolerance (relative to the root's error contribution).
  double relTolerance = 0.0;
  /// Absolute tolerance (the threshold is the larger of both).
  double absTolerance = 0.0;
  /// Norm over the outputs of the error estimate and of the root's contributions (not empty; it
  /// must accept @c nErrorContributions values; see @c VectorNorm). Also gives
  /// @c DimAdaptRefStatistics::errorEstimateNorm / @c rootErrorNorm.
  VectorNorm outputNorm = maxNorm();

  /// @}

  /// @name Budgets of the call
  /// @{

  /// The tolerance does not stop the call before this many multi-indices were added by it.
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
