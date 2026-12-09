// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file tensor_grid_point_counter.hpp
 * @brief Number of grid points of a tensor grid from its sparse level multi-index.
 */
#pragma once

#include <cstddef>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/sparse_mi_entry.hpp>
#include <sgpp/combigrid/miscellaneous/sparse_grid_nodes/sparse_grid_nodes_handler.hpp>
#include <span>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace tools {
namespace dim_adapt_ref {

/**
 * @brief Counts the grid points @f$\prod_k n_k(\ell_k)@f$ of tensor grids from the node counts
 * of a @c misc::SGNodesHandler, in O(nnz) per sparse multi-index (the product of the level-0
 * counts is precomputed; O(d) only if that product overflows). Saturates at the largest
 * @c size_t.
 */
class TensorGridPointCounter {
 public:
  /// @brief Constructs an empty counter (no dimensions).
  TensorGridPointCounter() = default;

  /// @brief Constructs the counter for the node counts of @p nodes (only used here).
  explicit TensorGridPointCounter(const misc::SGNodesHandler& nodes);

  /// @brief Returns the number of grid points of the tensor grid with the non-zero components
  /// @p key (levels within the handler's levels).
  size_t count(std::span<const misc::dim_adapt_ref::SparseMIEntry> key) const noexcept;

 private:
  std::vector<std::vector<size_t>> counts_;  ///< Per dimension and level: the node count.
  size_t lvl0Product_ = 1;                   ///< Product of the level-0 counts.
  bool lvl0ProductExact_ = true;             ///< Whether it neither overflowed nor contains a 0.
};

/// @brief Returns @p a times @p b, or the largest @c size_t on overflow.
size_t saturatingMultiply(size_t a, size_t b) noexcept;

/// @brief Returns @p a plus @p b, or the largest @c size_t on overflow.
size_t saturatingAdd(size_t a, size_t b) noexcept;

}  // namespace dim_adapt_ref
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
