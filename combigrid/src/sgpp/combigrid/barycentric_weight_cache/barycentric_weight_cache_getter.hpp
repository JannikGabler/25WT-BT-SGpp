// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file barycentric_weight_cache_getter.hpp
 * @brief Accessor for the process-wide cache of barycentric weights.
 */
#pragma once

#include <sgpp/combigrid/barycentric_weight_cache/barycentric_weight_cache.hpp>

namespace sgpp {
namespace combigrid {

/**
 * @brief Returns the process-wide @c BarycentricWeightCache (retains all weights by default).
 *
 * Created on first use and never destroyed, so it may be used during static initialization and
 * destruction. Its weights are released by @c BarycentricWeightCache::clear and by
 * @c clearGlobalCaches.
 *
 * @return Reference to the global cache.
 */
BarycentricWeightCache& getGlobalBarycentricWeightCache();

}  // namespace combigrid
}  // namespace sgpp
