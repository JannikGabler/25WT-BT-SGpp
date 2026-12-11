// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file sparse_grid_node_generation.hpp
 * @brief The node lines of the (dimension, level) pairs of a sparse grid: their keys and boundary
 * choices (used by @c misc::SGNodeHandler::update, the refinement and the DSG operator data).
 */
#pragma once

#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <sgpp/combigrid/node_storage/node_line_key.hpp>
#include <sgpp/combigrid/type_defs.hpp>

namespace sgpp {
namespace combigrid {

namespace tools {
namespace sparse_grid_node_generation {

/**
 * @brief Returns the key of the unit line of (dimension @p dim, level @p lvl): regular nodes
 * @f$(f, n(\ell), 0)@f$, delta nodes @f$(f, n(\ell), n(\ell - 1))@f$ (@f$n(-1) = 0@f$: the
 * regular nodes of level 0), with the node family @f$f@f$ and the level-to-grid-point-count
 * function @f$n@f$ of the dimension.
 */
NodeLineKey unitLineKey(const SGCoreAttributes& coreAttributes, size_t dim, LvlType lvl,
                        bool deltaNodes);

/**
 * @brief Returns whether the boundary nodes belong to level @p lvl: for regular nodes iff the
 * level is at least the boundary level offset, for delta nodes iff it is the offset.
 */
bool includesBoundary(const SGCoreAttributes& coreAttributes, LvlType lvl, bool deltaNodes);

}  // namespace sparse_grid_node_generation
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
