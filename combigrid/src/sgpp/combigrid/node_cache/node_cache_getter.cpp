// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <sgpp/combigrid/node_cache/node_cache.hpp>
#include <sgpp/combigrid/node_cache/node_cache_getter.hpp>

namespace sgpp {
namespace combigrid {

/**
 * Intentionally leaked: no destructor runs at exit, so the cache outlives every static object
 * that may still query it or hold its lines.
 */
NodeCache& getGlobalNodeCache() {
  static NodeCache* const instance = new NodeCache();
  return *instance;
}

}  // namespace combigrid
}  // namespace sgpp
