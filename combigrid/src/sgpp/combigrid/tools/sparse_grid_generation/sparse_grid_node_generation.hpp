// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file sparse_grid_node_generation.hpp
 * @brief Generation of the nodes (@c misc::SGNodesHandler) of a @c SparseGrid or
 * @c DeltasSparseGrid from a @c NodeStorage.
 */
#pragma once

#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <sgpp/combigrid/miscellaneous/sparse_grid_nodes/sparse_grid_nodes_handler.hpp>
#include <sgpp/combigrid/node_storage/node_line_key.hpp>
#include <sgpp/combigrid/node_storage/node_storage.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>

namespace sgpp {
namespace combigrid {

namespace tools {
namespace sparse_grid_node_generation {

/**
 * @brief Obtains the nodes of the levels 0, ..., @p maxLvls[k] of every dimension @c k from
 * @p storage (e.g. the maxima of a downwards closure, @c MIDownwardsClosure::maxLvls), on the unit
 * interval and on the domain of @p coreAttributes.
 *
 * Per (dimension, level) the unit line is @ref unitLineKey; its boundary nodes belong to the level
 * iff @ref includesBoundary. The domain line is the same key on the domain interval of the
 * dimension (on [0, 1]: the unit line itself). All distinct keys are queried in one batch.
 *
 * @param coreAttributes Core attributes of the sparse grid (nodes, counts, domain, boundary level
 *                       offset).
 * @param maxLvls        Per dimension the maximum level.
 * @param deltaNodes     Whether the lists are the delta nodes of the levels (@c DeltasSparseGrid)
 *                       or the regular nodes (@c SparseGrid).
 * @param storage        Storage of the lines.
 */
misc::SGNodesHandler genSGNodesHandler(const SGCoreAttributes& coreAttributes,
                                       std::span<const LvlType> maxLvls, bool deltaNodes,
                                       NodeStorage& storage);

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
