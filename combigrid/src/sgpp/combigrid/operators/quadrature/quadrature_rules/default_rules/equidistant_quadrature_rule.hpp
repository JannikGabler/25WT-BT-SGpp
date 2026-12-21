// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file equidistant_quadrature_rule.hpp
 * @brief Quadrature rule of the equidistant nodes.
 */
#pragma once

#include <sgpp/combigrid/operators/quadrature/quadrature_rules/quadrature_rule.hpp>
#include <span>

namespace sgpp {
namespace combigrid {

/**
 * @brief Concrete @c QuadRuleBase implementations.
 */
namespace quadrature_rules {

/**
 * @brief Quadrature rule of the equidistant nodes: the composite Simpson rule for an odd number of
 * nodes, the composite trapezoidal rule for an even one, each with and without the boundary nodes.
 *
 * These are the integrals of the piecewise quadratic and linear interpolants
 * (@c tools::quadrature::genSimpsonWeights, @c tools::quadrature::genTrapezoidalWeights), not of
 * the polynomial through all nodes (Newton-Cotes), whose weights grow exponentially with the number
 * of nodes.
 *
 * @warning Only for the node sets of @c EquidistantNodes: the weights follow from the counts alone,
 * for other nodes they are wrong and nothing checks it.
 */
class EquidistantQuadRule : public QuadRuleBase {
 public:
  /// @copydoc QuadRuleBase::genWeights
  void genWeights(const NodeSet& set, std::span<double> out) const override;
};

}  // namespace quadrature_rules

}  // namespace combigrid
}  // namespace sgpp
