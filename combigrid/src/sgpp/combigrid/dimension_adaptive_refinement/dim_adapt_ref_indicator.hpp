// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file dim_adapt_ref_indicator.hpp
 * @brief Base class of the indicators of the dimension-adaptive refinement: they rank the
 * candidate multi-indices (and may estimate their error contributions).
 */
#pragma once

#include <cstddef>
#include <optional>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_batch.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_context.hpp>
#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <span>

namespace sgpp {
namespace combigrid {

/**
 * @brief Computes one ranking value per candidate multi-index (and optionally its error
 * contributions) for the dimension-adaptive refinement (@c SparseGridBase::refine).
 *
 * The refinement engine decides which multi-indices to add; the indicator decides how good a
 * candidate is (e.g. the size of its quadrature increment, divided by its cost), and thereby the
 * operator the grid is refined for. It owns the source function (if any) and the data it derives
 * per multi-index, and keeps that data across refinement calls (keyed by the content of the
 * multi-index, e.g. in a @c misc::dim_adapt_ref::MIRecordMap): the engine numbers the
 * multi-indices anew in every call.
 *
 * Built-in indicators: @c DimAdaptRefQuadGainIndicator (quadrature) and
 * @c DimAdaptRefInterpGainIndicator (global interpolation), the cost indicators
 * @c DimAdaptRefNewPointsIndicator and @c DimAdaptRefTGPointCountIndicator (cheapest first) and the
 * composite @c DimAdaptRefCompositeProductIndicator.
 *
 * <b>Lifecycle of a call</b> (every operation is called serially by the engine; @ref computeBatch
 * may work in parallel inside):
 * 1. The engine compares the grid's core attributes with those of the indicator's previous call;
 *    if they differ, it calls @ref clear (@ref adoptCoreAttributes).
 * 2. @ref beginRefinement.
 * 3. @ref computeBatch for the active multi-indices of the grid and the root multi-index (0, ...,
 *    0); then per round @ref markedOld for the refined multi-indices and @ref computeBatch for the
 *    new candidates.
 * 4. @ref endRefinement (not called if the call ends with an exception, as the operators skip
 *    @c finishOperatorCall then).
 *
 * <b>Contract of @ref computeBatch.</b> Values depend only on the multi-index and the data of its
 * backward box (all in the set), not on the batch, so the engine may ask for a multi-index again
 * (e.g. the root in every call). Ranking values are compared across rounds and calls: larger =
 * refine first. An exception leaves the grid unchanged; keeping the values computed so far is
 * allowed (they stay valid).
 *
 * <b>Vector-valued functions.</b> The ranking value is a scalar: a norm over the outputs chosen
 * by the indicator (@c setOutputNorm of the gain indicators). Error contributions are per
 * output (@ref nErrorContributions); the engine sums them per output and the tolerance compares
 * the @c DimAdaptRefCriteria::outputNorm of that estimate with the norm of the root's
 * contributions.
 *
 * <b>Implementing an indicator.</b> No virtual call per grid point: one call per batch / hook;
 * keep per-point loops templates inside the indicator. Composite indicators (e.g. gain / cost)
 * hold others and forward the operator calls; they forward @ref adoptCoreAttributes too.
 */
class DimAdaptRefIndicator {
 public:
  virtual ~DimAdaptRefIndicator() = default;

  /// @brief Returns the number of error contributions per multi-index (the number of outputs of
  /// the function), or 0 if the indicator provides none (then the call has no tolerance criterion,
  /// only its budgets).
  virtual size_t nErrorContributions() const { return 0; }

  /// @brief Called at the start of a refinement call, after the compatibility check.
  virtual void beginRefinement(const DimAdaptRefContext& context) {}

  /**
   * @brief Computes the ranking values (and error contributions) of @p batch.
   * @param context The set (the multi-indices of the batch and their backward boxes are in it).
   * @param batch   Multi-indices and output buffers.
   */
  virtual void computeBatch(const DimAdaptRefContext& context, const DimAdaptRefBatch& batch) = 0;

  /// @brief Called after the multi-indices @p mis were refined (moved from active to old) in a
  /// round, before their new forward neighbours are computed.
  virtual void markedOld(const DimAdaptRefContext& context, std::span<const size_t> mis) {}

  /// @brief Called at the end of a successful refinement call (e.g. to call
  /// @c finishOperatorCall of the source function once).
  virtual void endRefinement(const DimAdaptRefContext& context) {}

  /// @brief Returns the memory of the data the indicator keeps across calls, in bytes.
  virtual size_t memoryBytes() const { return 0; }

  /// @brief Drops the data the indicator keeps across calls.
  virtual void clear() {}

  /**
   * @brief Calls @ref clear if @p coreAttributes differ from those of the previous call (not on
   * the first call), then remembers them. Called by the engine at the start of every call.
   * @return Whether the data was dropped.
   */
  bool adoptCoreAttributes(const SGCoreAttributes& coreAttributes);

 private:
  /// Core attributes of the grid of the previous call (none before the first call).
  std::optional<SGCoreAttributes> coreAttributes_;
};

}  // namespace combigrid
}  // namespace sgpp
