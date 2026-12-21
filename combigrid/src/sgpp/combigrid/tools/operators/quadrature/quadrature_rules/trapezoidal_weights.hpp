// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org
/**
 * @file trapezoidal_weights.hpp
 * @brief Weights of the composite trapezoidal rule on equidistant nodes in @f$[0,1]@f$, with or
 * without the boundary nodes 0 and 1.
 */
#pragma once

#include <span>

namespace sgpp {
namespace combigrid {

namespace tools {
namespace quadrature {

/**
 * @brief Writes the weights of the composite trapezoidal rule on @f$n@f$ equidistant nodes in
 * @f$[0,1]@f$ (@c EquidistantNodes) to @p out: the integral of the piecewise linear interpolant.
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
 *
 * @param out             Output: the weights, @c out.size() = n.
 * @param includeBoundary Whether the nodes include 0 and 1.
 */
void genTrapezoidalWeights(std::span<double> out, bool includeBoundary);

}  // namespace quadrature
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
