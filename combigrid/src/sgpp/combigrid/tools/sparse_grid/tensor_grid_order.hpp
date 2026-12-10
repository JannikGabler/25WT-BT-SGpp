// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file tensor_grid_order.hpp
 * @brief The canonical storage order of the tensor grids of a sparse grid (largest first,
 * then sum-lex; the order contract of @c SparseGridBase).
 *
 * The order: first the tensor grids with at least @f$N / 4096@f$ of all @f$N@f$ grid points
 * (@c constants::sparse_grid_storage::SMALL_TG_POINT_SHARE_DIVISOR), by decreasing number of grid
 * points; then the others in sum-lex order (@f$|\vec{\ell}|_1@f$ ascending, then lexicographic,
 * dimension 0 most significant); ties in sum-lex order. The operators hand out their tensor grids
 * to the threads in this order: the large ones first (load balance), then the many small ones with
 * neighbouring multi-indices together (they share node rows and coefficient paths).
 *
 * Cost: O(nTG * d) for a sum-lex input (a complete grid's generator output, or an already sorted
 * grid): a check, then the head (fewer than 2 * 4096 tensor grids) moved to the front. Other inputs
 * (multi-index-vector closures in colex order, refinements) first get an LSD radix sort into
 * sum-lex order (O(nTG * d / 3) counting passes, several dimensions per pass).
 */
#pragma once

#include <cstddef>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace tools {
namespace sparse_grid {

/**
 * @brief Returns the tensor grids @p tensorGrids (indices of rows of @p levels) in the canonical
 * order (see the file documentation; the floor is taken from their own total of grid points).
 *
 * @param levels      Level multi-indices (distinct), of which @p tensorGrids are sorted.
 * @param nGP         Number of grid points of every row of @p levels.
 * @param lvlSums     @f$|\vec{\ell}|_1@f$ of every row of @p levels.
 * @param tensorGrids The rows to sort (any order; consumed).
 * @return The rows of @p tensorGrids in the canonical order.
 * @note Parallel (OpenMP) for many tensor grids; the result does not depend on the thread count.
 */
std::vector<size_t> canonicalOrder(LvlMIVecView levels, std::span<const size_t> nGP,
                                   std::span<const size_t> lvlSums,
                                   std::vector<size_t> tensorGridIndices);

}  // namespace sparse_grid
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
