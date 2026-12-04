// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <numbers>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/default_rules/fejer_second_quadrature_rule.hpp>
#include <sgpp/combigrid/tools/operators/quadrature/quadrature_rules/clenshaw_curtis_weights.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace quadrature_rules {

base::DataVector FejerSecondQuadRule::genWeights(const GPCntType nNodes) const {
  base::DataVector weights(nNodes);
  genWeightsInplace(weights);
  return weights;
}

/**
 * From the Clenshaw-Curtis weights of the m + 1 = n + 2 nodes with boundary (class
 * documentation): w_k = w^CC_k - 2W (-1)^k c_k, c_k = 1 for even m and cos(k pi / m) for odd m,
 * with the closed-form 2W. The correction is symmetric under k -> m - k, so each weight is written
 * together with its mirror image (the Clenshaw-Curtis weights are symmetric bitwise).
 */
void FejerSecondQuadRule::genWeightsInplace(const std::span<double> out) const {
  const size_t n = out.size();
  if (n <= 1) {  // The midpoint (or no node)
    std::ranges::fill(out, 1.0);
    return;
  }

  const size_t m = n + 1;
  std::vector<double> closed(m + 1);
  tools::quadrature::genClenshawCurtisWeights(closed);

  const double mDouble = static_cast<double>(m);
  const bool mEven = (m % 2 == 0);
  const double twiceEndpointWeight =
      mEven ? 1.0 / (mDouble * mDouble - 1.0) : 1.0 / (mDouble * mDouble);

  for (size_t k = 1; k <= m / 2; k++) {
    const double sign = (k % 2 == 0) ? 1.0 : -1.0;
    const double c = mEven ? 1.0 : std::cos(std::numbers::pi * static_cast<double>(k) / mDouble);
    const double weight = closed[k] - twiceEndpointWeight * sign * c;
    out[k - 1] = weight;
    out[n - k] = weight;  // The same entry for k = m / 2 (even m)
  }
}

}  // namespace quadrature_rules

}  // namespace combigrid
}  // namespace sgpp
