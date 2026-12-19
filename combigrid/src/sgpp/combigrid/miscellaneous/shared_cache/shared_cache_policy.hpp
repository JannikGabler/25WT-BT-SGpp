// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file shared_cache_policy.hpp
 * @brief Requirements on the policy of a @c misc::SharedCache (internal).
 */
#pragma once

#include <concepts>
#include <cstddef>

namespace sgpp {
namespace combigrid {

namespace misc {

/**
 * @brief The cache-specific rules of a @c SharedCache: a small copyable object that rates items by
 * their keys (the value of an item may still be under generation).
 *
 * - <tt>static cost(key)</tt>: estimated generation cost in units of the policy; must not throw (an
 *   invalid key may be rated 0, its generation throws). Orders the generation of a batch.
 * - <tt>static MIN_COST_FOR_CONCURRENCY</tt>: total cost from which a batch is generated in
 *   parallel.
 * - <tt>static valueBytes(key)</tt>: heap memory of the value in bytes; must not throw.
 * - <tt>isRetained(key)</tt>: whether the cache itself keeps the item alive; may depend on the
 *   state of the policy (e.g. thresholds), which the cache reads and changes under its lock only.
 */
template <typename P, typename Key>
concept SharedCachePolicy = std::copyable<P> && requires(const P& policy, const Key& key) {
  { P::cost(key) } noexcept -> std::same_as<size_t>;
  { P::MIN_COST_FOR_CONCURRENCY } -> std::convertible_to<size_t>;
  { P::valueBytes(key) } noexcept -> std::same_as<size_t>;
  { policy.isRetained(key) } -> std::same_as<bool>;
};

}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
