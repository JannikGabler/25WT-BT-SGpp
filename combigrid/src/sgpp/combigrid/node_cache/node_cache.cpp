// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <cstddef>
#include <iterator>
#include <memory>
#include <sgpp/combigrid/miscellaneous/node_cache/node_line_cache_policy.hpp>
#include <sgpp/combigrid/miscellaneous/node_cache/node_line_data.hpp>
#include <sgpp/combigrid/node_cache/node_cache.hpp>
#include <sgpp/combigrid/node_cache/node_line.hpp>
#include <sgpp/combigrid/node_cache/node_line_key.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/tools/data_vector/normalization.hpp>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace {

/// Generates the nodes of the unit line of @p key with the generators of its family, directly into
/// a buffer of its final size (no zero fill, no copy).
misc::NodeLineData generateUnitLine(const NodeLineKey& key) {
  if (key.nodeFamily == nullptr) {
    throw std::invalid_argument("The node family of a key must not be null.");
  }

  const size_t nNodes = key.nStoredNodes();
  auto nodes = std::make_unique_for_overwrite<double[]>(nNodes);
  const std::span<double> out(nodes.get(), nNodes);

  if (key.isDeltaLine()) {
    key.nodeFamily->genDeltaNodesWithBoundary(key.nInnerNodes, key.nInnerNodesOfCoarserSet, out);
  } else {
    key.nodeFamily->genNodesWithBoundary(key.nInnerNodes + 2, out);
  }

  return {std::move(nodes), nNodes};
}

/// Maps the unit line @p unitLine onto the interval of the domain line of @p key.
misc::NodeLineData generateDomainLine(const misc::NodeLineData& unitLine, const NodeLineKey& key) {
  const size_t nNodes = unitLine.nNodes;
  const double lower = key.interval.first;
  const double width = key.interval.second - lower;

  auto nodes = std::make_unique_for_overwrite<double[]>(nNodes);
  for (size_t i = 0; i < nNodes; i++) {
    nodes[i] = tools::mapToDomain(unitLine.nodes[i], lower, width);
  }

  return {std::move(nodes), nNodes};
}

}  // namespace

NodeCache::NodeCache(const size_t keepThreshold, const size_t releaseThreshold)
    : cache_({keepThreshold, releaseThreshold}) {}

NodeLine NodeCache::getLine(const NodeLineKey& key) {
  return std::move(getLines(std::span<const NodeLineKey>(&key, 1))[0]);
}

/**
 * If there are domain keys, a first query obtains the unit lines of all keys: the domain lines are
 * mapped from its handles, so that no generation needs to query the cache.
 */
std::vector<NodeLine> NodeCache::getLines(const std::span<const NodeLineKey> keys) {
  std::vector<Cache::Handle> unitLines;
  if (!std::ranges::all_of(keys, &NodeLineKey::isUnitLine)) {
    std::vector<NodeLineKey> unitKeys;
    unitKeys.reserve(keys.size());
    std::ranges::transform(keys, std::back_inserter(unitKeys), &NodeLineKey::unitKey);
    unitLines = cache_.getOrGenerate(
        unitKeys, [](const NodeLineKey& key, size_t) { return generateUnitLine(key); });
  }

  std::vector<Cache::Handle> lines =
      cache_.getOrGenerate(keys, [&](const NodeLineKey& key, const size_t keyIdx) {
        return key.isUnitLine() ? generateUnitLine(key)
                                : generateDomainLine(unitLines[keyIdx]->value, key);
      });

  return std::vector<NodeLine>(std::move_iterator(lines.begin()), std::move_iterator(lines.end()));
}

void NodeCache::clear() { cache_.clear(); }

size_t NodeCache::nLines() const { return cache_.nItems(); }

size_t NodeCache::nRetainedLines() const { return cache_.nRetainedItems(); }

size_t NodeCache::memoryBytes() const { return cache_.memoryBytes(); }

size_t NodeCache::getKeepThreshold() const { return cache_.getPolicy().keepThreshold; }

void NodeCache::setKeepThreshold(const size_t keepThreshold) {
  cache_.updatePolicy([&](misc::NodeLineCachePolicy& p) { p.keepThreshold = keepThreshold; });
}

size_t NodeCache::getReleaseThreshold() const { return cache_.getPolicy().releaseThreshold; }

void NodeCache::setReleaseThreshold(const size_t releaseThreshold) {
  cache_.updatePolicy([&](misc::NodeLineCachePolicy& p) { p.releaseThreshold = releaseThreshold; });
}

}  // namespace combigrid
}  // namespace sgpp
