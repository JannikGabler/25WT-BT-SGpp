// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <cstddef>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/default_rules/simpson_quadrature_rule.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <stdexcept>

namespace sgpp {
namespace combigrid {

namespace quadrature_rules {

namespace {

/**
 * Correction of the composite pattern (in units of h / 3) at the node with index @p k counted from
 * the nearer end. There the pattern is (4, 2, 4); the true weights are the contributions of the
 * inner panels, (0, 1, 4), plus those of the end panel [0, 2h] without the node 0, whose quadratic
 * through h, 2h, 3h integrates to (7, -2, 1) (Lagrange polynomials over [-1, 1] in units of h).
 */
double innerEndCorrection(const size_t k) {
  if (k == 0) return 3.0;       // 0 + 7 - 4
  if (k == 1) return -3.0;      // 1 - 2 - 2
  return (k == 2) ? 1.0 : 0.0;  // 4 + 1 - 4
}

}  // namespace

SimpsonQuadRule::SimpsonQuadRule(const bool includeBoundary) : includeBoundary_(includeBoundary) {}

base::DataVector SimpsonQuadRule::genWeights(const GPCntType nNodes) const {
  base::DataVector weights(nNodes);
  genWeightsInplace(weights);
  return weights;
}

void SimpsonQuadRule::genWeightsInplace(const std::span<double> out) const {
  const size_t nNodes = out.size();

  if ((nNodes & 1) == 0) {  // Is nNodes even?
    throw std::invalid_argument("The argument 'nNodes' has to be odd.");
  } else if (nNodes == 1) {
    out[0] = 1.0;
  } else if (includeBoundary_) {
    genClosedWeightsInplace(out);
  } else {
    genInnerWeightsInplace(out);
  }
}

void SimpsonQuadRule::genClosedWeightsInplace(const std::span<double> out) {
  const size_t nNodes = out.size();
  const double w1 = 1 / (3 * static_cast<double>(nNodes - 1));
  const double w2 = 4 * w1;
  const double w3 = 2 * w1;

  size_t i = 0;
  out[i++] = w1;
  for (size_t k = 0; k < (nNodes - 3) / 2; k++) {
    out[i++] = w2;
    out[i++] = w3;
  }
  out[i++] = w2;
  out[i] = w1;
}

/**
 * Integer multiples of h / 3 (exact in double, hence symmetric bitwise): the composite pattern
 * (4 at the panel midpoints, the nodes of odd number j, 2 at the panel boundaries) plus the
 * corrections of the end panels at the three outermost nodes of each end (innerEndCorrection; they
 * overlap for n <= 5). One vectorizable pass and at most six fix-ups.
 */
void SimpsonQuadRule::genInnerWeightsInplace(const std::span<double> out) {
  const size_t nNodes = out.size();
  const double unit = 1.0 / (3.0 * static_cast<double>(nNodes + 1));

  for (size_t i = 0; i + 1 < nNodes; i += 2) {  // nNodes is odd
    out[i] = 4.0 * unit;
    out[i + 1] = 2.0 * unit;
  }
  out[nNodes - 1] = 4.0 * unit;

  const auto fix = [&](const size_t i) {
    const double pattern = (i % 2 == 0) ? 4.0 : 2.0;
    out[i] = (pattern + innerEndCorrection(i) + innerEndCorrection(nNodes - 1 - i)) * unit;
  };
  for (size_t i = 0; i < 3; i++) fix(i);
  for (size_t i = std::max<size_t>(3, nNodes - 3); i < nNodes; i++) fix(i);
}

}  // namespace quadrature_rules

}  // namespace combigrid
}  // namespace sgpp
