// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file node_line_key_hash.hpp
 * @brief Hash of a @c NodeLineKey.
 */
#pragma once

#include <cstddef>
#include <sgpp/combigrid/node_storage/node_line_key.hpp>

namespace sgpp {
namespace combigrid {

/**
 * @brief Hash of a @c NodeLineKey over all fields (the interval bounds by their bit patterns),
 * consistent with @c NodeLineKey::operator==.
 */
struct NodeLineKeyHash {
  /**
   * @brief Hashes @p key.
   * @param key Key to hash.
   * @return Hash value.
   */
  size_t operator()(const NodeLineKey& key) const noexcept;
};

}  // namespace combigrid
}  // namespace sgpp
