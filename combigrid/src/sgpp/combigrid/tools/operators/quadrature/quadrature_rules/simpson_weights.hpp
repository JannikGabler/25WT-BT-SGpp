// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file simpson_weights.hpp
 * @brief Weights of the composite Simpson rule on equidistant nodes in @f$[0,1]@f$, with or without
 * the boundary nodes 0 and 1.
 */
#pragma once

#include <span>

namespace sgpp {
namespace combigrid {

namespace tools {
namespace quadrature {

/**
 * @brief Writes the weights of the composite Simpson rule on an odd number @f$n@f$ of equidistant
 * nodes in @f$[0,1]@f$ (@c EquidistantNodes) to @p out: the integral of the piecewise quadratic
 * interpolant on the panels @f$[2ih, 2(i+1)h]@f$.
 *
 * With boundary nodes (@f$x_j = jh@f$, @f$j = 0, \ldots, n - 1@f$, @f$h = 1/(n-1)@f$) this is the
 * closed composite Simpson rule, weights @f$h/3 \cdot (1, 4, 2, 4, \ldots, 2, 4, 1)@f$.
 *
 * Without boundary nodes (@f$x_j = jh@f$, @f$j = 1, \ldots, n@f$, @f$h = 1/(n+1)@f$) the panels
 * are the same; the nodes 0 and 1 are missing, so the two end panels @f$[0, 2h]@f$ and
 * @f$[1 - 2h, 1]@f$ take the quadratic through their three nearest nodes (@f$h, 2h, 3h@f$ and
 * mirrored), extended to the boundary. The weights are
 * @f$h/3 \cdot (7, -1, 5, 2, 4, 2, \ldots, 4, 2, 5, -1, 7)@f$ for @f$n \ge 7@f$ (@f$n = 5@f$:
 * @f$(7, -1, 6, -1, 7)@f$, @f$n = 3@f$: Milne's rule @f$(8, -4, 8)@f$), exact for cubic
 * polynomials, with @f$\sum |w_j| = 1 + 4h/3 \le 5/3@f$. The panel boundaries (multiples of
 * @f$2h@f$) of a level are panel boundaries of every finer level, with and without boundary nodes,
 * so the interpolation spaces of the doubling growth are nested, as required for the exactness
 * of the combination technique on them. (The interpolatory rule on the inner nodes, open
 * Newton-Cotes, is not used: its weights grow exponentially, e.g. @f$\sum |w_j| \approx 10^3@f$
 * for 15 nodes.)
 *
 * One node (with or without boundary: the midpoint) has the weight 1. The weights are symmetric
 * bitwise.
 *
 * @param out             Output: the weights, @c out.size() = n.
 * @param includeBoundary Whether the nodes include 0 and 1.
 * @throws std::invalid_argument if n is even.
 */
void genSimpsonWeights(std::span<double> out, bool includeBoundary);

}  // namespace quadrature
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
