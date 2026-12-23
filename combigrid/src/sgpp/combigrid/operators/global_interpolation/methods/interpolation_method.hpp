// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file interpolation_method.hpp
 * @brief Defines @c InterpolationMethod, the handle of a 1D interpolation method.
 */
#pragma once

#include <sgpp/combigrid/miscellaneous/shared_object/shared_object.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/interpolation_method_base.hpp>

namespace sgpp {
namespace combigrid {

/// An interpolation method, used like a value (see @c SharedObject and @c InterpolationMethodBase).
using InterpolationMethod = SharedObject<InterpolationMethodBase>;

}  // namespace combigrid
}  // namespace sgpp
