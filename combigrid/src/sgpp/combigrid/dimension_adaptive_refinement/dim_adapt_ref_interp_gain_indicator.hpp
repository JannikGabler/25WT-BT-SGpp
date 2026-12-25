// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file dim_adapt_ref_interp_gain_indicator.hpp
 * @brief Built-in indicator of the dimension-adaptive refinement for global interpolation: the size
 * of the increment of the interpolant of a multi-index.
 */
#pragma once

#include <cstddef>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_batch.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_context.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_indicator.hpp>
#include <sgpp/combigrid/functions/source_functions/source_function.hpp>
#include <sgpp/combigrid/functions/source_functions/vector_source_function.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/increment_weight_table.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/mi_record_map.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <vector>

namespace sgpp {
namespace combigrid {

/**
 * @brief Refines a grid for the global interpolation (@c interpolate) of a source function: ranks a
 * multi-index @f$\vec{\ell}@f$ by how much its tensor grid changes the interpolant,
 * @f$\max_x |\Delta_{\vec{\ell}} f(x)|@f$ over a fixed set of points x. This is also its error
 * contribution, so the tolerance criteria refer to the maximum interpolation error.
 *
 * - Recommended alone (not times @c DimAdaptRefNewPointsIndicator) and with a
 *   @c CachedSourceFunc: without a cache, a point shared by several tensor grids is evaluated for
 *   each of them.
 * - The points: 64 pseudo-random points in the domain, the same in every run, or points of the
 *   user, e.g. where the interpolant will be evaluated. The refinement does not evaluate the source
 *   function at them. They are a sample: what a multi-index changes only far away from all of
 *   them is not seen.
 * - Any node family, growth function and boundary offset; scalar (@c SourceFunc) or vector-valued
 *   (@c VectorSourceFunc) functions. For m outputs there are m error contributions; the ranking
 *   value is their norm (@ref setOutputNorm, default: the maximum).
 * - Keeps the error contributions of the multi-indices it computed across refinement calls, until
 *   it is used with other core attributes (domain, nodes, growth, boundary offset). On a grid
 *   it has not seen it computes only the active multi-indices and the root.
 *
 * @code
 * CachedSourceFunc f(myFunc);                 // every point evaluated once, across calls
 * DimAdaptRefInterpGainIndicator gain(f);
 * SparseGrid grid(CompleteSGGenInstr(0, nDim));
 * DimAdaptRefCriteria criteria;
 * criteria.relTolerance = 1e-4;
 * criteria.maxEvaluations = 100000;
 * grid.refine(gain, criteria);
 * const double value = interpolate(f, point, grid);  // no new evaluation
 * @endcode
 *
 * @warning Do not use @c DimAdaptRefQuadGainIndicator for interpolation instead: the increments of
 * effects that are linear or point-symmetric about the center of the domain integrate to 0, so it
 * neither refines them nor reports them in its error estimate.
 *
 * @note Prefer @c ClenshawCurtisNodes. The interpolant on equidistant nodes diverges for many
 * functions, and the indicator then follows the divergence.
 *
 * @note If f is 0 at the grid points of the root multi-index, a relative tolerance is met at once:
 * set @c DimAdaptRefCriteria::minTensorGrids or an absolute tolerance.
 *
 * <b>Values.</b> @f$\Delta_{\vec{\ell}} f = \bigotimes_k (U_{\ell_k} - U_{\ell_k - 1}) f@f$ with
 * the 1D interpolation @f$U_l@f$ of the node family on level l (@f$U_{-1} = 0@f$), i.e. the
 * alternating sum of the tensor-grid interpolants over the backward box; the interpolant of a
 * downwards-closed set is @f$\sum_{\vec{\ell}} \Delta_{\vec{\ell}} f@f$. For nested levels this is
 * exact. For other levels (e.g. first-type Chebyshev nodes) the increment is that of the
 * interpolant on @f$\vec{\ell}@f$ instead of f, which needs no function values besides those on
 * @f$\vec{\ell}@f$. The error estimate of a call is the sum over the active multi-indices.
 *
 * <b>Cost.</b> One evaluation per grid point of a computed tensor grid, plus work proportional to
 * the number of points times the number of outputs (64 points, one output: about 17 ns). Memory: 8
 * bytes per point for every node of every (dimension, level), i.e. 512 KiB per 1000 nodes; bound
 * very deep levels with @c DimAdaptRefCriteria::maxLevel. The weights of a level of non-nested
 * nodes cost O(n^2) once.
 *
 * <b>Parallelism.</b> A batch is computed in parallel over its multi-indices; the source function
 * is called concurrently then. The values do not depend on the number of threads. An exception of
 * the source function ends the call (see @c SparseGridBase::refine for the grid); the indicator may
 * be used further. The ranking norm is called serially.
 */
class DimAdaptRefInterpGainIndicator : public DimAdaptRefIndicator {
 public:
  /**
   * @brief Creates the indicator for @p sourceFunc.
   * @param sourceFunc Source function (by reference, not copied: it must outlive the indicator;
   *                   a @c CachedSourceFunc keeps its cache).
   * @param points     Points (in the domain of the grid) at which the increments are compared;
   *                   empty: the built-in points. Their dimensionality has to be that of the grids,
   *                   else @c refine throws @c std::invalid_argument.
   * @throws std::invalid_argument if the points have different sizes or a coordinate is not finite.
   */
  explicit DimAdaptRefInterpGainIndicator(const SourceFunc& sourceFunc,
                                          std::vector<base::DataVector> points = {});

  /// @brief Not from a temporary (e.g. a callable converted to a @c SourceFunc): the indicator
  /// keeps a reference.
  explicit DimAdaptRefInterpGainIndicator(SourceFunc&& sourceFunc,
                                          std::vector<base::DataVector> points = {}) = delete;

  /**
   * @brief Creates the indicator for the vector-valued @p sourceFunc (m outputs).
   * @param sourceFunc Source function (by reference, not copied: it must outlive the indicator;
   *                   a @c CachedVectorSourceFunc keeps its cache).
   * @param points     See the constructor for a @c SourceFunc.
   * @throws std::invalid_argument if the points have different sizes or a coordinate is not finite.
   */
  explicit DimAdaptRefInterpGainIndicator(const VectorSourceFunc& sourceFunc,
                                          std::vector<base::DataVector> points = {});

  /// @brief Not from a temporary: the indicator keeps a reference.
  explicit DimAdaptRefInterpGainIndicator(VectorSourceFunc&& sourceFunc,
                                          std::vector<base::DataVector> points = {}) = delete;

  /// @brief Returns the number of outputs m of the function (1 for a @c SourceFunc): one error
  /// contribution per output.
  size_t nErrorContributions() const override { return nOutputs_; }

  /**
   * @brief Sets the norm that maps the m error contributions of a multi-index to its ranking value
   * (default: @c maxNorm()); takes effect at the next refinement call. Without effect on
   * scalar functions for the built-in norms. Outputs of very different magnitudes:
   * @c relativeMaxNorm, also as @c DimAdaptRefCriteria::outputNorm.
   * @throws std::invalid_argument if @p norm is empty or throws @c std::invalid_argument for m
   *         values (e.g. @c weightedMaxNorm with another number of weights).
   */
  void setOutputNorm(VectorNorm norm);

  /// @brief Prepares the points and the 1D weights for the levels of the set.
  void beginRefinement(const DimAdaptRefContext& context) override;

  /// @brief Computes the increments of the multi-indices of @p batch it has no values for.
  void computeBatch(const DimAdaptRefContext& context, const DimAdaptRefBatch& batch) override;

  /// @brief Calls @c finishOperatorCall of the source function once.
  void endRefinement(const DimAdaptRefContext& context) override;

  /// @brief Returns the memory of the kept data (error contributions per multi-index with their
  /// keys, 1D weights at the points).
  size_t memoryBytes() const override;

  /// @brief Drops the kept data (not the points given by the user).
  void clear() override;

 private:
  /// @brief Creates the indicator without a source function.
  DimAdaptRefInterpGainIndicator(size_t nOutputs, std::vector<base::DataVector> points);

  /// @brief Computes the m error contributions of the multi-indices at the positions @ref fresh_
  /// of @p batch, in parallel.
  void computeFresh(const DimAdaptRefContext& context, const DimAdaptRefBatch& batch) const;

  /// The scalar source function (exactly one of the two is set).
  const SourceFunc* scalarFunc_ = nullptr;
  /// The vector-valued source function.
  const VectorSourceFunc* vectorFunc_ = nullptr;
  /// Number of outputs m (1 for a scalar function).
  size_t nOutputs_;
  /// Norm of the error contributions = ranking value.
  VectorNorm rankingNorm_;
  /// The points of the user in domain coordinates; empty: the built-in points.
  std::vector<base::DataVector> givenPoints_;

  /// The points in normalized coordinates (empty: not determined yet for the current domain).
  std::vector<base::DataVector> unitPoints_;
  /// The 1D weights of the increments at the points, across calls.
  misc::dim_adapt_ref::IncrementWeightTable weights_;
  /// Per multi-index (by content): its m error contributions, across calls.
  misc::dim_adapt_ref::MIRecordMap<double> values_;
  /// Scratch: positions in the current batch without kept values.
  std::vector<size_t> fresh_;
};

}  // namespace combigrid
}  // namespace sgpp
