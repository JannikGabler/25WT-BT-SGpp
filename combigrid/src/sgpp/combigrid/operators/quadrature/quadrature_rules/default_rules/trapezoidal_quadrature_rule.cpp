// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <cstddef>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/default_rules/trapezoidal_quadrature_rule.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>

namespace sgpp {
namespace combigrid {

namespace quadrature_rules {

namespace {

/**
 * Correction of the composite pattern (in units of h / 2) at the node with index @p k counted from
 * the nearer end, for the end segment [0, h] without the node 0: the line through h, 2h integrates
 * to (3, -1) h / 2 over it (Lagrange polynomials over [-1, 0] in units of h), the trapezoidal rule
 * on [h, nh] holds (1, 2) there instead of the pattern (2, 2).
 */
double innerEndCorrection(const size_t k) {
  if (k == 0) return 2.0;  // 1 + 3 - 2
  return (k == 1) ? -1.0 : 0.0;
}

}  // namespace

TrapezoidalQuadRule::TrapezoidalQuadRule(const bool includeBoundary)
    : includeBoundary_(includeBoundary) {}

base::DataVector TrapezoidalQuadRule::genWeights(const GPCntType nNodes) const {
  base::DataVector weights(nNodes);
  genWeightsInplace(weights);
  return weights;
}

void TrapezoidalQuadRule::genWeightsInplace(const std::span<double> out) const {
  const size_t nNodes = out.size();

  if (nNodes == 0) {
    return;
  } else if (nNodes == 1) {
    out[0] = 1.0;
    return;
  } else if (!includeBoundary_) {
    genInnerWeightsInplace(out);
    return;
  }

  const double nodeDistance = 1 / static_cast<double>(nNodes - 1);

  std::ranges::fill(out, nodeDistance);
  out.front() = nodeDistance / 2;
  out.back() = nodeDistance / 2;
}

/**
 * Integer multiples of h / 2 (exact in double, hence symmetric bitwise): the composite pattern 2
 * plus the corrections of the end segments at the two outermost nodes of each end
 * (innerEndCorrection; they overlap for n <= 3). One pass and at most four fix-ups.
 */
void TrapezoidalQuadRule::genInnerWeightsInplace(const std::span<double> out) {
  const size_t nNodes = out.size();
  const double unit = 1.0 / (2.0 * static_cast<double>(nNodes + 1));
  std::ranges::fill(out, 2.0 * unit);

  const auto fix = [&](const size_t i) {
    out[i] = (2.0 + innerEndCorrection(i) + innerEndCorrection(nNodes - 1 - i)) * unit;
  };
  for (size_t i = 0; i < 2; i++) fix(i);
  for (size_t i = std::max<size_t>(2, nNodes - 2); i < nNodes; i++) fix(i);
}

}  // namespace quadrature_rules

}  // namespace combigrid
}  // namespace sgpp
