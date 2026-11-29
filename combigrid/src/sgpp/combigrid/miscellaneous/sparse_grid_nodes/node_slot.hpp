// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file node_slot.hpp
 * @brief The 1D nodes of one (dimension, level) of a sparse grid: a view into one of its node
 * lines.
 */
#pragma once

#include <cstdint>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>

namespace sgpp {
namespace combigrid {

namespace misc {

/**
 * @brief The nodes of one (dimension, level) of a sparse grid (see @c misc::SGNodes): a view
 * into one of the node lines the grid holds, with the boundary choice of the level already
 * applied (the whole line or its inner nodes).
 *
 * 16 bytes, read by the tensor-grid views on the hot paths of the operators: a node list is the
 * slot @c firstSlotOfDim[dim] + lvl (the same number of dependent loads as an indexed table row).
 */
struct NodeSlot {
  /// First node (ascending order); valid while the grid holding the line exists.
  const double* nodes = nullptr;
  /// Number of nodes.
  GPCntType nNodes = 0;
  /// Index of the line in the lines of the grid (@c misc::SGNodes::lines).
  uint32_t line = 0;

  /// @brief Returns the nodes as a span.
  std::span<const double> span() const noexcept { return {nodes, nNodes}; }
};

static_assert(sizeof(NodeSlot) == sizeof(const double*) + sizeof(GPCntType) + sizeof(uint32_t));

}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
