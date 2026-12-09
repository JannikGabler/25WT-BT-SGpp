// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file state_reconstruction.hpp
 * @brief Rebuilds the multi-index set of a refinement call from a grid: its downwards closure
 * with the coefficients and which multi-indices are maximal.
 */
#pragma once

#include <cstdint>
#include <sgpp/combigrid/grids/sparse_grid_base.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/mi_set.hpp>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace tools {
namespace dim_adapt_ref {

/**
 * @brief Fills the empty @p set with the downwards closure of the tensor grids of @p grid (their
 * coefficients; 0 for multi-indices of the closure the grid does not store) and @p isMaximal with
 * whether each multi-index has no forward neighbour in the set.
 *
 * One pass over the set (which grows during the pass): every backward neighbour of every
 * multi-index is looked up (O(nnz) by its hash), inserted if missing and marked as not maximal.
 *
 * @param grid             The grid (at least one tensor grid).
 * @param storesZeroCoeffs Whether the grid stores its whole downwards-closed set (a
 *                         @c DeltasSparseGrid) or only the multi-indices with a non-zero
 *                         coefficient (a @c SparseGrid; their closure is the set).
 * @param set              Output (empty on entry).
 * @param isMaximal        Output: per multi-index of @p set, 1 if maximal.
 * @throws std::invalid_argument if a grid that stores its whole set is not downwards closed.
 */
void reconstructState(const SparseGridBase& grid, bool storesZeroCoeffs,
                      misc::dim_adapt_ref::MISet& set, std::vector<uint8_t>& isMaximal);

}  // namespace dim_adapt_ref
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
