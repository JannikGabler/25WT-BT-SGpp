// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file fejer_second_quadrature_rule_getter.hpp
 * @brief Accessor for the shared instance of Fejér's second quadrature rule.
 */
#pragma once

#include <sgpp/combigrid/operators/quadrature/quadrature_rules/quadrature_rule.hpp>

namespace sgpp {
namespace combigrid {

/**
 * @brief Returns a pointer to the (process-wide) Fejér's second quadrature rule
 * (@c quadrature_rules::FejerSecondQuadRule; second-kind Chebyshev nodes without the boundary
 * nodes).
 * @return Non-owning pointer to a singleton rule instance.
 */
QuadRule* getFejerSecondQuadRule();

}  // namespace combigrid
}  // namespace sgpp
