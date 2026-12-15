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
 * those with coefficient 0) this way (@c CTCoeffMIClosure::sortLargestFirst). Cost:
 * - O(nTG * d) to check a part that is in order already (a complete grid's generator output, an
 *   unchanged grid): @ref headCountIfLargestFirst;
 * - otherwise @ref largestFirstOrder: the members of known sum-lex index ranges of the storage
 * (e.g. the tails of the previous order, after a refinement step appended multi-indices) keep their
 *   relative order; only the others are sorted (an LSD radix sort, O(k * d / 3) counting passes
 *   for k of them, several dimensions per pass) and merged in (O(nTG) comparisons); then the
 *   heads (fewer than 2 * 4096 tensor grids) are moved to the front and sorted by size.
 */
#pragma once

#include <cstddef>
#include <optional>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <utility>

namespace sgpp {
namespace combigrid {

namespace tools {
namespace sparse_grid {

/**
 * @brief Returns the number of heads (tensor grids at or above the floor) of the tensor grids
 * @p mis if they are in largest-first order (see the file documentation; the floor is taken
 * from their own total of grid points), else @c std::nullopt.
 *
 * @param mis     Level multi-indices (distinct): one part, stored contiguously.
 * @param nGP     Number of grid points of every multi-index of @p mis.
 * @param lvlSums @f$|\vec{\ell}|_1@f$ of every multi-index of @p mis.
 * @note Parallel (OpenMP) for many tensor grids; the result does not depend on the thread count.
 */
std::optional<size_t> headCountIfLargestFirst(LvlMIVecView mis, std::span<const size_t> nGP,
                                              std::span<const LvlType> lvlSums);

/**
 * @brief Puts the tensor grids @p part (one part, given by their indices) into largest-first
 * order (see the file documentation; the floor is taken from their own total of grid points) and
 * returns the number of heads.
 *
 * The tensor grids of each range of @p sumLexRanges are known to be in sum-lex order already (e.g.
 * the tails of a previous order, see the file documentation): they keep their relative order,
 * only the others are sorted, then all are merged.
 *
 * @param mis        Level multi-indices (distinct) of the whole storage.
 * @param nGP        Number of grid points of every multi-index of @p mis.
 * @param lvlSums    @f$|\vec{\ell}|_1@f$ of every multi-index of @p mis.
 * @param sumLexRanges Ranges [begin, end) of indices whose multi-indices are in sum-lex order
 *                   (ascending and disjoint; may be empty).
 * @param part       In: the indices of the part, ascending. Out: the same indices in largest-first
 *                   order.
 * @return The number of heads (the first entries of @p part).
 * @note The radix keys of many tensor grids are computed in parallel; the result does not depend on
 *       the thread count.
 */
size_t largestFirstOrder(LvlMIVecView mis, std::span<const size_t> nGP,
                         std::span<const LvlType> lvlSums,
                         std::span<const std::pair<size_t, size_t>> sumLexRanges,
                         std::span<size_t> part);

}  // namespace sparse_grid
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
