// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file node_line_data.hpp
 * @brief The nodes of one 1D node line and its item in a @c NodeCache (internal).
 */
#pragma once

#include <cstddef>
#include <memory>
#include <sgpp/combigrid/miscellaneous/shared_cache/shared_cache_item.hpp>
#include <sgpp/combigrid/node_cache/node_line_key.hpp>

namespace sgpp {
namespace combigrid {

namespace misc {

/**
 * @brief The nodes of one node line (boundary node 0, inner nodes, boundary node 1) in one
 * allocation that never moves.
 */
struct NodeLineData {
  /// The @c nNodes nodes.
  std::unique_ptr<double[]> nodes;
  /// Number of stored nodes, including the two boundary nodes.
  size_t nNodes = 0;
};

/// A node line in its cache: key, nodes and generation state.
using NodeLineItem = SharedCacheItem<NodeLineKey, NodeLineData>;

}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
