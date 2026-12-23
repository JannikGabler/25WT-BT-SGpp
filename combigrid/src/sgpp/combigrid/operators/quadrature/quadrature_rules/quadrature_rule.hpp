// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file quadrature_rule.hpp
 * @brief Defines @c QuadRule, the handle of a 1D quadrature rule.
 */
#pragma once

#include <sgpp/combigrid/miscellaneous/shared_object/shared_object.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/quadrature_rule_base.hpp>

namespace sgpp {
namespace combigrid {

/// A quadrature rule, used like a value (see @c SharedObject and @c QuadRuleBase).
using QuadRule = SharedObject<QuadRuleBase>;

}  // namespace combigrid
}  // namespace sgpp
