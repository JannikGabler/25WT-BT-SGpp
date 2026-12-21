// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file first_type_chebyshev_barycentric_formula.hpp
 * @brief Barycentric formula with the closed-form weights of the first-type Chebyshev nodes.
 */
#pragma once

#include <sgpp/combigrid/operators/global_interpolation/methods/default_methods/barycentric_formula.hpp>
#include <span>

namespace sgpp {
namespace combigrid {

namespace global_interpolation {

/**
 * @brief Barycentric formula for the Chebyshev nodes of the first type, with and without the
 * boundary nodes: weights in closed form, @f$O(n)@f$ and accurate to round-off for any number of
 * nodes.
 *
 * @warning Only for the node sets of @c FirstTypeChebyshevNodes: for other nodes, the result is
 * not the polynomial interpolant, and nothing checks it. The formula for any nodes is
 * @c BarycentricFormula.
 *
 * Without boundary nodes, the weights of the m nodes @f$x_i = (1 - \cos\theta_i) / 2@f$ are
 * @f$(-1)^i \sin\theta_i@f$. With the boundary nodes, those of the inner nodes are divided by their
 * distances to 0 and 1, i.e. @f$(-1)^i / \sin\theta_i@f$ up to a common factor; scaled by
 * @f$1 / m@f$, both ends have the weight 1/2. The signs alternate over all nodes.
 */
class FirstTypeChebyshevBarycentricFormula : public BarycentricFormula {
 public:
  /// @copydoc InterpolationMethodBase::genWeights
  void genWeights(const NodeSet& set, std::span<double> out) const override;
};

}  // namespace global_interpolation

}  // namespace combigrid
}  // namespace sgpp
