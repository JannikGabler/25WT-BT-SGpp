// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file shared_cache_generation.hpp
 * @brief An item that a batch of a @c misc::SharedCache has to generate (internal).
 */
#pragma once

#include <cstddef>
#include <exception>

namespace sgpp {
namespace combigrid {

namespace misc {

/**
 * @brief An item created by a batch query of a @c SharedCache, whose value this batch generates.
 *
 * @tparam Item The @c SharedCacheItem of the cache.
 */
template <typename Item>
struct SharedCacheGeneration {
  /// The item (kept alive by the handles of the batch).
  Item* item = nullptr;
  /// Index of its key in the batch.
  size_t keyIdx = 0;
  /// The exception of its generation, null if it succeeded.
  std::exception_ptr error;
};

}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
