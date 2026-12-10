// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file permute_rows.hpp
 * @brief Applies a permutation to the rows of a flat array in place (cycle walk), for the arrays
 * of a multi-index container that are reordered together.
 */
#pragma once

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace tools {

/**
 * @brief Reorders the rows of @p data (@p width entries each) so that row @c i becomes the old
 * row @c order[i], in place.
 *
 * Walks the cycles of @p order: every row is moved once, with one row of extra memory; fixed
 * points cost one comparison. Inline (template): used for levels, hashes, flags and coefficients.
 *
 * @param data    Rows, @c order.size() * width entries.
 * @param width   Entries per row.
 * @param order   A permutation of @c 0 ... @c order.size() - 1 (new position -> old position).
 * @param visited Scratch (resized to @c order.size()).
 */
template <typename T>
void permuteRows(T* const data, const size_t width, const std::span<const size_t> order,
                 std::vector<uint8_t>& visited) {
  const size_t n = order.size();
  visited.assign(n, 0);
  std::vector<T> row(width);

  for (size_t start = 0; start < n; start++) {
    if (visited[start] != 0 || order[start] == start) continue;
    std::copy_n(data + start * width, width, row.begin());
    size_t pos = start;
    for (size_t from = order[pos]; from != start; pos = from, from = order[pos]) {
      assert(visited[pos] == 0);
      std::copy_n(data + from * width, width, data + pos * width);
      visited[pos] = 1;
    }
    std::copy_n(row.begin(), width, data + pos * width);
    visited[pos] = 1;
  }
}

/// @brief As @ref permuteRows for rows of one entry, with its own scratch.
template <typename T>
void permuteEntries(std::vector<T>& data, const std::span<const size_t> order) {
  assert(data.size() == order.size());

  std::vector<uint8_t> visited;
  permuteRows(data.data(), 1, order, visited);
}

}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
