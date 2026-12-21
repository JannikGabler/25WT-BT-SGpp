// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file second_type_chebyshev_quadrature_rule.hpp
 * @brief Quadrature rule of the second-type Chebyshev nodes.
 */
#pragma once

#include <sgpp/combigrid/operators/quadrature/quadrature_rules/quadrature_rule.hpp>
#include <span>

namespace sgpp {
namespace combigrid {

namespace quadrature_rules {

/**
 * @brief Quadrature rule of the Chebyshev nodes of the second type (Clenshaw-Curtis nodes):
 * Clenshaw-Curtis quadrature with the boundary nodes, Fejér's second rule without them.
 *
 * Both are the integral of the polynomial through all nodes, with positive weights
 * (@c tools::quadrature::genClenshawCurtisWeights, @c tools::quadrature::genFejerSecondWeights).
 *
 * @warning Only for the node sets of @c SecondTypeChebyshevNodes: the weights follow from the
 * counts alone, for other nodes they are wrong and nothing checks it.
 */
class SecondTypeChebyshevQuadRule : public QuadRuleBase {
 public:
  /// @copydoc QuadRuleBase::genWeights
  void genWeights(const NodeSet& set, std::span<double> out) const override;
};

}  // namespace quadrature_rules

}  // namespace combigrid
}  // namespace sgpp
