// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <cstdint>
#include <sgpp/combigrid/tools/operators/quadrature/quadrature_rules/chebyshev_integrals.hpp>

namespace sgpp {
namespace combigrid {

namespace tools {
namespace quadrature {

double chebyshevIntegral(const uint64_t k) {
  if (k % 2 == 1) return 0.0;
  const double kDouble = static_cast<double>(k);
  return 2.0 / (1.0 - kDouble * kDouble);
}

double cosineSumCoefficient(const uint64_t j) {
  const double jDouble = static_cast<double>(j);
  return 1.0 / (4.0 * jDouble * jDouble - 1.0);
}

}  // namespace quadrature
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
