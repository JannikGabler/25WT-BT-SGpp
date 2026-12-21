// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <sgpp/combigrid/node_families/node_set.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/default_methods/barycentric_formula.hpp>
#include <sgpp/combigrid/tools/comparison/nearly_equal.hpp>
#include <sgpp/combigrid/tools/operators/global_interpolation/interpolation_methods/default_methods/barycentric_formula.hpp>
#include <span>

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
  tools::genBarycentricWeights(set.nodes(), out);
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
