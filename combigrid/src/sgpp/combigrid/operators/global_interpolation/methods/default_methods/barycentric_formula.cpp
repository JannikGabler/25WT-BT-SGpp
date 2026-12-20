// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <cassert>
#include <cstddef>
#include <memory>
#include <sgpp/combigrid/operators/global_interpolation/methods/default_methods/barycentric_formula.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/interpolation_method.hpp>
#include <sgpp/combigrid/tools/comparison/nearly_equal.hpp>
#include <sgpp/combigrid/tools/operators/global_interpolation/interpolation_methods/default_methods/barycentric_formula.hpp>
#include <span>
#include <utility>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace global_interpolation {

BarycentricFormula::BarycentricFormula(std::shared_ptr<const std::vector<double>> weights)
    : weights_(std::move(weights)) {
  assert(weights_ != nullptr);
}

double BarycentricFormula::interpolate(const double pos, const std::span<const double> nodes,
                                       const std::span<const double> values) const {
  assert(nodes.size() == values.size());

  double result;

  if (!hasTrivialResult(pos, nodes, values, result)) {
    result = evaluateFormula(pos, nodes, values);
  }

  return result;
}

void BarycentricFormula::interpolate(const double pos, const std::span<const double> nodes,
                                     const std::span<const double> values, const size_t nOutputs,
                                     const std::span<double> out) const {
  assert(values.size() == nodes.size() * nOutputs);

  if (hasTrivialResult(pos, nodes, values, nOutputs, out)) {
    return;
  }

  // The factors of the nodes once for all outputs, then output by output (the operations of
  // evaluateFormula per output)
  const size_t nNodes = nodes.size();
  std::vector<double> factors(nNodes), computed;
  const std::span<const double> weights = weightsOf(nodes, computed);
  double denominator = 0.0;

  for (size_t i = 0; i < nNodes; i++) {
    factors[i] = weights[i] / (pos - nodes[i]);
    denominator += factors[i];
  }

  for (size_t k = 0; k < nOutputs; k++) {
    double numerator = 0.0;
    for (size_t i = 0; i < nNodes; i++) {
      numerator += factors[i] * values[i * nOutputs + k];
    }
    out[k] = numerator / denominator;
  }
}

void BarycentricFormula::basisValues(const double pos, const std::span<const double> nodes,
                                     const std::span<double> out) const {
  assert(out.size() == nodes.size());

  if (hasTrivialBasisValues(pos, nodes, out)) {
    return;
  }

  const size_t nNodes = nodes.size();
  std::vector<double> computed;
  const std::span<const double> weights = weightsOf(nodes, computed);
  double denominator = 0.0;

  for (size_t i = 0; i < nNodes; i++) {
    out[i] = weights[i] / (pos - nodes[i]);
    denominator += out[i];
  }

  for (size_t i = 0; i < nNodes; i++) {
    out[i] /= denominator;
  }
}

std::span<const double> BarycentricFormula::weightsOf(const std::span<const double> nodes,
                                                      std::vector<double>& computed) const {
  if (weights_ == nullptr) {
    computed = tools::barycentricFormulaWeights(nodes);
    return computed;
  }

  assert(weights_->size() == nodes.size());  // Constructed for another node set otherwise
  return *weights_;
}

double BarycentricFormula::evaluateFormula(const double pos, const std::span<const double> nodes,
                                           const std::span<const double> values) const {
  const size_t nNodes = nodes.size();
  std::vector<double> computed;
  const std::span<const double> weights = weightsOf(nodes, computed);

  double numerator = 0.0;
  double denominator = 0.0;

  for (size_t i = 0; i < nNodes; i++) {
    const double factor = weights[i] / (pos - nodes[i]);

    numerator += factor * values[i];
    denominator += factor;
  }

  return numerator / denominator;
}

}  // namespace global_interpolation

}  // namespace combigrid
}  // namespace sgpp
