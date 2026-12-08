// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file tensor_grid_order.hpp
 * @brief Sorts the tensor grids of a sparse grid into its canonical storage order (largest first,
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
 * @brief Sorts the tensor grids given by @p levels and @p coeffs into the canonical order (see the
 * file documentation), in place.
 *
 * @param levels  Level multi-indices of the tensor grids (distinct; permuted in place).
 * @param coeffs  Their combination coefficients (permuted along).
 * @param nGP     Number of grid points of every tensor grid (scratch: permuted along, then
 *                undefined).
 * @param lvlSums @f$|\vec{\ell}|_1@f$ of every tensor grid (scratch: permuted along, then
 *                undefined).
 * @param totalGPCnt Sum of @p nGP.
 * @note Parallel (OpenMP) for many tensor grids; the result does not depend on the thread count.
 */
void sortTensorGrids(LvlMIVec& levels, std::vector<CTCoeffType>& coeffs, std::span<size_t> nGP,
                     std::span<size_t> lvlSums, size_t totalGPCnt);

}  // namespace sparse_grid
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
