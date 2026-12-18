// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file trie_depth_grouping.hpp
 * @brief The construction of a prefix trie over level multi-indices depth by depth (used by
 * @c ClosureTrie; @c CTCoeffTrie builds its nodes from the lexicographic order instead, which
 * avoids the per-parent passes on sparse sets in high dimensions).
 */
#pragma once

#include <algorithm>
#include <cstddef>
#include <numeric>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <utility>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace misc {

/**
 * @brief Copies the levels of the dimensions @p dims of @p levels column by column (@p columns:
 * entry <tt>k * n + i</tt> = level of multi-index @c i in dimension @p dims[k]; one pass over the
 * rows) and their maxima per column (@p maxLvls).
 */
void copyColumns(LvlMIVecView levels, std::span<const size_t> dims, std::vector<LvlType>& columns,
                 std::vector<LvlType>& maxLvls);

/**
 * @brief Groups the multi-indices @p levels depth by depth into the nodes of a prefix trie, like
 * an MSD radix sort: depth @c k fixes dimension @p dims[k].
 *
 * Every node of depth @c k - 1 (the root for @c k = 0) is a range of multi-indices with the same
 * prefix; a stable counting sort by the level of dimension @p dims[k] splits it into its children,
 * in ascending order of their levels. For every child, in the order of the parents and then of the
 * levels, @p onGroup(depth, parent, lvl, size) is called (@c parent: index among the nodes of
 * depth @c k - 1, 0 for the root; @c size: number of multi-indices below the child). O(n * depth),
 * no comparisons of multi-indices; the levels are copied column by column once (n * depth
 * entries).
 *
 * @param levels  The multi-indices.
 * @param dims    The dimension of every depth (e.g. 0, ..., d - 1).
 * @param onGroup Called for every node, see above.
 * @return The multi-indices (indices into @p levels) in lexicographic order of the dimensions
 *         @p dims, i.e. in the order of the nodes of the last depth if they are distinct.
 */
template <typename OnGroup>
std::vector<size_t> groupByDepth(const LvlMIVecView levels, const std::span<const size_t> dims,
                                 OnGroup&& onGroup) {
  const size_t n = levels.nMI();
  std::vector<LvlType> columns, maxLvls;
  copyColumns(levels, dims, columns, maxLvls);

  std::vector<size_t> order(n), nextOrder(n), counts;
  std::iota(order.begin(), order.end(), size_t{0});
  std::vector<size_t> rangeStarts{0}, nextRangeStarts;  // node j: [starts[j], starts[j + 1])
  if (n > 0) rangeStarts.push_back(n);

  for (size_t depth = 0; depth < dims.size(); depth++) {
    const LvlType* const column = columns.data() + depth * n;
    counts.assign(size_t{maxLvls[depth]} + 1, 0);
    nextRangeStarts.clear();

    for (size_t parent = 0; parent + 1 < rangeStarts.size(); parent++) {
      const size_t begin = rangeStarts[parent], end = rangeStarts[parent + 1];
      for (size_t i = begin; i < end; i++) counts[column[order[i]]]++;
      for (size_t lvl = 0, writeIdx = begin; lvl <= maxLvls[depth]; lvl++) {
        if (counts[lvl] == 0) continue;
        onGroup(depth, parent, static_cast<LvlType>(lvl), counts[lvl]);
        nextRangeStarts.push_back(writeIdx);
        writeIdx += std::exchange(counts[lvl], writeIdx);  // count -> write position
      }
      for (size_t i = begin; i < end; i++) nextOrder[counts[column[order[i]]]++] = order[i];
      std::ranges::fill(counts, size_t{0});
    }

    nextRangeStarts.push_back(n);
    order.swap(nextOrder);
    rangeStarts.swap(nextRangeStarts);
  }
  return order;
}

}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
