// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <cmath>
#include <sgpp/combigrid/tools/comparison/nearly_equal.hpp>

namespace sgpp {
namespace combigrid {
namespace tools {

bool nearlyEqual(const double a, const double b, const double abs_tol, const double rel_tol) {
  const double diff = std::fabs(a - b);
  if (diff <= abs_tol) return true;

  return diff <= rel_tol * std::max(std::fabs(a), std::fabs(b));
}

}  // namespace tools
}  // namespace combigrid
}  // namespace sgpp
