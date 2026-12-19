// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <cstddef>
#include <sgpp/combigrid/miscellaneous/node_cache/node_line_cache_policy.hpp>
#include <sgpp/combigrid/node_cache/node_line_key.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>

namespace sgpp {
namespace combigrid {

namespace misc {

size_t NodeLineCachePolicy::cost(const NodeLineKey& key) noexcept {
  return key.nInnerNodesOfCoarserSet <= key.nInnerNodes
             ? static_cast<size_t>(key.nInnerNodes) - key.nInnerNodesOfCoarserSet + 2
             : 0;
}

bool NodeLineCachePolicy::isRetained(const NodeLineKey& key) const {
  if (!key.isUnitLine() || key.nodeFamily == nullptr) return false;

  const size_t nNodes = cost(key);
  const size_t threshold =
      std::min(std::max(keepThreshold, key.nodeFamily->getSuggestedNodeCacheKeepThreshold()),
               releaseThreshold);

  return nNodes > 0 && nNodes <= threshold;
}

size_t NodeLineCachePolicy::valueBytes(const NodeLineKey& key) noexcept {
  return cost(key) * sizeof(double);
}

}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
