// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <sgpp/combigrid/node_storage/node_storage.hpp>
#include <sgpp/combigrid/node_storage/node_storage_getter.hpp>

namespace sgpp {
namespace combigrid {

/**
 * Intentionally leaked: no destructor runs at exit, so the storage outlives every static object
 * that may still query it or hold its lines.
 */
NodeStorage& getGlobalNodeStorage() {
  static NodeStorage* const instance = new NodeStorage();
  return *instance;
}

}  // namespace combigrid
}  // namespace sgpp
