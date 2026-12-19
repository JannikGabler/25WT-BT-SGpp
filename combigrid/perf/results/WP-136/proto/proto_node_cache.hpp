// WP-136 phase 1 prototype (not library code): the node storage on top of proto::SharedCache.
#pragma once

#include <cmath>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/node_storage/node_line_key.hpp>
#include <sgpp/combigrid/node_storage/node_line_key_hash.hpp>
#include <sgpp/combigrid/tools/data_vector/normalization.hpp>
#include <utility>

#include "proto_shared_cache.hpp"

namespace proto {

using sgpp::combigrid::NodeLineKey;
using sgpp::combigrid::NodeLineKeyHash;

struct Nodes {
  std::unique_ptr<double[]> nodes;
  size_t nNodes = 0;
};

struct NodePolicy {
  size_t keep = 4096, release = size_t{1} << 20;
  size_t cost(const NodeLineKey& k) const {
    return k.nInnerNodesOfCoarserSet <= k.nInnerNodes
               ? size_t{k.nInnerNodes} - k.nInnerNodesOfCoarserSet + 2
               : 0;
  }
  size_t minParallelCost() const { return 4096; }
  size_t ownRegionCost() const { return size_t{1} << 17; }
  bool isRetained(const NodeLineKey& k) const {
    if (!k.isUnitLine() || k.nodeFamily == nullptr) return false;
    const size_t n = cost(k);
    return n > 0 &&
           n <= std::min(std::max(keep, k.nodeFamily->getSuggestedNodeStorageKeepThreshold()),
                         release);
  }
};

/// CC only (model of WP-98's sub-range generator): the formula of the library, in OpenMP chunks.
inline void chunkedCC(const size_t n, double* const out) {
  const double f1 = M_PI / static_cast<double>(n + 1);
#pragma omp parallel for schedule(static) if (omp_in_parallel() == 0)
  for (size_t i = 1; i <= n; i++) {
    out[i - 1] = std::cos(f1 * static_cast<double>(n - i + 1)) / 2 + 0.5;
  }
}

template <Opt O, bool CHUNKED = false>
class NodeCache {
 public:
  using Cache = SharedCache<NodeLineKey, Nodes, NodeLineKeyHash, NodePolicy, O>;
  using Handle = typename Cache::Handle;
  struct Line {  // = NodeLine
    std::shared_ptr<const Item<NodeLineKey, Nodes>> data;
  };

  std::vector<Line> getLines(const std::span<const NodeLineKey> keys) {
    if constexpr (O.hitPath) {
      std::vector<Handle> hits(keys.size());
      if (cache_.find(keys, hits)) return toLines(std::move(hits));
    }
    std::vector<NodeLineKey> unitKeys;
    std::vector<size_t> domainKeyIdx;
    for (size_t i = 0; i < keys.size(); i++) {
      if (!keys[i].isUnitLine()) {
        unitKeys.push_back(keys[i].unitKey());
        domainKeyIdx.push_back(i);
      }
    }
    std::vector<Handle> unitLines;
    if (!unitKeys.empty()) {
      std::vector<Handle> found =
          cache_.get(unitKeys, [](const NodeLineKey& key, size_t) { return genUnit(key); });
      unitLines.resize(keys.size());
      for (size_t j = 0; j < domainKeyIdx.size(); j++)
        unitLines[domainKeyIdx[j]] = std::move(found[j]);
    }
    return toLines(cache_.get(keys, [&](const NodeLineKey& key, const size_t idx) {
      return key.isUnitLine() ? genUnit(key) : genDomain(key, unitLines[idx]->value);
    }));
  }

  /// Caller-provided result buffer (hits only): no allocation at all.
  bool find(const std::span<const NodeLineKey> keys, const std::span<Handle> out) const {
    return cache_.find(keys, out);
  }

  void clear() { cache_.clear(); }

 private:
  static std::vector<Line> toLines(std::vector<Handle>&& handles) {
    std::vector<Line> lines;
    lines.reserve(handles.size());
    for (Handle& handle : handles) lines.emplace_back(std::move(handle));
    return lines;
  }
  static Nodes genUnit(const NodeLineKey& key) {
    Nodes result{nullptr, key.nStoredNodes()};
    result.nodes = std::make_unique_for_overwrite<double[]>(result.nNodes);
    if (CHUNKED && !key.isDeltaLine()) {
      result.nodes[0] = 0.0;
      result.nodes[result.nNodes - 1] = 1.0;
      chunkedCC(key.nInnerNodes, result.nodes.get() + 1);
    } else if (key.isDeltaLine()) {
      key.nodeFamily->genDeltaNodesWithBoundary(key.nInnerNodes, key.nInnerNodesOfCoarserSet,
                                                {result.nodes.get(), result.nNodes});
    } else {
      key.nodeFamily->genNodesWithBoundary(key.nInnerNodes + 2,
                                           {result.nodes.get(), result.nNodes});
    }
    return result;
  }
  static Nodes genDomain(const NodeLineKey& key, const Nodes& unit) {
    Nodes result{std::make_unique_for_overwrite<double[]>(unit.nNodes), unit.nNodes};
    const double lower = key.interval.first, width = key.interval.second - lower;
    for (size_t i = 0; i < unit.nNodes; i++)
      result.nodes[i] = sgpp::combigrid::tools::mapToDomain(unit.nodes[i], lower, width);
    return result;
  }
  Cache cache_;
};

}  // namespace proto
