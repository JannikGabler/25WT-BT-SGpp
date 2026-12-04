// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file trapezoidal_quadrature_rule.hpp
 * @brief 1D composite trapezoidal quadrature on equidistant nodes in @f$[0,1]@f$, with or without
 * the boundary nodes 0 and 1.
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
 * @brief Composite trapezoidal quadrature on @f$n@f$ equidistant nodes in @f$[0,1]@f$
 * (@c EquidistantNodes): the integral of the piecewise linear interpolant.
 *
 * With boundary nodes (@f$h = 1/(n-1)@f$) the weights are @f$h \cdot (1/2, 1, \ldots, 1, 1/2)@f$.
 *
 * Without boundary nodes (@f$x_j = jh@f$, @f$j = 1, \ldots, n@f$, @f$h = 1/(n+1)@f$) the
 * interpolant is extended linearly from its first and last segment to @f$[0, h]@f$ and
 * @f$[1 - h, 1]@f$; the weights are @f$h \cdot (2, 1/2, 1, \ldots, 1, 1/2, 2)@f$ for @f$n \ge 4@f$
 * (@f$n = 3@f$: @f$(2, 0, 2)@f$, @f$n = 2@f$: @f$(3/2, 3/2)@f$), positive, exact for linear
 * polynomials.
 *
 * One node (with or without boundary: the midpoint) has the weight 1. The weights are symmetric
 * bitwise.
 */
class TrapezoidalQuadRule : public QuadRule {
 public:
  /**
   * @brief Constructs the rule for the node set with or without the boundary nodes 0 and 1.
   * @param includeBoundary Whether the nodes include 0 and 1 (as
   * @c NodeFamily::genNodesWithBoundary).
   */
  explicit TrapezoidalQuadRule(bool includeBoundary);

  /// @copydoc QuadRule::genWeights
  base::DataVector genWeights(GPCntType nNodes) const override;

  /// @copydoc QuadRule::genWeightsInplace
  void genWeightsInplace(std::span<double> out) const override;

  /// @brief Returns whether the rule is the one for the node set with the boundary nodes.
  bool includesBoundary() const noexcept { return includeBoundary_; }

 private:
  /// @brief Weights without the boundary nodes (count >= 2).
  static void genInnerWeightsInplace(std::span<double> out);

  const bool includeBoundary_;  ///< Whether the node set includes 0 and 1.
};

}  // namespace quadrature_rules

}  // namespace combigrid
}  // namespace sgpp
