// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <bit>
#include <cstdint>
#include <sgpp/combigrid/node_cache/node_line_key.hpp>
#include <stdexcept>

namespace sgpp {
namespace combigrid {

namespace {

bool bitwiseEqual(const double a, const double b) {
  return std::bit_cast<uint64_t>(a) == std::bit_cast<uint64_t>(b);
}

}  // namespace

bool NodeLineKey::isUnitLine() const noexcept {
  return bitwiseEqual(interval.first, 0.0) && bitwiseEqual(interval.second, 1.0);
}

bool NodeLineKey::isDeltaLine() const noexcept { return nInnerNodesOfCoarserSet > 0; }

NodeLineKey NodeLineKey::unitKey() const {
  return {nodeFamily, nInnerNodes, nInnerNodesOfCoarserSet, {0.0, 1.0}};
}

size_t NodeLineKey::nStoredNodes() const {
  if (nInnerNodesOfCoarserSet > nInnerNodes) {
    throw std::invalid_argument("The coarser node set has more nodes than the node set.");
  }
  return static_cast<size_t>(nInnerNodes) - nInnerNodesOfCoarserSet + 2;
}

// The families last: comparing them may take a virtual call.
bool NodeLineKey::operator==(const NodeLineKey& other) const {
  return nInnerNodes == other.nInnerNodes &&
         nInnerNodesOfCoarserSet == other.nInnerNodesOfCoarserSet &&
         bitwiseEqual(interval.first, other.interval.first) &&
         bitwiseEqual(interval.second, other.interval.second) && nodeFamily == other.nodeFamily;
}

}  // namespace combigrid
}  // namespace sgpp
