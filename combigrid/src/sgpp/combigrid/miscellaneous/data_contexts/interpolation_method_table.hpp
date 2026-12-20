// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file interpolation_method_table.hpp
 * @brief The 1D interpolation methods of the regular nodes of every (dimension, level) of a grid.
 */
#pragma once

#include <cstddef>
#include <memory>
#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <sgpp/combigrid/miscellaneous/sparse_grid_nodes/sparse_grid_node_handler.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/interpolation_method.hpp>
#include <sgpp/combigrid/tools/collections/vector_bytes.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace misc {

/**
 * @brief The interpolation methods (@c NodeFamily::getInterpolationMethod) of the regular nodes of
 * all (dimension, level) pairs of a grid, obtained once at construction.
 *
 * Obtaining a method may look up cached data under a lock or compute it, so the operators do it
 * here, before their parallel loops; @ref method is a plain table access.
 */
class InterpMethodTable {
 public:
  /**
   * @brief Obtains the methods of the levels of @p nodes.
   * @param coreAttributes Core attributes of the grid.
   * @param nodes          Nodes of the grid (regular or delta nodes; only the levels are used).
   *                       Must outlive the table and not change.
   * @throws whatever the node families throw.
   */
  InterpMethodTable(const SGCoreAttributes& coreAttributes, const SGNodeHandler& nodes);

  /// @brief Returns the method for the regular nodes of (dimension @p dim, level @p lvl).
  const InterpolationMethod& method(const size_t dim, const LvlType lvl) const noexcept {
    return *methodOfSlot_[firstSlotOfDim_[dim] + lvl];
  }

  /// @brief Returns the method of slot @p slot (@c SGNodeHandler::slotIdx).
  const InterpolationMethod& methodOfSlot(const size_t slot) const noexcept {
    return *methodOfSlot_[slot];
  }

  /// @brief Returns the heap memory of the table in bytes (without the methods, whose data is
  /// shared with a process-wide cache).
  size_t heapBytes() const noexcept { return tools::vectorBytes(methodOfSlot_); }

 private:
  /// Per dimension: the slot of level 0.
  std::span<const size_t> firstSlotOfDim_;
  /// Per slot: its method.
  std::vector<std::shared_ptr<const InterpolationMethod>> methodOfSlot_;
};

}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
