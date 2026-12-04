// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file trapezoidal_quadrature_rule_getter.hpp
 * @brief Accessor for the shared instances of the quadrature rule of equidistant nodes (composite
 * trapezoidal).
 */
#pragma once

#include <sgpp/combigrid/operators/quadrature/quadrature_rules/quadrature_rule.hpp>

namespace sgpp {
namespace combigrid {

/**
 * @brief Returns a pointer to the (process-wide) quadrature rule of equidistant nodes (composite
 * trapezoidal) (@c quadrature_rules::TrapezoidalQuadRule).
 * @param includeBoundary Whether the node set includes the boundary nodes 0 and 1: the closed
 * composite trapezoidal rule or its counterpart for the inner nodes only.
 * @return Non-owning pointer to one of two singleton rule instances.
 */
QuadRule* getTrapezoidalQuadRule(bool includeBoundary);

}  // namespace combigrid
}  // namespace sgpp
