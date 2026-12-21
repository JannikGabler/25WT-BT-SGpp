// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <numbers>
#include <sgpp/combigrid/node_families/node_set.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/default_methods/first_type_chebyshev_barycentric_formula.hpp>
#include <span>

namespace sgpp {
namespace combigrid {

namespace global_interpolation {

/**
 * The sines come from the angles, not from the nodes (sin(theta) = 2 sqrt(x (1 - x))): with the
 * boundary nodes, the rounding of the nodes near the ends would spoil 1 / sin(theta)
 * (interpolation errors of 2e-11 for 1000 nodes instead of 6e-15).
 */
void FirstTypeChebyshevBarycentricFormula::genWeights(const NodeSet& set,
                                                      const std::span<double> out) const {
  assert(out.size() == set.size());

  const bool withBoundary = set.includesBoundary();
  const size_t nInner = set.nInnerNodes();
  const double angleUnit = std::numbers::pi / (2.0 * static_cast<double>(nInner));

  for (size_t i = 0; i < nInner; i++) {
    const size_t fromEnd = std::min(i, nInner - 1 - i);  // Symmetric weights
    const double sine = std::sin(static_cast<double>(2 * fromEnd + 1) * angleUnit);
    const double sign = (i % 2 == 0) ? 1.0 : -1.0;

    if (withBoundary) {
      out[i + 1] = -sign / (static_cast<double>(nInner) * sine);
    } else {
      out[i] = sign * sine;
    }
  }

  if (withBoundary) {
    out.front() = 0.5;
    out.back() = (out.size() % 2 == 0) ? -0.5 : 0.5;
  }
}

}  // namespace global_interpolation

}  // namespace combigrid
}  // namespace sgpp
