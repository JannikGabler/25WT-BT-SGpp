// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <sgpp/combigrid/barycentric_weight_cache/barycentric_weight_cache.hpp>
#include <sgpp/combigrid/barycentric_weight_cache/barycentric_weight_cache_getter.hpp>
#include <sgpp/combigrid/global_caches/clear_global_caches.hpp>
#include <sgpp/combigrid/node_cache/node_cache.hpp>
#include <sgpp/combigrid/node_cache/node_cache_getter.hpp>

namespace sgpp {
namespace combigrid {

void clearGlobalCaches() {
  getGlobalNodeCache().clear();
  getGlobalBarycentricWeightCache().clear();
}

}  // namespace combigrid
}  // namespace sgpp
