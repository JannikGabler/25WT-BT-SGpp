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

#include <cmath>
#include <cstddef>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_batch.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_context.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_indicator.hpp>
#include <sgpp/combigrid/functions/source_functions/source_function.hpp>
#include <sgpp/combigrid/functions/source_functions/vector_source_function.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/node_weight_table.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/mi_record_map.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace misc {
namespace dim_adapt_ref {
// Forward declaration
struct QuadGainScratch;
}  // namespace dim_adapt_ref
}  // namespace misc

/**
 * @brief Refines a grid for the quadrature of a source function: ranks a multi-index
 * @f$\vec{\ell}@f$ by the size of its quadrature increment @f$|\Delta_{\vec{\ell}} Q|@f$ (its
 * contribution to the integral); also its error contribution, so the tolerance criteria work. After
 * a refinement call, @ref getIntegral is the quadrature of the refined grid.
 *
 * - Scalar (@c SourceFunc) or vector-valued (@c VectorSourceFunc, m outputs) functions: for m
 *   outputs, the error contributions are the m increments @f$|\Delta_{\vec{\ell}} Q_k|@f$ and the
 *   ranking value is their norm (@ref setOutputNorm, default: the maximum); @ref getIntegral has m
 *   values. Output k gives the values of the scalar indicator on output k within round-off.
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
 *   @c NodeFamilyBase::getQuadRule, same kernel): @ref getIntegral equals @c quadrature of the
 *   refined grid within round-off. For equidistant nodes this is the integral of the piecewise
 *   polynomial interpolant of the quadrature rule, not of @c interpolate's global polynomial.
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
 * const double integral = gain.getIntegral()[0];  // == quadrature(f, grid) within round-off
 * @endcode
 *
 * Vector-valued (one evaluation gives all outputs; the call stops when the maximum over the outputs
 * of the error estimate meets the tolerance, @c DimAdaptRefCriteria::outputNorm):
 * @code
 * CachedVectorSourceFunc f(myVectorFunc, nOutputs);
 * DimAdaptRefQuadGainIndicator gain(f);
 * // Optional, for outputs of very different magnitudes: the same relative accuracy of all outputs
 * const VectorNorm norm = relativeMaxNorm(estimateOutputMagnitudes(f, genInstr.getDomain()));
 * gain.setOutputNorm(norm);
 * criteria.outputNorm = norm;
 * grid.refine(gain, criteria);
 * const base::DataVector integrals = gain.getIntegral();  // == quadrature(f, grid)
 * @endcode
 *
 * <b>Values.</b> @f$Q_{\vec{\ell}}@f$ is the tensor-product quadrature on the full tensor grid
 * @f$\vec{\ell}@f$ (domain volume included) and
 * @f$\Delta_{\vec{\ell}} Q = \sum_{\vec{z} \in \{0,1\}^d, \vec{\ell} - \vec{z} \geq 0}
 * (-1)^{|\vec{z}|_1} Q_{\vec{\ell} - \vec{z}}@f$ over the backward box (compensated sum), so that
 * the quadrature of a downwards-closed set is @f$\sum_{\vec{\ell}} \Delta_{\vec{\ell}} Q =
 * \sum_{\vec{\ell}} c_{\vec{\ell}} Q_{\vec{\ell}}@f$. Error contributions
 * @f$e_k = |\Delta_{\vec{\ell}} Q_k|@f$ per output, ranking value the norm of @f$(e_k)_k@f$ (for
 * one output: @f$|\Delta_{\vec{\ell}} Q|@f$ with every built-in norm); the error estimate of a call
 * is the sum over the active multi-indices, per output. Values do not depend on the number of
 * threads.
 *
 * <b>Parallelism.</b> A batch is computed in parallel over its multi-indices (one tensor grid per
 * work item, largest first); the source function is called concurrently then. An exception of the
 * source function ends the call (see @c SparseGridBase::refine for the grid); the values computed
 * before stay valid, so the indicator may be used further. The ranking norm is called serially.
 */
class DimAdaptRefQuadGainIndicator : public DimAdaptRefIndicator {
 public:
  /**
   * @brief Creates the indicator for @p sourceFunc.
   * @param sourceFunc Source function (by reference, not copied: it must outlive the indicator;
   *                   a @c CachedSourceFunc keeps its cache).
   */
  explicit DimAdaptRefQuadGainIndicator(const SourceFunc& sourceFunc);

  /// @brief Not from a temporary (e.g. a callable converted to a @c SourceFunc): the indicator
  /// keeps a reference.
  explicit DimAdaptRefQuadGainIndicator(SourceFunc&& sourceFunc) = delete;

  /**
   * @brief Creates the indicator for the vector-valued @p sourceFunc (m outputs).
   * @param sourceFunc Source function (by reference, not copied: it must outlive the indicator;
   *                   a @c CachedVectorSourceFunc keeps its cache).
   */
  explicit DimAdaptRefQuadGainIndicator(const VectorSourceFunc& sourceFunc);

  /// @brief Not from a temporary: the indicator keeps a reference.
  explicit DimAdaptRefQuadGainIndicator(VectorSourceFunc&& sourceFunc) = delete;

  /// @brief Returns the number of outputs m of the function (1 for a @c SourceFunc): one error
  /// contribution @f$|\Delta_{\vec{\ell}} Q_k|@f$ per output.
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
   * indicator (@f$\sum_{\vec{\ell}} c_{\vec{\ell}} Q_{\vec{\ell}}@f$, compensated), one value per
   * output (one for a scalar function); NaN before the first one.
   */
  base::DataVector getIntegral() const { return integral_; }

 private:
  /// @brief Points @ref qOfIdx_ to the kept values of the set (NaN where there is none).
  void gatherKnownValues(const DimAdaptRefContext& context);
  /// @brief Computes @f$Q_{\vec{\ell}}@f$ of the multi-indices @p mis (in parallel) and keeps them.
  void computeValues(const DimAdaptRefContext& context, std::span<const size_t> mis);
  /// @brief Computes the m values @f$Q_{\vec{\ell}}@f$ of multi-index @p idx into @ref qOfIdx_.
  void computeQ(const DimAdaptRefContext& context, size_t idx,
                misc::dim_adapt_ref::QuadGainScratch& scratch);

  /// @brief Returns the scratch of a thread for the sets of @p context.
  misc::dim_adapt_ref::QuadGainScratch makeScratch(const DimAdaptRefContext& context) const;
  /// @brief Writes the m error contributions @f$|\Omega| |\Delta_{\vec{\ell}} Q_k|@f$ of
  /// multi-index @p idx to @p errors.
  void computeErrors(const DimAdaptRefContext& context, size_t idx,
                     misc::dim_adapt_ref::QuadGainScratch& scratch, std::span<double> errors) const;
  /// @brief Whether @ref qOfIdx_ has no value for multi-index @p idx yet.
  bool unknown(const size_t idx) const noexcept { return std::isnan(qOfIdx_[idx * nOutputs_]); }
  /// @brief Keeps the values of the multi-indices @p mis.
  void keepValues(const DimAdaptRefContext& context, std::span<const size_t> mis);
  /// @brief Extends the weights to the levels of the set and @ref qOfIdx_ to its size.
  void prepare(const DimAdaptRefContext& context);

  /// The scalar source function (exactly one of the two is set).
  const SourceFunc* scalarFunc_ = nullptr;
  /// The vector-valued source function.
  const VectorSourceFunc* vectorFunc_ = nullptr;
  /// Number of outputs m (1 for a scalar function).
  size_t nOutputs_;
  /// Norm of the error contributions = ranking value.
  VectorNorm rankingNorm_;

  /// Per multi-index (by content): the m values @f$Q_{\vec{\ell}}@f$ on the unit hypercube, across
  /// calls.
  misc::dim_adapt_ref::MIRecordMap<double> values_;
  /// 1D quadrature weights per (dimension, level) by the rules of the node families, across calls.
  misc::NodeWeightTable weights_;
  /// Per multi-index of the current call: its m values @f$Q_{\vec{\ell}}@f$, multi-index after
  /// multi-index (NaN in the first: not known yet).
  std::vector<double> qOfIdx_;
  /// Scratch: multi-indices of the current batch without a value.
  std::vector<size_t> fresh_;
  /// Domain volume of the current call.
  double volume_ = 1.0;
  /// See @ref getIntegral.
  base::DataVector integral_;
};

}  // namespace combigrid
}  // namespace sgpp
