// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file shared_cache_entry.hpp
 * @brief Entry of the map of a @c misc::SharedCache (internal).
 */
#pragma once

#include <memory>

namespace sgpp {
namespace combigrid {

namespace misc {

/**
 * @brief What a @c SharedCache keeps per key: a weak reference to the item (it stays findable while
 * any user holds it) and, for retained items, a strong one (it stays alive until
 * @c SharedCache::clear or a change of the policy releases it).
 *
 * @tparam Item The @c SharedCacheItem of the cache.
 */
template <typename Item>
struct SharedCacheEntry {
  /// The item (expired once its last user released it and it is not retained).
  std::weak_ptr<const Item> item;
  /// The item if it is retained, otherwise null.
  std::shared_ptr<const Item> retained;
};

}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
