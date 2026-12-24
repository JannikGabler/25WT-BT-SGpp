// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file growth_function.hpp
 * @brief Defines @c GrowthFunction, the handle of a growth function.
 */
#pragma once

#include <sgpp/combigrid/functions/growth_functions/growth_function_base.hpp>
#include <sgpp/combigrid/miscellaneous/shared_object/shared_object.hpp>

namespace sgpp {
namespace combigrid {

/// A growth function, used like a value (see @c SharedObject and @c GrowthFunctionBase).
using GrowthFunction = SharedObject<GrowthFunctionBase>;

}  // namespace combigrid
}  // namespace sgpp
