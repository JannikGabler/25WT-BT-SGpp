// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file node_storage_getter.hpp
 * @brief Accessor for the process-wide node storage.
 */
#pragma once

#include <sgpp/combigrid/node_storage/node_storage.hpp>

namespace sgpp {
namespace combigrid {

/**
 * @brief Returns the process-wide @c NodeStorage (default thresholds).
 *
 * Created on first use and never destroyed, so it may be used during static initialization and
 * destruction (e.g. by objects with static storage duration). Its lines are released by
 * @c clear(), like those of any storage.
 *
 * @return Reference to the global storage.
 */
NodeStorage& getGlobalNodeStorage();

}  // namespace combigrid
}  // namespace sgpp
