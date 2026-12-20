// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file barycentric_weight_key_hash.hpp
 * @brief Hash of a @c BarycentricWeightKey.
 */
#pragma once

#include <cstddef>
#include <sgpp/combigrid/barycentric_weight_cache/barycentric_weight_key.hpp>

namespace sgpp {
namespace combigrid {

/**
 * @brief Hash of a @c BarycentricWeightKey over all fields.
 */
struct BarycentricWeightKeyHash {
  /**
   * @brief Hashes @p key.
   * @param key Key to hash.
   * @return Hash value.
   */
  size_t operator()(const BarycentricWeightKey& key) const noexcept;
};

}  // namespace combigrid
}  // namespace sgpp
