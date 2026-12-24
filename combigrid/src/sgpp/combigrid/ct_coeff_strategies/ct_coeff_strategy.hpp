// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file ct_coeff_strategy.hpp
 * @brief The strategy of the combination coefficients as a value.
 */
#pragma once

#include <sgpp/combigrid/ct_coeff_strategies/ct_coeff_strategy_base.hpp>
#include <sgpp/combigrid/miscellaneous/shared_object/shared_object.hpp>

namespace sgpp {
namespace combigrid {

/// @brief A way to compute combination coefficients, used as a value (see @c CTCoeffStrategyBase
/// and @c SharedObject): constructed implicitly from any strategy object, copies share it.
using CTCoeffStrategy = SharedObject<CTCoeffStrategyBase>;

}  // namespace combigrid
}  // namespace sgpp
