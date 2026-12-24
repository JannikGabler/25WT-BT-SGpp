// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file barycentric_formula.hpp
 * @brief Barycentric Lagrange interpolation for any nodes.
 */
#pragma once

#include <sgpp/combigrid/operators/global_interpolation/methods/interpolation_method.hpp>
#include <span>

namespace sgpp {
namespace combigrid {

/**
 * @brief Concrete @c InterpolationMethodBase implementations.
 */
namespace global_interpolation {

/**
 * @brief Polynomial interpolation by the barycentric formula (second form), for any node set; the
 * default method of a node family.
 *
 * With the barycentric weights @f$w_i = 1 / \prod_{j \ne i} (x_i - x_j)@f$ (up to a common
 * factor), the basis values are
 * @f[
 *   L_i(x) = \frac{w_i}{x - x_i} \Big/ \sum_j \frac{w_j}{x - x_j}.
 * @f]
 *
 * The weights are computed from the nodes in @f$O(n^2)@f$ per node set, which takes about 0.1 ms
 * for 100 and 0.15 s for 4000 nodes, and their round-off grows with the number of nodes (relative
 * errors of about 1e-11 for 2000 nodes). For nodes with closed-form weights, derive from this class
 * and override @ref genWeights only, as the formulas of the Chebyshev nodes do.
 */
class BarycentricFormula : public InterpolationMethodBase {
 public:
  /// @brief Writes the barycentric weights of @p set, scaled to a maximum absolute value of 1.
  void genWeights(const NodeSet& set, std::span<double> out) const override;

  /**
   * @brief Writes the barycentric weights of any @p nodes, scaled to a maximum absolute value of 1.
   *
   * The products are computed as sums of logarithms (no over- or underflow for any number of
   * nodes).
   *
   * @param nodes 1D nodes, pairwise different.
   * @param out   Output, the same size as @p nodes; must not overlap them.
   */
  static void genWeights(std::span<const double> nodes, std::span<double> out);

  /**
   * @brief Writes the basis values at @p x in one pass over the nodes.
   *
   * If @p x is a node (up to round-off), the result is the unit vector of that node. One and two
   * nodes (the constant and the linear interpolant) need no weights.
   *
   * @copydetails InterpolationMethodBase::basisValues
   */
  void basisValues(double x, std::span<const double> nodes, std::span<const double> weights,
                   std::span<double> out) const override;
};

}  // namespace global_interpolation

}  // namespace combigrid
}  // namespace sgpp
