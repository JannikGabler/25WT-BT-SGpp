// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <cassert>
#include <numeric>
#include <sgpp/combigrid/miscellaneous/ct_coefficient_trie/ct_coefficient_trie.hpp>
#include <sgpp/combigrid/miscellaneous/flat_nested_vector/flat_nested_vector.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace misc {

namespace {

/// Most buckets of a digit of the radix sort (its counts stay in the L1 cache).
constexpr size_t MAX_BUCKETS = 4096;

/// Per dimension: the number of its levels in @p levels (maximum + 1).
std::vector<size_t> levelRanges(const LvlMIVecView levels) {
  const size_t n = levels.nMI(), nDim = levels.nDim();
  const LvlType* const rows = levels.data();
  std::vector<size_t> ranges(nDim, 1);
  for (size_t i = 0; i < n; i++) {
    for (size_t k = 0; k < nDim; k++) {
      ranges[k] = std::max(ranges[k], size_t{rows[i * nDim + k]} + 1);
    }
  }
  return ranges;
}

/**
 * Returns the indices of @p levels in lexicographic order (dimension 0 most significant): an LSD
 * radix sort whose digits are mixed-radix numbers of consecutive dimensions (as many as fit into
 * @ref MAX_BUCKETS buckets, from the last dimension forwards), one stable counting sort per digit.
 * Sparse sets in high dimensions have few levels per dimension, so a digit spans several
 * dimensions (d = 100 refined sets: about 6 per digit); the digits are computed from the rows in
 * one sequential sweep per digit.
 */
std::vector<size_t> lexicographicOrder(const LvlMIVecView levels) {
  const size_t n = levels.nMI(), nDim = levels.nDim();
  const LvlType* const rows = levels.data();
  const std::vector<size_t> ranges = levelRanges(levels);

  std::vector<size_t> order(n), next(n), counts;
  std::vector<size_t> keys(n);
  std::iota(order.begin(), order.end(), size_t{0});

  for (size_t hi = nDim; hi > 0;) {  // the digit of the dimensions [lo, hi)
    size_t lo = hi - 1, buckets = ranges[lo];
    while (lo > 0 && buckets * ranges[lo - 1] <= MAX_BUCKETS) buckets *= ranges[--lo];

    if (buckets > 1) {  // one level in all dimensions of the digit: the order stays
      for (size_t i = 0; i < n; i++) {
        size_t key = 0;
        for (size_t k = lo; k < hi; k++) key = key * ranges[k] + rows[i * nDim + k];
        keys[i] = key;
      }
      counts.assign(buckets, 0);
      for (size_t i = 0; i < n; i++) counts[keys[i]]++;
      std::exclusive_scan(counts.begin(), counts.end(), counts.begin(), size_t{0});
      for (const size_t idx : order) next[counts[keys[idx]]++] = idx;
      order.swap(next);
    }
    hi = lo;
  }
  return order;
}

/// Returns the first dimension in which the rows @p a and @p b differ (@p nDim if equal).
size_t firstDifference(const LvlType* const a, const LvlType* const b, const size_t nDim) {
  return static_cast<size_t>(std::mismatch(a, a + nDim, b).first - a);
}

/**
 * Pass 1: per position of @p order the first depth whose node is new (its first difference from
 * the predecessor; 0 for the first); @p nodeCounts[k] = the number of nodes of depth k (the
 * positions whose first new depth is at most k).
 */
std::vector<size_t> firstNewDepths(const LvlMIVecView levels, const std::span<const size_t> order,
                                   std::vector<size_t>& nodeCounts) {
  const size_t n = levels.nMI(), nDim = levels.nDim();
  const LvlType* const rows = levels.data();
  std::vector<size_t> firstNew(n);
  nodeCounts.assign(nDim, 0);

  for (size_t pos = 0; pos < n; pos++) {
    const size_t p =
        pos == 0 ? 0
                 : firstDifference(rows + order[pos - 1] * nDim, rows + order[pos] * nDim, nDim);
    assert((pos == 0 || p < nDim) && "The level multi-indices have to be pairwise distinct");
    firstNew[pos] = p;
    if (p < nDim) nodeCounts[p]++;
  }
  std::inclusive_scan(nodeCounts.begin(), nodeCounts.end(), nodeCounts.begin());
  return firstNew;
}

/**
 * Pass 2: writes the nodes into @p nodes (one allocation). The new node of depth k of a
 * multi-index has the last node of depth k - 1 as its parent (just written, or for the first new
 * depth the predecessor's), whose childEnd becomes the new count of depth k; the shared nodes
 * (depths below the first new one) take the maximum with the multi-index's suffix sums.
 */
void writeNodes(const LvlMIVecView levels, const std::span<const size_t> order,
                const std::span<const size_t> firstNew, const std::span<const size_t> nodeCounts,
                FlatNestedVec<CTCoeffTrie::Node, 2>& nodes) {
  const size_t nDim = levels.nDim();
  const LvlType* const rows = levels.data();
  nodes.reserveSubVecs(1, nDim);
  nodes.reserve(std::reduce(nodeCounts.begin(), nodeCounts.end(), size_t{0}));
  std::vector<CTCoeffTrie::Node*> depthNodes(nDim);
  for (size_t k = 0; k < nDim; k++) nodes.appendSubVec(1, nodeCounts[k]);  // value-initialized
  for (size_t k = 0; k < nDim; k++) depthNodes[k] = nodes[k].data();

  std::vector<size_t> written(nDim, 0);  // nodes of depth k written so far
  std::vector<LvlType> suffixSums(nDim);
  for (size_t pos = 0; pos < order.size(); pos++) {
    const LvlType* const mi = rows + order[pos] * nDim;
    LvlType sum = 0;
    for (size_t k = nDim; k-- > 0;) {
      suffixSums[k] = sum;
      sum = static_cast<LvlType>(sum + mi[k]);
    }

    for (size_t k = 0; k < firstNew[pos]; k++) {  // shared nodes: the last ones of their depths
      CTCoeffTrie::Node& node = depthNodes[k][written[k] - 1];
      node.maxSuffixLvlSum = std::max(node.maxSuffixLvlSum, suffixSums[k]);
    }
    for (size_t k = firstNew[pos]; k < nDim; k++) {
      depthNodes[k][written[k]++] = CTCoeffTrie::Node{mi[k], suffixSums[k], 0};
      if (k > 0) depthNodes[k - 1][written[k - 1] - 1].childEnd = written[k];
    }
  }
}

}  // namespace

/**
 * From the multi-indices in lexicographic order: each shares the nodes of the depths before its
 * first difference from its predecessor and adds one node per remaining depth (two passes: counts
 * per depth, then the nodes). O(n * d) besides the sort; replaces the per-parent counting sorts
 * of the depth-wise grouping (@c groupByDepth): refined sets in high dimensions have up to n * d
 * nodes, mostly chains below a single leaf (d = 100: 15-22 thousand leaves, 0.8-1.2 million
 * nodes), for which those passes cost 40-70 ns per node.
 */
CTCoeffTrie::CTCoeffTrie(const LvlMIVecView levels, const std::span<const CTCoeffType> coefficients)
    : nDim_(levels.nDim()) {
  assert(levels.size() == coefficients.size());
  assert(std::ranges::none_of(coefficients, [](const CTCoeffType c) { return c == 0; }));

  const std::vector<size_t> order = lexicographicOrder(levels);
  std::vector<size_t> nodeCounts;
  const std::vector<size_t> firstNew = firstNewDepths(levels, order, nodeCounts);
  writeNodes(levels, order, firstNew, nodeCounts, nodes);

  leafCoeffs_.resize(order.size());
  for (size_t leaf = 0; leaf < order.size(); leaf++) {
    leafCoeffs_[leaf] = static_cast<double>(coefficients[order[leaf]]);
  }
}

}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
