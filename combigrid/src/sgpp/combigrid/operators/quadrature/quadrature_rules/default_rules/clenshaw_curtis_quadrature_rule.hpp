// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file clenshaw_curtis_quadrature_rule.hpp
 * @brief 1D Clenshaw-Curtis quadrature rule on the Chebyshev nodes of the second kind with the
 * boundary nodes.
 */
#pragma once

#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/quadrature_rule.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>

namespace sgpp {
namespace combigrid {

/**
 * @brief Concrete @c QuadRule implementations.
 */
namespace quadrature_rules {

/**
 * @brief Clenshaw-Curtis quadrature on the Chebyshev nodes of the second kind with the boundary
 * nodes (@c SecondTypeChebyshevNodes, the Clenshaw-Curtis nodes), on @f$[0,1]@f$.
 *
 * The @f$n = m + 1@f$ nodes are @f$x_k = \tfrac12(1 - \cos(k\pi/m))@f$, @f$k = 0, \ldots, m@f$;
 * the rule is the integral of the polynomial interpolant through them (consistent with the global
 * interpolation of the family), with positive weights, exact for polynomials of degree
 * @f$n - 1@f$ (@f$n@f$ for odd @f$n@f$). The weights come from Waldvogel's method
 * (@c tools::quadrature::genClenshawCurtisWeights: by an FFT if Eigen or Armadillo is enabled),
 * in the order of the nodes (increasing), symmetric bitwise. One node (the midpoint) has the
 * weight 1. The rule of the inner nodes alone is @c FejerSecondQuadRule.
 */
class ClenshawCurtisQuadRule : public QuadRule {
 public:
  /// @copydoc QuadRule::genWeights
  base::DataVector genWeights(GPCntType nNodes) const override;

  /// @copydoc QuadRule::genWeightsInplace
  void genWeightsInplace(std::span<double> out) const override;
};

}  // namespace quadrature_rules

}  // namespace combigrid
}  // namespace sgpp
