// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file delta_node_orders.hpp
 * @brief Defines @c DeltaNodeOrders, the order of the nodes of a level by the level they are new
 * at.
 */
#pragma once

#include <cstddef>
#include <sgpp/combigrid/miscellaneous/flat_nested_vector/flat_nested_vector.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <vector>

namespace sgpp {
namespace combigrid {

// Forward declarations
class DeltasSparseGrid;
class SGCoreAttributes;

namespace misc {

/**
 * @brief The delta orders of all (dimension, level) pairs of a deltas sparse grid.
 *
 * The delta order of level l lists the regular nodes of the level (those of the tensor grids of a
 * @c SparseGrid) in the order in which the delta tensor grids provide them: the delta nodes of the
 * levels 0, 1, ..., l, one level after the other, each ascending (the boundary nodes included at
 * the first level that has them). It is given as indices into the ascending regular nodes.
 *
 * Follows from the positions of the nodes of each level in the next one
 * (@c NodeFamilyBase::positionsInFinerSet), for every family and growth with nested nodes.
 * Consecutive dimensions with the same nodes share their orders.
 */
class DeltaNodeOrders {
 public:
  /// @brief Computes the orders of the levels 0, ..., maxLvl(k) of every dimension k of the grid.
  explicit DeltaNodeOrders(const DeltasSparseGrid& deltasSparseGrid);

  /// @brief Returns the delta order of (dimension @p dim, level @p lvl): entry k is the index of
  /// the k-th node in delta order in the regular nodes of the level.
  std::span<const GPCntType> order(const size_t dim, const LvlType lvl) const noexcept {
    return orders_[firstOrderOfDim_[dim] + lvl];
  }

  /// @brief Returns the heap memory of the object in bytes.
  size_t heapBytes() const noexcept;

 private:
  /// @brief Appends the orders of the levels 0, ..., @p maxLvl of dimension @p dim.
  void addOrders(const SGCoreAttributes& coreAttributes, size_t dim, LvlType maxLvl);

  FlatNestedVec<GPCntType, 2> orders_;   ///< The distinct orders, back to back.
  std::vector<size_t> firstOrderOfDim_;  ///< Per dimension: index of the order of level 0.
};

}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
