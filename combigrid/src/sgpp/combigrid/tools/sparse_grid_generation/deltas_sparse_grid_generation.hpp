// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file deltas_sparse_grid_generation.hpp
 * @brief Check of the nestedness of the nodes of a @c DeltasSparseGrid.
 */
#pragma once

#include <cstddef>
#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <sgpp/combigrid/miscellaneous/sparse_grid_nodes/sparse_grid_node_handler.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>

namespace sgpp {
namespace combigrid {
namespace tools {

/// @brief Implementation details of the deltas sparse grid.
namespace deltas_sparse_grid_generation {

/**
 * @brief Checks that the nodes of every level 0, ..., @p maxLvls[k] - 1 of every dimension k are
 * nodes of the next level (@c NodeFamilyBase::positionsInFinerSet of the inner nodes; 0 and 1 stay
 * nodes once a level includes them). Consecutive levels suffice, as being a subset is transitive.
 *
 * The levels @p checkedNodes holds are taken as checked before: a refinement checks the new levels
 * only.
 *
 * @param coreAttributes Core attributes of the grid.
 * @param checkedNodes   Nodes of the grid before its update (without dimensions: nothing checked).
 * @param maxLvls        Per dimension the new maximum level.
 * @throws std::invalid_argument if two levels are not nested; names the dimension, the levels and
 *         their numbers of inner nodes.
 */
void checkNestedNodes(const SGCoreAttributes& coreAttributes,
                      const misc::SGNodeHandler& checkedNodes, std::span<const LvlType> maxLvls);

/// @brief Whether two dimensions have the same nodes on every level: equal node families and growth
/// functions.
bool haveSameNodes(const SGCoreAttributes& coreAttributes, size_t dim1, size_t dim2);

}  // namespace deltas_sparse_grid_generation

}  // namespace tools
}  // namespace combigrid
}  // namespace sgpp
