// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <cassert>
#include <numeric>
#include <sgpp/combigrid/miscellaneous/ct_coefficient_trie/ct_coefficient_trie.hpp>
#include <sgpp/combigrid/miscellaneous/flat_nested_vector/flat_nested_vector.hpp>
#include <sgpp/combigrid/miscellaneous/tries/trie_depth_grouping.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace misc {

namespace {

/// Sets the @c maxSuffixLvlSum of all nodes, from the leaves (0) upwards.
void compMaxSuffixLvlSums(FlatNestedVec<CTCoeffTrie::Node, 2>& nodes, const size_t nDim) {
  for (size_t depth = nDim - 1; depth-- > 0;) {
    const std::span<const CTCoeffTrie::Node> children = nodes[depth + 1];
    size_t childIdx = 0;

    for (CTCoeffTrie::Node& parent : nodes[depth]) {
      for (; childIdx < parent.childEnd; childIdx++) {
        parent.maxSuffixLvlSum = std::max(
            parent.maxSuffixLvlSum,
            static_cast<LvlType>(children[childIdx].lvl + children[childIdx].maxSuffixLvlSum));
      }
    }
  }
}

}  // namespace

/**
 * The nodes of each depth are appended in the order @c groupByDepth reports them (lexicographic,
 * dimension 0 most significant); every new child moves its parent's @c childEnd. The final order
 * of the grouping is that of the leaves.
 */
CTCoeffTrie::CTCoeffTrie(const LvlMIVecView levels, const std::span<const CTCoeffType> coefficients)
    : nDim_(levels.nDim()) {
  assert(levels.size() == coefficients.size());
  assert(std::ranges::none_of(coefficients, [](const CTCoeffType c) { return c == 0; }));

  std::vector<size_t> dims(nDim_);
  std::iota(dims.begin(), dims.end(), size_t{0});
  nodes.reserveSubVecs(1, nDim_);
  size_t nDepths = 0, nNodesOfDepth = 0;  // sub-vectors appended so far, nodes of the last

  const std::vector<size_t> order = groupByDepth(
      levels, dims, [&](const size_t depth, const size_t parent, const LvlType lvl, size_t) {
        if (depth == nDepths) {
          nodes.appendSubVec(1);
          nDepths++;
          nNodesOfDepth = 0;
        }
        nodes.push_back(Node{lvl, 0, 0});
        if (depth > 0) {
          nodes[depth - 1][parent].childEnd = ++nNodesOfDepth;
        }
      });

  for (; nDepths < nDim_; nDepths++) {
    nodes.appendSubVec(1);  // no multi-indices: empty depths
  }

  assert((nDim_ == 0 || nodes[nDim_ - 1].size() == levels.size()) &&
         "The level multi-indices have to be pairwise distinct");

  if (nDim_ > 0) {
    compMaxSuffixLvlSums(nodes, nDim_);
  }

  leafCoeffs_.resize(order.size());
  for (size_t leaf = 0; leaf < order.size(); leaf++) {
    leafCoeffs_[leaf] = static_cast<double>(coefficients[order[leaf]]);
  }
}

}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
