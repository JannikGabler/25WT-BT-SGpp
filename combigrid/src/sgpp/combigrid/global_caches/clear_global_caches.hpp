// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file clear_global_caches.hpp
 * @brief Clears all process-wide data caches.
 */
#pragma once

namespace sgpp {
namespace combigrid {

/**
 * @brief Clears all process-wide data caches of the module (the node cache
 * @c getGlobalNodeCache() and the cache of barycentric weights
 * @c getGlobalBarycentricWeightCache()), e.g. to release memory or to start a measurement cold.
 *
 * Data in use stays valid: existing grids and handles are not affected; released data is generated
 * anew by the next query. May be called concurrently with any use of the caches.
 *
 * Not cleared are caches that belong to an object: custom node caches (@c NodeCache::clear),
 * the cross-call operator data of a grid (@c SparseGridBase::clearCrossCallOperatorDataCache) and
 * the caches of cached source functions.
 */
void clearGlobalCaches();

}  // namespace combigrid
}  // namespace sgpp
