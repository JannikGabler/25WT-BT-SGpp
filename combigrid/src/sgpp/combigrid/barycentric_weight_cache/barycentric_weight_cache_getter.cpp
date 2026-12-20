// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <sgpp/combigrid/barycentric_weight_cache/barycentric_weight_cache.hpp>
#include <sgpp/combigrid/barycentric_weight_cache/barycentric_weight_cache_getter.hpp>

namespace sgpp {
namespace combigrid {

/// Intentionally leaked, as the global node cache: it outlives every static object that may use it.
BarycentricWeightCache& getGlobalBarycentricWeightCache() {
  static BarycentricWeightCache* const instance = new BarycentricWeightCache();
  return *instance;
}

}  // namespace combigrid
}  // namespace sgpp
