// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file tensor_grid_order.hpp
 * @brief The largest-first order of tensor grids (largest first, then sum-lex): the order of
 * each part of a sparse grid's storage (the order contract of @c SparseGridBase).
 *
 * The order: first the tensor grids with at least @f$N / 4096@f$ of all @f$N@f$ grid points
 * (@c constants::sparse_grid_storage::SMALL_TG_POINT_SHARE_DIVISOR), by decreasing number of grid
 * points; then the others in sum-lex order (@f$|\vec{\ell}|_1@f$ ascending, then lexicographic,
 * dimension 0 most significant); ties in sum-lex order. The operators hand out their tensor grids
 * to the threads in this order: the large ones first (load balance), then the many small ones with
 * neighbouring multi-indices together (they share node rows and coefficient paths).
 *
 * A sparse grid orders each of its two parts (the tensor grids with a non-zero coefficient, then
 * those with coefficient 0) this way (@c CTCoeffMIClosure::sortLargestFirst). Cost: O(nTG * d) for
 * a sum-lex input (a complete grid's generator output, or an already sorted grid): a check, then
 * the heads (fewer than 2 * 4096 tensor grids) moved to the front. Other inputs (multi-index-vector
 * closures, refinements) first get an LSD radix sort into sum-lex order (O(nTG * d / 3) counting
 * passes, several dimensions per pass).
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
 * @brief Returns the largest-first order of the tensor grids @p levels (one part of a sparse
 * grid's storage, see the file documentation; the floor is taken from their own total of grid
 * points).
 *
 * @param levels  Level multi-indices (distinct).
 * @param nGP     Number of grid points of every multi-index of @p levels.
 * @param lvlSums @f$|\vec{\ell}|_1@f$ of every multi-index of @p levels.
 * @return The indices of @p levels in that order (new position -> index), or an empty vector if
 *         @p levels are in that order already.
 * @note Parallel (OpenMP) for many tensor grids; the result does not depend on the thread count.
 */
std::vector<size_t> largestFirstOrder(LvlMIVecView levels, std::span<const size_t> nGP,
                                      std::span<const LvlType> lvlSums);

}  // namespace sparse_grid
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
