// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <sgpp/combigrid/node_families/node_set.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/default_methods/barycentric_formula.hpp>
#include <sgpp/combigrid/tools/comparison/nearly_equal.hpp>
#include <span>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace global_interpolation {

namespace {

/**
 * Writes the basis values if they need no barycentric formula, and returns whether it did: up to
 * two nodes, or @p x on a node (where the formula would divide by zero).
 */
bool writeTrivialBasisValues(const double x, const std::span<const double> nodes,
                             const std::span<double> out) {
  const size_t nNodes = nodes.size();

  if (nNodes == 0) {
    return true;
  } else if (nNodes == 1) {
    out[0] = 1.0;
    return true;
  } else if (nNodes == 2) {
    const double t = (x - nodes[0]) / (nodes[1] - nodes[0]);
    out[0] = 1.0 - t;
    out[1] = t;
    return true;
  }

  for (size_t i = 0; i < nNodes; i++) {
    if (tools::nearlyEqual(x, nodes[i])) {
      std::ranges::fill(out, 0.0);
      out[i] = 1.0;
      return true;
    }
  }

  return false;
}

}  // namespace

void BarycentricFormula::genWeights(const NodeSet& set, const std::span<double> out) const {
  genWeights(set.nodes(), out);
}

void BarycentricFormula::genWeights(const std::span<const double> nodes,
                                    const std::span<double> out) {
  assert(out.size() == nodes.size());

  const size_t nNodes = nodes.size();
  if (nNodes == 0) {
    return;
  }

  // Per node i: - sum_{j != i} log |x_i - x_j| (in out) and the sign of prod_{j != i} (x_i - x_j)
  std::vector<int> signs(nNodes);

  for (size_t i = 0; i < nNodes; i++) {
    double logSum = 0;
    int sign = 1;

    for (size_t j = 0; j < nNodes; j++) {
      if (i != j) {
        const double diff = nodes[i] - nodes[j];
        const double aDiff = std::fabs(diff);
        assert(aDiff > 1e-12);
        logSum -= std::log(aDiff);
        if (diff < 0) sign *= -1;
      }
    }

    out[i] = logSum;
    signs[i] = sign;
  }

  const double maxLogSum = *std::ranges::max_element(out);

  for (size_t i = 0; i < nNodes; i++) {
    out[i] = signs[i] * std::exp(out[i] - maxLogSum);
  }
}

/**
 * The divisions are independent of each other (vectorized); only the sum runs in the order of the
 * nodes. One division for the normalization instead of one per node.
 */
void BarycentricFormula::basisValues(const double x, const std::span<const double> nodes,
                                     const std::span<const double> weights,
                                     const std::span<double> out) const {
  assert(weights.size() == nodes.size() && out.size() == nodes.size());

  if (writeTrivialBasisValues(x, nodes, out)) {
    return;
  }

  for (size_t i = 0; i < out.size(); i++) {
    out[i] = weights[i] / (x - nodes[i]);
  }

  double sum = 0.0;
  for (size_t i = 0; i < out.size(); i++) {
    sum += out[i];
  }

  const double inverse = 1.0 / sum;
  for (size_t i = 0; i < out.size(); i++) {
    out[i] *= inverse;
  }
}

}  // namespace global_interpolation

}  // namespace combigrid
}  // namespace sgpp
