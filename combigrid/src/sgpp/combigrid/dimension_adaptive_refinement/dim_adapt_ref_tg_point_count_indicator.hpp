// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file dim_adapt_ref_tg_point_count_indicator.hpp
 * @brief Built-in cost indicator of the dimension-adaptive refinement: the number of grid points
 * of a tensor grid.
 */
#pragma once

#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_batch.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_context.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_indicator.hpp>

namespace sgpp {
namespace combigrid {

/**
 * @brief Ranks the cheapest multi-index first: ranking value 1 / (grid points of its tensor
 * grid), where the grid points are the evaluations a gain indicator (e.g.
 * @c DimAdaptRefQuadGainIndicator) spends on it without a cache. Can be used as the cost part of a
 * @c DimAdaptRefCompositeProductIndicator (gain times 1 / cost).
 *
 * - Good suited when processing unseen grid points and already processed ones take equally long to
 * process.
 * - Alone it refines the smallest tensor grids first, independently of the function (e.g. a
 *   baseline or a warm-up before a gain indicator); it gives no error contributions (stop it with
 *   a budget).
 *
 * Ranking value: 1 / n with the number n of grid points (a product that overflows @c size_t
 * counts as its largest value). Keeps no data.
 */
class DimAdaptRefTGPointCountIndicator : public DimAdaptRefIndicator {
 public:
  /// @brief Sets the ranking value of every multi-index of @p batch to 1 / its grid points.
  void computeBatch(const DimAdaptRefContext& context, const DimAdaptRefBatch& batch) override;
};

}  // namespace combigrid
}  // namespace sgpp
