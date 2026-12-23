// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file node_family.hpp
 * @brief Defines @c NodeFamily, the handle of a 1D node family.
 */
#pragma once

#include <sgpp/combigrid/miscellaneous/shared_object/shared_object.hpp>
#include <sgpp/combigrid/node_families/node_family_base.hpp>

namespace sgpp {
namespace combigrid {

/// A node family, used like a value (see @c SharedObject and @c NodeFamilyBase).
using NodeFamily = SharedObject<NodeFamilyBase>;

}  // namespace combigrid
}  // namespace sgpp
