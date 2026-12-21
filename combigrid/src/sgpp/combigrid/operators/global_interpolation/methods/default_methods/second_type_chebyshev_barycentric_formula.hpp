// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file second_type_chebyshev_barycentric_formula.hpp
 * @brief Barycentric formula with the closed-form weights of the second-type Chebyshev nodes.
 */
#pragma once

#include <sgpp/combigrid/operators/global_interpolation/methods/default_methods/barycentric_formula.hpp>
#include <span>

namespace sgpp {
namespace combigrid {

namespace global_interpolation {

/**
 * @brief Barycentric formula for the Chebyshev nodes of the second type (Clenshaw-Curtis nodes),
 * with and without the boundary nodes: weights in closed form, @f$O(n)@f$ and accurate to round-off
 * for any number of nodes.
 *
 * @warning Only for the node sets of @c SecondTypeChebyshevNodes: for other nodes, the result is
 * not the polynomial interpolant, and nothing checks it. The formula for any nodes is
 * @c BarycentricFormula.
 *
 * With boundary nodes, the weights are @f$(-1)^i@f$, halved at both ends. Without them, the
 * weights of the inner nodes are multiplied by their distances to the two missing nodes:
 * @f$(-1)^i x_i (1 - x_i)@f$ (@f$= (-1)^i \sin^2(\theta_i) / 4@f$ for
 * @f$x_i = (1 - \cos\theta_i) / 2@f$).
 */
class SecondTypeChebyshevBarycentricFormula : public BarycentricFormula {
 public:
  /// @copydoc InterpolationMethodBase::genWeights
  void genWeights(const NodeSet& set, std::span<double> out) const override;
};

}  // namespace global_interpolation

}  // namespace combigrid
}  // namespace sgpp
