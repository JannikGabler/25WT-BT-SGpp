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
#include <sgpp/combigrid/node_cache/node_cache.hpp>
#include <sgpp/combigrid/node_cache/node_line_key.hpp>
#include <sgpp/combigrid/node_families/node_set.hpp>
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

/// @brief Sets @p key to @ref unitLineKey; does not touch the family of the key if it is equal
/// already (no reference counting; for loops over many levels).
void setUnitLineKey(const SGCoreAttributes& coreAttributes, size_t dim, LvlType lvl,
                    bool deltaNodes, NodeLineKey& key);

/**
 * @brief Returns whether the boundary nodes belong to (dimension @p dim, level @p lvl): for regular
 * nodes as @c SGCoreAttributes::includesBoundary, for delta nodes iff the level is the first one
 * that includes them.
 */
bool includesBoundary(const SGCoreAttributes& coreAttributes, size_t dim, LvlType lvl,
                      bool deltaNodes);

/**
 * @brief Returns the regular nodes of (dimension @p dim, level @p lvl) as a node set: the inner
 * nodes of the level's count of the dimension's family, with the boundary nodes iff the level
 * includes them (@c SGCoreAttributes::includesBoundary; generates nothing).
 */
NodeSet regularNodeSet(const SGCoreAttributes& coreAttributes, NodeCache& nodeCache, size_t dim,
                       LvlType lvl);

}  // namespace sparse_grid_node_generation
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
