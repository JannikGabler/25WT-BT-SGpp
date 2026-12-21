// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file quad_weights_per_level.hpp
 * @brief The 1D quadrature weights of every (dimension, level) a refinement indicator has seen,
 * kept across refinement calls.
 */
#pragma once

#include <cstddef>
#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <sgpp/combigrid/miscellaneous/sparse_grid_nodes/sparse_grid_node_handler.hpp>
#include <sgpp/combigrid/node_cache/node_cache.hpp>
#include <sgpp/combigrid/node_families/node_set.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace misc {
namespace dim_adapt_ref {

/**
 * @brief The 1D quadrature weights of the (dimension, level) pairs of the grids a quadrature
 * indicator of the dimension-adaptive refinement works on (@c DimAdaptRefQuadGainIndicator), grown
 * with the levels of the set and kept across calls (the indicator drops it with its other data when
 * the core attributes change).
 *
 * The weights of (k, l) are those of the quadrature operator on a @c SparseGrid
 * (@c tools::quadrature::genWeightsOfFamily for the regular node set of the level, on the unit
 * interval). Pairs with the same node set share one list (e.g. every dimension of a grid with one
 * node family).
 *
 * @ref extend obtains rules and weights and may throw: call it serially, before a parallel region
 * that reads the weights (@ref weights may be called concurrently).
 */
class QuadWeightsPerLevel {
 public:
  /**
   * @brief Adds the weights of the levels up to @p maxLvls[k] that are missing (no-op if all are
   * there).
   * @param coreAttributes Core attributes of the grid (node families, boundary level offset).
   * @param nodeHandler    Handler for managing the grid nodes; covers the levels up to @p maxLvls
   *                       (and provides the node cache).
   * @param maxLvls        Per dimension: the largest level needed.
   */
  void extend(const SGCoreAttributes& coreAttributes, const SGNodeHandler& nodeHandler,
              std::span<const LvlType> maxLvls);

  /// @brief Returns the first of the weights of (dimension @p dim, level @p lvl) (one per node).
  const double* weights(const size_t dim, const LvlType lvl) const noexcept {
    return weightsOfDim_[dim][lvl];
  }

  /// @brief Drops all weights.
  void clear() noexcept;

  /// @brief Returns the memory held in bytes (weights and bookkeeping).
  size_t memoryBytes() const noexcept;

 private:
  /// @brief Returns the weight list of @p set (computes it on first use).
  const double* listOf(const NodeSet& set);

  /// Per dimension, per level: the start of its weights (in @ref lists_).
  std::vector<std::vector<const double*>> weightsOfDim_;
  /// The distinct weight lists (their buffers do not move when the outer vector grows).
  std::vector<std::vector<double>> lists_;
  /// Per list in @ref lists_: its node set (few: searched linearly).
  std::vector<NodeSet> setOfList_;
};

}  // namespace dim_adapt_ref
}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
