// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file first_type_chebyshev_quadrature_rule.hpp
 * @brief Quadrature rule of the first-type Chebyshev nodes.
 */
#pragma once

#include <sgpp/combigrid/operators/quadrature/quadrature_rules/quadrature_rule.hpp>
#include <span>

namespace sgpp {
namespace combigrid {

namespace quadrature_rules {

/**
 * @brief Quadrature rule of the Chebyshev nodes of the first type: Fejér's first rule without the
 * boundary nodes, its extension to the boundary nodes with them.
 *
 * Both are the integral of the polynomial through all nodes
 * (@c tools::quadrature::genFejerFirstWeights).
 *
 * @warning Only for the node sets of @c FirstTypeChebyshevNodes: the weights follow from the counts
 * alone, for other nodes they are wrong and nothing checks it.
 */
class FirstTypeChebyshevQuadRule : public QuadRuleBase {
 public:
  /// @copydoc QuadRuleBase::genWeights
  void genWeights(const NodeSet& set, std::span<double> out) const override;
};

}  // namespace quadrature_rules

}  // namespace combigrid
}  // namespace sgpp
