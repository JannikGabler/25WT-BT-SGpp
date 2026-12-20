// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file barycentric_weight_cache_policy.hpp
 * @brief Cost and retention of the entries of a @c BarycentricWeightCache (internal).
 */
#pragma once

#include <cstddef>
#include <cstdint>
#include <sgpp/combigrid/barycentric_weight_cache/barycentric_weight_key.hpp>
#include <sgpp/combigrid/constants.hpp>

namespace sgpp {
namespace combigrid {

namespace misc {

/**
 * @brief @c misc::SharedCachePolicy of the barycentric weights: the cost of n weights is
 * @f$n^2@f$; retained are the node sets with at most @f$K@f$ nodes.
 */
struct BarycentricWeightCachePolicy {
  /// No parallel batches: every query asks for one node set, whose weights are computed in parallel
  /// themselves (@c tools::barycentricFormulaWeights).
  static constexpr size_t MIN_COST_FOR_CONCURRENCY = SIZE_MAX;

  /// Keep threshold @f$K@f$ (number of nodes).
  size_t keepThreshold = constants::barycentric_weight_cache::DEFAULT_KEEP_THRESHOLD;

  /// Squared number of nodes of @p key.
  static size_t cost(const BarycentricWeightKey& key) noexcept {
    return key.nNodes() * key.nNodes();
  }

  /// Whether the weights of @p key are retained.
  bool isRetained(const BarycentricWeightKey& key) const noexcept {
    return key.nNodes() <= keepThreshold;
  }

  /// Memory of the weights of @p key in bytes.
  static size_t valueBytes(const BarycentricWeightKey& key) noexcept {
    return key.nNodes() * sizeof(double);
  }
};

}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
