// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <omp.h>

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <sgpp/combigrid/constants.hpp>
#include <sgpp/combigrid/tools/operators/global_interpolation/interpolation_methods/default_methods/barycentric_formula.hpp>
#include <span>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace tools {

namespace {

/// Computes row @p i of the weights: @p logSum = - sum_{j != i} log |nodes[i] - nodes[j]| and
/// @p sign = the sign of prod_{j != i} (nodes[i] - nodes[j]).
void computeRow(const std::span<const double> nodes, const size_t i, double& logSum, int& sign) {
  const double nodeI = nodes[i];
  double sum = 0;
  int s = 1;

  for (size_t j = 0; j < nodes.size(); j++) {
    if (i != j) {
      const double diff = nodeI - nodes[j];
      const double aDiff = std::fabs(diff);
      assert(aDiff > 1e-12);
      sum -= std::log(aDiff);
      if (diff < 0) s *= -1;
    }
  }

  logSum = sum;
  sign = s;
}

}  // namespace

/**
 * The rows are independent, so the weights do not depend on the number of threads. No parallel
 * region below the gate or inside a caller's region (even a region of one thread costs about 1 us).
 */
std::vector<double> barycentricFormulaWeights(const std::span<const double> nodes) {
  assert(nodes.size() >= 2);

  const size_t nNodes = nodes.size();
  std::vector<double> logSums(nNodes);
  std::vector<int> signs(nNodes);

  if (nNodes >= constants::barycentric_weight_cache::MIN_NODES_FOR_CONCURRENCY &&
      !omp_in_parallel()) {
#pragma omp parallel for schedule(static)
    for (size_t i = 0; i < nNodes; i++) computeRow(nodes, i, logSums[i], signs[i]);
  } else {
    for (size_t i = 0; i < nNodes; i++) computeRow(nodes, i, logSums[i], signs[i]);
  }

  const double maxLogSum = *std::max_element(logSums.begin(), logSums.end());
  std::vector<double> weights(nNodes);

  for (size_t i = 0; i < nNodes; i++) {
    weights[i] = signs[i] * std::exp(logSums[i] - maxLogSum);
  }

  return weights;
}

}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
