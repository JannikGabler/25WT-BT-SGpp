// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file node_line.hpp
 * @brief Shared handle of a 1D node line of a @c NodeStorage.
 */
#pragma once

#include <cstddef>
#include <memory>
#include <sgpp/combigrid/miscellaneous/node_storage/node_line_data.hpp>
#include <sgpp/combigrid/node_storage/node_line_key.hpp>
#include <span>

namespace sgpp {
namespace combigrid {

/**
 * @brief Shared, read-only handle of a node line (obtained from @c NodeStorage::getLine /
 * @c getLines).
 *
 * The line stays alive (and its nodes at the same address) as long as any handle refers to it,
 * independently of the storage it came from. Copying a handle copies the reference, not the
 * nodes. A default-constructed handle refers to no line; its accessors must not be called.
 */
class NodeLine {
 public:
  /// Handle that refers to no line.
  NodeLine() = default;

  /**
   * @brief Handle of a generated line (used by @c NodeStorage).
   * @param data The line; must be generated (@c misc::NodeLineData::READY).
   */
  explicit NodeLine(std::shared_ptr<const misc::NodeLineData> data) noexcept;

  /**
   * @brief The nodes of the line, in ascending order.
   * @param includeBoundary @c true: all stored nodes (0, inner nodes, 1); @c false: the inner
   * nodes only (the stored nodes without the first and the last one).
   * @return View of the nodes, valid while a handle of the line exists.
   */
  std::span<const double> nodes(bool includeBoundary) const noexcept;

  /**
   * @brief Number of stored nodes, including the two boundary nodes.
   * @return Size of @c nodes(true).
   */
  size_t nStoredNodes() const noexcept;

  /**
   * @brief Key of the line.
   * @return The key the line was generated for.
   */
  const NodeLineKey& key() const noexcept;

  /**
   * @brief Whether the handle refers to a line.
   * @return @c false for a default-constructed handle.
   */
  explicit operator bool() const noexcept;

 private:
  std::shared_ptr<const misc::NodeLineData> data_;
};

}  // namespace combigrid
}  // namespace sgpp
