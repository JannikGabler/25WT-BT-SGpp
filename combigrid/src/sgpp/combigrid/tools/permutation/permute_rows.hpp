// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file permute_rows.hpp
 * @brief Applies a permutation to the rows of flat arrays in place (one cycle walk for all of
 * them), for the arrays of a multi-index container that are reordered together.
 */
#pragma once

#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <span>
#include <tuple>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace tools {

/**
 * @brief Reorders the rows of every array of @p arrays so that row @c i becomes the old row
 * @c order[i], in place and in one walk; the rows of an array are its @c order.size() equal parts
 * (one entry each for a flat per-element array, @f$d@f$ for the levels of @f$d@f$-dimensional
 * multi-indices).
 *
 * Walks the cycles of @p order once for all arrays (the arrays of one container that are
 * reordered together share the reads of @p order and @p visited): every row is moved once, with
 * one row per array of extra memory; fixed points cost one comparison. Inline (template): used
 * for levels, level sums, hashes, flags and coefficients.
 *
 * @param order   A permutation of @c 0 ... @c order.size() - 1 (new position -> old position).
 * @param visited Scratch (resized to @c order.size()).
 * @param arrays  The arrays, each a multiple of @c order.size() entries.
 */
template <typename... T>
void permuteRows(const std::span<const size_t> order, std::vector<uint8_t>& visited,
                 const std::span<T>... arrays) {
  const size_t n = order.size();
  if (n == 0) return;
  assert(((arrays.size() % n == 0) && ...));

  const std::array<size_t, sizeof...(T)> widths{(arrays.size() / n)...};
  std::tuple<std::vector<T>...> saved{std::vector<T>(arrays.size() / n)...};
  visited.assign(n, 0);

  // Row `from` of every array to row `to` (k: the array's position in the pack, left to right).
  const auto moveRows = [&](const size_t from, const size_t to) {
    size_t k = 0;
    ((std::copy_n(arrays.data() + from * widths[k], widths[k], arrays.data() + to * widths[k]),
      k++),
     ...);
  };

  for (size_t start = 0; start < n; start++) {
    if (visited[start] != 0 || order[start] == start) continue;

    std::apply(
        [&](auto&... rows) {
          size_t k = 0;
          ((std::copy_n(arrays.data() + start * widths[k], widths[k], rows.begin()), k++), ...);
        },
        saved);
    size_t pos = start;

    for (size_t from = order[pos]; from != start; pos = from, from = order[pos]) {
      assert(visited[pos] == 0);
      moveRows(from, pos);
      visited[pos] = 1;
    }

    std::apply(
        [&](auto&... rows) {
          size_t k = 0;
          ((std::copy_n(rows.begin(), widths[k], arrays.data() + pos * widths[k]), k++), ...);
        },
        saved);
    visited[pos] = 1;
  }
}

}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
