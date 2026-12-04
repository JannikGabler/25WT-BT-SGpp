// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file fejer_second_quadrature_rule.hpp
 * @brief 1D quadrature rule on the inner Chebyshev nodes of the second kind (Fejér's second
 * rule).
 */
#pragma once

#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/quadrature_rule.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>

namespace sgpp {
namespace combigrid {

namespace quadrature_rules {

/**
 * @brief Fejér's second rule: interpolatory quadrature on the Chebyshev nodes of the second kind
 * without the boundary nodes (@c SecondTypeChebyshevNodes, @c NodeFamily::genNodesWithoutBoundary),
 * on @f$[0,1]@f$.
 *
 * The @f$n = m - 1@f$ nodes are @f$x_k = \tfrac12(1 - \cos(k\pi/m))@f$, @f$k = 1, \ldots, m - 1@f$
 * (the inner nodes of the Clenshaw-Curtis rule of @f$m + 1@f$ nodes); the rule is the integral of
 * the polynomial interpolant through them (consistent with the global interpolation of the
 * family), with positive weights, exact for polynomials of degree @f$n - 1@f$ (@f$n@f$ for odd
 * @f$n@f$).
 *
 * The weights follow from Clenshaw-Curtis in closed form: the interpolant @f$q@f$ through the
 * inner nodes is also the interpolant through all @f$m + 1@f$ nodes of the data extended by
 * @f$q(\pm 1)@f$, so the inner weights are @f$w^{F}_k = w^{CC}_k + W (\ell_k(1) + \ell_k(-1))@f$
 * with the endpoint weight @f$W@f$ of Clenshaw-Curtis and the Lagrange polynomials @f$\ell_k@f$ of
 * the inner nodes (the zeros of @f$U_{m-1}@f$). On @f$[0,1]@f$, @f$W = 1/(2(m^2 - 1))@f$ for
 * even and @f$1/(2m^2)@f$ for odd @f$m@f$, and
 * @f$\ell_k(1) + \ell_k(-1) = -2(-1)^k@f$ for even and @f$-2(-1)^k \cos(k\pi/m)@f$ for odd
 * @f$m@f$. The cost is that of the Clenshaw-Curtis weights of @f$n + 2@f$ nodes
 * (@c tools::quadrature::genClenshawCurtisWeights) plus @f$O(n)@f$.
 *
 * Weights are returned in the order of the nodes (increasing) and are symmetric bitwise. One node
 * (the midpoint) has the weight 1.
 */
class FejerSecondQuadRule : public QuadRule {
 public:
  /// @copydoc QuadRule::genWeights
  base::DataVector genWeights(GPCntType nNodes) const override;

  /// @copydoc QuadRule::genWeightsInplace
  void genWeightsInplace(std::span<double> out) const override;
};

}  // namespace quadrature_rules

}  // namespace combigrid
}  // namespace sgpp
