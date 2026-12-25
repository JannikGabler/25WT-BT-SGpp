// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <sgpp/combigrid/functions/norms/default_norms.hpp>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace {

// The largest value; NaN if one is NaN (std::max would drop it); 0 for no values.
double maxOf(const std::span<const double> values) {
  double result = 0.0;

  for (size_t k = 0; k < values.size() && !std::isnan(result); k++) {
    const double absValue = std::abs(values[k]);

    if (!(absValue <= result)) {
      result = absValue;  // larger or NaN
    }
  }

  return result;
}

double sumOf(const std::span<const double> values) {
  double result = 0.0;

  for (size_t k = 0; k < values.size(); k++) {
    result += std::abs(values[k]);
  }

  return result;
}

// Scaled by the largest value s: s * sqrt(sum (e_k / s)^2), exactly s for one value.
double euclideanOf(const std::span<const double> values) {
  const double scale = maxOf(values);
  if (scale == 0.0 || !std::isfinite(scale)) return scale;

  double sum = 0.0;
  for (const double value : values) {
    const double t = value / scale;
    sum += t * t;
  }

  return scale * std::sqrt(sum);
}

}  // namespace

VectorNorm maxNorm() { return maxOf; }

VectorNorm sumNorm() { return sumOf; }

VectorNorm euclideanNorm() { return euclideanOf; }

/// Outputs with weight 0 are skipped (0 * inf would be NaN).
VectorNorm weightedMaxNorm(std::vector<double> weights) {
  if (weights.empty()) {
    throw std::invalid_argument("No weights.");
  }

  for (const double weight : weights) {
    if (!(weight >= 0.0) || !std::isfinite(weight)) {
      throw std::invalid_argument("Weights must be finite and >= 0.");
    }
  }

  return [weights = std::move(weights)](const std::span<const double> values) {
    if (values.size() != weights.size()) {
      throw std::invalid_argument("One weight per value needed.");
    }

    double result = 0.0;
    for (size_t k = 0; k < values.size() && !std::isnan(result); k++) {
      const double absValue = std::abs(values[k]);

      if (weights[k] > 0.0 && !(weights[k] * absValue <= result)) {
        result = weights[k] * absValue;  // larger or NaN
      }
    }

    return result;
  };
}

// The reciprocals as weights; 1 / 0 = inf is replaced as documented.
VectorNorm relativeMaxNorm(std::vector<double> magnitudes) {
  double largest = 0.0;
  for (double& magnitude : magnitudes) {
    if (!std::isfinite(magnitude)) {
      throw std::invalid_argument("Magnitudes must be finite.");
    }
    magnitude = std::abs(magnitude);
    largest = std::max(largest, magnitude);
  }

  const auto reciprocalOr = [](const double magnitude, const double otherwise) {
    const double reciprocal = 1.0 / magnitude;
    return std::isfinite(reciprocal) ? reciprocal : otherwise;
  };
  const double weightOfZero = reciprocalOr(largest, 1.0);

  for (double& magnitude : magnitudes) {
    magnitude = reciprocalOr(magnitude, weightOfZero);
  }

  return weightedMaxNorm(std::move(magnitudes));
}

}  // namespace combigrid
}  // namespace sgpp
