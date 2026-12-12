// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <sgpp/combigrid/miscellaneous/closure_trie/closure_trie.hpp>
#include <sgpp/combigrid/miscellaneous/tries/trie_depth_grouping.hpp>
#include <sgpp/combigrid/tools/collections/vector_bytes.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace sgpp {
namespace combigrid {
namespace misc {

/**
 * Inner nodes are numbered depth by depth in the order @c groupByDepth reports them (the root is
 * 0), so the children of a node are consecutive; a node's children must have the levels
 * 0, 1, ... (else the set is not downwards closed). The final order of the grouping is that of the
 * leaves.
 */
ClosureTrie::ClosureTrie(const LvlMIVecView mis) : nDim_(mis.nDim()) {
  if (nDim_ == 0) throw std::invalid_argument("The number of dimensions must be positive.");
  if (mis.size() > std::numeric_limits<uint32_t>::max())
    throw std::length_error("Too many multi-indices.");

  std::vector<size_t> dims(nDim_);  // dimension d - 1 first
  for (size_t depth = 0; depth < nDim_; depth++) {
    dims[depth] = nDim_ - 1 - depth;
  }

  firstChild_.push_back(0);  // the root
  nChildren_.push_back(0);
  // Id of the first parent of the current depth, and of the depth (node ids) after it
  size_t currentDepth = NOT_FOUND, depthBegin = ROOT, nextDepthBegin = ROOT, nLeaves = 0;

  leafItems = groupByDepth(
      mis, dims,
      [&](const size_t depth, const size_t parent, const LvlType lvl, const size_t size) {
        if (depth != currentDepth) {  // the parents of this depth are the nodes appended before
          currentDepth = depth;
          depthBegin = std::exchange(nextDepthBegin, firstChild_.size());
        }
        addChild(depthBegin + parent, depth + 1 == nDim_, lvl, size, nLeaves);
      });

  if (firstChild_.size() > std::numeric_limits<uint32_t>::max()) {
    throw std::length_error("Too many nodes.");
  }
}

void ClosureTrie::addChild(const size_t node, const bool leaf, const LvlType lvl, const size_t size,
                           size_t& nLeaves) {
  if (lvl != nChildren_[node])
    throw std::invalid_argument("The multi-indices are not downwards closed.");

  if (lvl == 0) {
    firstChild_[node] = static_cast<uint32_t>(leaf ? nLeaves : firstChild_.size());
  }
  nChildren_[node]++;

  if (!leaf) {
    firstChild_.push_back(0);
    nChildren_.push_back(0);
  } else if (size != 1) {
    throw std::invalid_argument("The multi-indices are not pairwise distinct.");
  } else {
    nLeaves++;
  }
}

size_t ClosureTrie::heapBytes() const noexcept {
  return tools::vectorBytes(firstChild_) + tools::vectorBytes(nChildren_) +
         tools::vectorBytes(leafItems);
}

size_t ClosureTrie::findLeaf(const LvlMIView mi) const {
  uint32_t node = ROOT;

  for (size_t dim = nDim_; dim-- > 0;) {
    if (mi[dim] >= nChildren_[node]) {
      return NOT_FOUND;
    }
    node = child(node, mi[dim]);
  }

  return node;
}

}  // namespace misc
}  // namespace combigrid
}  // namespace sgpp
