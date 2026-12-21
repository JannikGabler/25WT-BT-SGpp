// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <sgpp/combigrid/node_cache/node_cache.hpp>
#include <sgpp/combigrid/node_cache/node_cache_getter.hpp>
#include <sgpp/combigrid/node_families/node_set.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>

namespace sgpp {
namespace combigrid {

NodeSet::NodeSet(const NodeFamily& nodeFamily, const GPCntType nInnerNodes,
                 const bool includesBoundary, NodeCache& nodeCache) noexcept
    : nodeFamily_(&nodeFamily),
      nInnerNodes_(nInnerNodes),
      includesBoundary_(includesBoundary),
      nodeCache_(&nodeCache) {}

NodeSet::NodeSet(const NodeFamily& nodeFamily, const GPCntType nInnerNodes,
                 const bool includesBoundary)
    : NodeSet(nodeFamily, nInnerNodes, includesBoundary, getGlobalNodeCache()) {}

std::span<const double> NodeSet::nodes() const {
  if (!line_) {
    line_ = nodeCache_->getLine({.nodeFamily = nodeFamily_, .nInnerNodes = nInnerNodes_});
  }
  return line_.nodes(includesBoundary_);
}

bool NodeSet::operator==(const NodeSet& other) const noexcept {
  return nodeFamily_ == other.nodeFamily_ && nInnerNodes_ == other.nInnerNodes_ &&
         includesBoundary_ == other.includesBoundary_;
}

}  // namespace combigrid
}  // namespace sgpp
