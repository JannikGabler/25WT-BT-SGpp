// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file dim_adapt_ref_new_points_indicator.hpp
 * @brief Built-in cost indicator of the dimension-adaptive refinement: the number of grid points
 * of a tensor grid that no coarser tensor grid has.
 */
#pragma once

#include <cstddef>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_batch.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_context.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_indicator.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/new_node_counts.hpp>

namespace sgpp {
namespace combigrid {

/**
 * @brief Ranks the cheapest multi-index @f$\vec{\ell}@f$ first: ranking value 1 / (grid points
 * of its tensor grid that no coarser tensor grid has), where these points are the evaluations a
 * gain indicator (e.g. @c DimAdaptRefQuadGainIndicator) spends on it with a @c CachedSourceFunc.
 * The cost part of a @c DimAdaptRefCompositeProductIndicator (gain times 1 / cost); the
 * recommended one with a cached source function.
 *
 * - Works for every node family, growth and boundary offset: it compares the nodes themselves
 *   (bitwise, as the cache compares points), so it needs no nestedness property. For nested
 *   families (equidistant and Clenshaw-Curtis nodes with doubling growth) it is
 *   @f$\prod_k (n(\ell_k) - n(\ell_k - 1))@f$ with the node counts n of the levels (boundary
 *   nodes included, @f$n(-1) = 0@f$); non-nested families share some nodes (e.g. Chebyshev nodes of
 *   the first kind with doubling growth: the middle node and every node of a level whose count
 *   divides the finer one).
 * - Alone it refines the tensor grids with the fewest new points first, independently of the
 *   function; it gives no error contributions (stop it with a budget).
 *
 * Ranking value: @f$1 / \prod_k m_k(\ell_k)@f$, where @f$m_k(l)@f$ is the number of domain nodes
 * of level l in dimension k that no lower level of dimension k has (a grid point of
 * @f$\vec{\ell}@f$ lies in a coarser tensor grid of the downwards-closed set iff one of its
 * coordinates is such an older node). +infinity if the product is 0 (a level that adds no node:
 * the tensor grid costs nothing). Keeps @f$m_k(l)@f$ across calls (O(levels) memory), recomputed
 * when the core attributes change.
 */
class DimAdaptRefNewPointsIndicator : public DimAdaptRefIndicator {
 public:
  /// @brief Computes the node counts of the levels of the set.
  void beginRefinement(const DimAdaptRefContext& context) override;

  /// @brief Sets the ranking value of every multi-index of @p batch to 1 / its new points.
  void computeBatch(const DimAdaptRefContext& context, const DimAdaptRefBatch& batch) override;

  /// @brief Returns the memory of the kept node counts.
  size_t memoryBytes() const override { return counts_.memoryBytes(); }

  /// @brief Drops the kept node counts.
  void clear() override { counts_.clear(); }

 private:
  misc::dim_adapt_ref::NewNodeCounts counts_;  ///< Per (dimension, level): new nodes.
};

}  // namespace combigrid
}  // namespace sgpp
