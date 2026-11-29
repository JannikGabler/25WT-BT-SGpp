// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file node_storage_entry.hpp
 * @brief Entry of the map of a @c NodeStorage (internal).
 */
#pragma once

#include <cstdint>
#include <memory>
#include <sgpp/combigrid/miscellaneous/node_storage/node_line_data.hpp>

namespace sgpp {
namespace combigrid {

namespace misc {

/**
 * @brief What a @c NodeStorage keeps per key: a weak reference to the line (it stays findable
 * while any user holds it) and, for retained lines, a strong one (it stays alive until
 * @c NodeStorage::clear or a re-classification releases it).
 */
struct NodeStorageEntry {
  /// The line (expired once its last user released it and it is not retained).
  std::weak_ptr<NodeLineData> line;
  /// The line if it is retained, otherwise null.
  std::shared_ptr<NodeLineData> retained;
  /// Number of the batch query that created the line (a duplicate key of the same batch shares
  /// the line and does not wait for it).
  uint64_t creatorBatch = 0;
};

}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
