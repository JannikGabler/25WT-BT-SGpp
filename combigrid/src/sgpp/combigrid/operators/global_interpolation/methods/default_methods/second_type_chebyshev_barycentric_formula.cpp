// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <cassert>
#include <cstddef>
#include <sgpp/combigrid/node_families/node_set.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/default_methods/second_type_chebyshev_barycentric_formula.hpp>
#include <span>

namespace sgpp {
namespace combigrid {

namespace global_interpolation {

/**
 * Without boundary nodes the weights are computed from the nodes rather than from sines: as
 * accurate (the rounding of a node near an end cancels in w_i / (0 - x_i) and w_i / (1 - x_i))
 * and without a sine per node.
 */
void SecondTypeChebyshevBarycentricFormula::genWeights(const NodeSet& set,
                                                       const std::span<double> out) const {
  assert(out.size() == set.size());

  if (set.includesBoundary()) {
    for (size_t i = 0; i < out.size(); i++) {
      out[i] = (i % 2 == 0) ? 1.0 : -1.0;
    }
    out.front() *= 0.5;
    out.back() *= 0.5;
  } else {
    const std::span<const double> nodes = set.nodes();
    for (size_t i = 0; i < out.size(); i++) {
      out[i] = ((i % 2 == 0) ? 1.0 : -1.0) * nodes[i] * (1.0 - nodes[i]);
    }
  }
}

}  // namespace global_interpolation

}  // namespace combigrid
}  // namespace sgpp
