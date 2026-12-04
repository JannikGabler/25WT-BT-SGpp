// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file clenshaw_curtis_quadrature_rule_getter.hpp
 * @brief Accessor for the shared Clenshaw-Curtis quadrature-rule instance.
 */
#pragma once

#include <sgpp/combigrid/operators/quadrature/quadrature_rules/quadrature_rule.hpp>

namespace sgpp {
namespace combigrid {

/**
 * @brief Returns a pointer to the (process-wide) Clenshaw-Curtis quadrature rule
 * (@c quadrature_rules::ClenshawCurtisQuadRule; second-kind Chebyshev nodes with the boundary
 * nodes).
 * @return Non-owning pointer to a singleton rule instance.
 */
QuadRule* getClenshawCurtisQuadRule();

}  // namespace combigrid
}  // namespace sgpp
