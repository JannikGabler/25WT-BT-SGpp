// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file dim_adapt_ref_composite_product_indicator.hpp
 * @brief Built-in composite indicator of the dimension-adaptive refinement: the product of the
 * ranking values of two indicators (e.g. gain per cost).
 */
#pragma once

#include <cstddef>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_batch.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_context.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_indicator.hpp>
#include <span>
#include <vector>

namespace sgpp {
namespace combigrid {

/**
 * @brief Ranks a multi-index by the product of the ranking values of two indicators and forwards
 * the error contributions of the first one: with a gain and a cost indicator (which ranks the
 * cheapest tensor grid first, 1 / cost) this is the profit gain / cost of Gerstner and Griebel.
 *
 * - The recommended indicator for quadrature: @c DimAdaptRefQuadGainIndicator times
 *   @c DimAdaptRefNewPointsIndicator / @c DimAdaptRefTGPointCountIndicator. The plain gain is a
 *   valid choice too: which one needs fewer evaluations for an error depends on the function.
 * - The tolerance criteria refer to the first indicator's error contributions (pass the gain
 *   first).
 * - Holds both indicators by reference (they must outlive the composite and be two different
 *   objects); they keep their own data, so a gain used before on the same grid continues with
 *   its values. All hooks are forwarded to both (the first one first), also the check of the core
 *   attributes (at the start of every call).
 *
 * Ranking value: the product of both ranking values; 0 if one of them is 0 (also times +infinity,
 * e.g. no gain at no cost), else possibly +infinity.
 *
 * @code
 * CachedSourceFunc f(myFunc);
 * DimAdaptRefQuadGainIndicator gain(f);
 * DimAdaptRefNewPointsIndicator newPoints;                   // 1 / (new points)
 * DimAdaptRefCompositeProductIndicator profit(gain, newPoints);  // |Delta Q| per new point
 * grid.refine(profit, criteria);
 * @endcode
 */
class DimAdaptRefCompositeProductIndicator : public DimAdaptRefIndicator {
 public:
  /**
   * @brief Creates the product of @p first and @p second.
   * @param first  First indicator (by reference; provides the error contributions, e.g. a gain).
   * @param second Second indicator (by reference; e.g. a cost indicator).
   */
  DimAdaptRefCompositeProductIndicator(DimAdaptRefIndicator& first, DimAdaptRefIndicator& second)
      : first_(first), second_(second) {}

  /// @brief Returns the first indicator's number of error contributions.
  size_t nErrorContributions() const override { return first_.nErrorContributions(); }

  /// @brief Lets both indicators check the core attributes, then starts both.
  void beginRefinement(const DimAdaptRefContext& context) override;

  /// @brief Computes both indicators for @p batch and multiplies the ranking values.
  void computeBatch(const DimAdaptRefContext& context, const DimAdaptRefBatch& batch) override;

  /// @brief Forwards to both indicators.
  void markedOld(const DimAdaptRefContext& context, std::span<const size_t> mis) override;

  /// @brief Forwards to both indicators.
  void endRefinement(const DimAdaptRefContext& context) override;

  /// @brief Returns the memory of both indicators and of the composite's buffers.
  size_t memoryBytes() const override;

  /// @brief Drops the data of both indicators.
  void clear() override;

 private:
  DimAdaptRefIndicator& first_;       ///< The first indicator (error contributions).
  DimAdaptRefIndicator& second_;      ///< The second indicator.
  std::vector<double> secondValues_;  ///< Buffer: the second indicator's ranking values.
  std::vector<double> secondErrors_;  ///< Buffer: its error contributions (unused).
};

}  // namespace combigrid
}  // namespace sgpp
