// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file node_line_cache_policy.hpp
 * @brief Cost and retention of the node lines of a @c NodeCache (internal).
 */
#pragma once

#include <cstddef>
#include <sgpp/combigrid/constants.hpp>
#include <sgpp/combigrid/node_cache/node_line_key.hpp>

namespace sgpp {
namespace combigrid {

namespace misc {

/**
 * @brief @c misc::SharedCachePolicy of the node lines: the cost of a line is its number of stored
 * nodes; retained are the unit lines up to @f$\min\{\max\{K, S_f\}, R\}@f$ stored nodes (see
 * @c NodeCache).
 */
struct NodeLineCachePolicy {
  /// Total number of nodes from which the lines of a batch are generated in parallel.
  static constexpr size_t MIN_COST_FOR_CONCURRENCY =
      constants::node_cache::MIN_NODES_FOR_CONCURRENCY;

  /// Keep threshold @f$K@f$ (stored nodes).
  size_t keepThreshold = constants::node_cache::DEFAULT_KEEP_THRESHOLD;
  /// Release threshold @f$R@f$ (stored nodes).
  size_t releaseThreshold = constants::node_cache::DEFAULT_RELEASE_THRESHOLD;

  /// Number of stored nodes of the line of @p key; 0 for an invalid key (its generation throws).
  static size_t cost(const NodeLineKey& key) noexcept;

  /// Whether the line of @p key is retained; asks its node family for @f$S_f@f$.
  bool isRetained(const NodeLineKey& key) const;

  /// Memory of the nodes of the line of @p key in bytes.
  static size_t valueBytes(const NodeLineKey& key) noexcept;
};

}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
