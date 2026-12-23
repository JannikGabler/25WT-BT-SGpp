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
#include <sgpp/combigrid/node_cache/node_line_key.hpp>

namespace sgpp {
namespace combigrid {

/**
 * @brief Hash of a @c NodeLineKey over the counts and the interval (its bounds by their bit
 * patterns), consistent with @c NodeLineKey::operator==. The node family does not enter, as equal
 * families may be different objects; lines of different families collide.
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
