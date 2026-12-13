// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file dim_adapt_ref_quad_gain_indicator.hpp
 * @brief Built-in indicator of the dimension-adaptive refinement for quadrature: the size of the
 * quadrature increment of a multi-index.
 */
#pragma once

#include <cstddef>
#include <limits>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_batch.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_context.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_indicator.hpp>
#include <sgpp/combigrid/functions/source_functions/source_function.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/mi_record_map.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/quad_weights_per_level.hpp>
#include <span>
#include <vector>

namespace sgpp {
namespace combigrid {

/**
 * @brief Refines a grid for the quadrature of a source function: ranks a multi-index
 * @f$\vec{\ell}@f$ by the size of its quadrature increment @f$|\Delta_{\vec{\ell}} Q|@f$ (its
 * contribution to the integral); also its error contribution, so the tolerance criteria work. After
 * a refinement call, @ref getIntegral is the quadrature of the refined grid.
 *
 * - Evaluates the source function at every grid point of every tensor grid it computes, like
 *   @c quadrature: without a cache, a point shared by several tensor grids is evaluated for each
 *   of them. Pass a @c CachedSourceFunc (by reference; it must outlive the indicator) to evaluate
 *   every point once, and combine the gain with a cost (@c DimAdaptRefCompositeProductIndicator
 *   with @c DimAdaptRefNewPointsIndicator): the recommended setup (example below).
 * - Keeps @f$Q_{\vec{\ell}}@f$ of every multi-index it computed across refinement calls, so a
 *   further call computes only new multi-indices. The first call on a grid it has not seen
 *   (e.g. a complete grid) computes @f$Q_{\vec{\ell}}@f$ of the grid's whole downwards closure
 * (also the multi-indices with coefficient 0). The data is dropped when the indicator is used with
 *   other core attributes (domain, nodes, growth, boundary offset).
 * - @f$Q_{\vec{\ell}}@f$ is computed as by @c quadrature on a @c SparseGrid (same 1D rules
 *   @c NodeFamily::getQuadRule, same kernel): @ref getIntegral equals @c quadrature of the refined
 *   grid within round-off. For equidistant nodes this is the integral of the piecewise polynomial
 *   interpolant of the quadrature rule, not of @c interpolate's global polynomial.
 *
 * @code
 * CachedSourceFunc f(myFunc);              // every point evaluated once, across calls
 * DimAdaptRefQuadGainIndicator gain(f);
 * DimAdaptRefNewPointsIndicator newPoints;                       // 1 / (new grid points)
 * DimAdaptRefCompositeProductIndicator profit(gain, newPoints);  // |Delta Q| per new grid point
 * SparseGrid grid(CompleteSGGenInstr(0, nDim));
 * DimAdaptRefCriteria criteria;
 * criteria.relTolerance = 1e-6;
 * criteria.maxEvaluations = 100000;
 * grid.refine(profit, criteria);
 * const double integral = gain.getIntegral();  // == quadrature(f, grid) within round-off
 * @endcode
 *
 * <b>Values.</b> @f$Q_{\vec{\ell}}@f$ is the tensor-product quadrature on the full tensor grid
 * @f$\vec{\ell}@f$ (domain volume included) and
 * @f$\Delta_{\vec{\ell}} Q = \sum_{\vec{z} \in \{0,1\}^d, \vec{\ell} - \vec{z} \geq 0}
 * (-1)^{|\vec{z}|_1} Q_{\vec{\ell} - \vec{z}}@f$ over the backward box (compensated sum), so that
 * the quadrature of a downwards-closed set is @f$\sum_{\vec{\ell}} \Delta_{\vec{\ell}} Q =
 * \sum_{\vec{\ell}} c_{\vec{\ell}} Q_{\vec{\ell}}@f$. Ranking value and error contribution are
 * @f$|\Delta_{\vec{\ell}} Q|@f$; the error estimate of a call is the sum over the active
 * multi-indices. Values do not depend on the number of threads.
 *
 * <b>Parallelism.</b> A batch is computed in parallel over its multi-indices (one tensor grid per
 * work item, largest first); the source function is called concurrently then. An exception of the
 * source function ends the call (see @c SparseGrid::refine for the grid); the values computed
 * before stay valid, so the indicator may be used further.
 *
 * @note C++ only for now (Python bindings follow).
 */
class DimAdaptRefQuadGainIndicator : public DimAdaptRefIndicator {
 public:
  /**
   * @brief Creates the indicator for @p sourceFunc.
   * @param sourceFunc Source function (by reference, not copied: it must outlive the indicator;
   *                   a @c CachedSourceFunc keeps its cache).
   */
  explicit DimAdaptRefQuadGainIndicator(const SourceFunc& sourceFunc) : sourceFunc_(sourceFunc) {}

  /// @brief Not from a temporary (e.g. a callable converted to a @c SourceFunc): the indicator
  /// keeps a reference.
  explicit DimAdaptRefQuadGainIndicator(SourceFunc&& sourceFunc) = delete;

  /// @brief Returns 1: one error contribution, @f$|\Delta_{\vec{\ell}} Q|@f$.
  size_t nErrorContributions() const override { return 1; }

  /// @brief Computes @f$Q_{\vec{\ell}}@f$ of every multi-index of the set it has no value for.
  void beginRefinement(const DimAdaptRefContext& context) override;

  /// @brief Computes @f$Q_{\vec{\ell}}@f$ of the new multi-indices of @p batch and
  /// @f$|\Delta_{\vec{\ell}} Q|@f$ of all of them.
  void computeBatch(const DimAdaptRefContext& context, const DimAdaptRefBatch& batch) override;

  /// @brief Computes @ref getIntegral of the refined set and calls @c finishOperatorCall of the
  /// source function once.
  void endRefinement(const DimAdaptRefContext& context) override;

  /// @brief Returns the memory of the kept data (values per multi-index with their keys, weights).
  size_t memoryBytes() const override;

  /// @brief Drops the kept data (the next call computes the whole set again).
  void clear() override;

  /**
   * @brief Returns the quadrature of the grid after the last successful refinement call with this
   * indicator (@f$\sum_{\vec{\ell}} c_{\vec{\ell}} Q_{\vec{\ell}}@f$, compensated), NaN before the
   * first one.
   */
  double getIntegral() const noexcept { return integral_; }

 private:
  /// @brief Points @ref qOfIdx_ to the kept values of the set (NaN where there is none).
  void gatherKnownValues(const DimAdaptRefContext& context);
  /// @brief Computes @f$Q_{\vec{\ell}}@f$ of the multi-indices @p mis (in parallel) and keeps them.
  void computeValues(const DimAdaptRefContext& context, std::span<const size_t> mis);
  /// @brief Extends the weights to the levels of the set and @ref qOfIdx_ to its size.
  void prepare(const DimAdaptRefContext& context);

  const SourceFunc& sourceFunc_;  ///< The source function.

  /// Per multi-index (by content): @f$Q_{\vec{\ell}}@f$ on the unit hypercube, across calls.
  misc::dim_adapt_ref::MIRecordMap<double> values_;
  /// 1D quadrature weights per (dimension, level), across calls.
  misc::dim_adapt_ref::QuadWeightsPerLevel weights_;
  /// Per multi-index of the current call: @f$Q_{\vec{\ell}}@f$ (NaN: not known yet).
  std::vector<double> qOfIdx_;
  /// Scratch: multi-indices of the current batch without a value.
  std::vector<size_t> fresh_;
  /// Domain volume of the current call.
  double volume_ = 1.0;
  /// See @ref getIntegral.
  double integral_ = std::numeric_limits<double>::quiet_NaN();
};

}  // namespace combigrid
}  // namespace sgpp
