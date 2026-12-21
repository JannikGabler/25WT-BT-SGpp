// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <sgpp/combigrid/tools/operators/global_interpolation/interpolation_methods/default_methods/barycentric_formula.hpp>
#include <span>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace tools {

void genBarycentricWeights(const std::span<const double> nodes, const std::span<double> out) {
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

}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
