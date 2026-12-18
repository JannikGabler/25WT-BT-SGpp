// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/interpolation_method.hpp>
#include <sgpp/combigrid/tools/comparison/nearly_equal.hpp>
#include <span>
#include <vector>

namespace sgpp {
namespace combigrid {

void InterpolationMethod::interpolate(const double pos, const std::span<const double> nodes,
                                      const std::span<const double> values, const size_t nOutputs,
                                      const std::span<double> out) const {
  assert(values.size() == nodes.size() * nOutputs);
  assert(out.size() == nOutputs);

  const size_t nNodes = nodes.size();
  // The values of one output are strided (node-major layout): gather them for the scalar formula
  std::vector<double> outputValues(nNodes);

  for (size_t k = 0; k < nOutputs; k++) {
    for (size_t i = 0; i < nNodes; i++) {
      outputValues[i] = values[i * nOutputs + k];
    }
    out[k] = interpolate(pos, nodes, outputValues);
  }
}

void InterpolationMethod::basisValues(const double pos, const std::span<const double> nodes,
                                      const std::span<double> out) const {
  assert(out.size() == nodes.size());

  std::vector<double> unitVector(nodes.size(), 0.0);

  for (size_t i = 0; i < nodes.size(); i++) {
    unitVector[i] = 1.0;
    out[i] = interpolate(pos, nodes, unitVector);
    unitVector[i] = 0.0;
  }
}

bool InterpolationMethod::hasTrivialResult(const double pos, const std::span<const double> nodes,
                                           const std::span<const double> values,
                                           double& out) const {
  const size_t nNodes = nodes.size();

  if (nNodes == 0) {
    out = 0;
    return true;
  } else if (nNodes == 1) {
    out = values[0];
    return true;
  } else if (nNodes == 2) {
    out = (values[1] - values[0]) / (nodes[1] - nodes[0]) * (pos - nodes[0]) + values[0];
    return true;
  }

  for (size_t i = 0; i < nNodes; i++) {
    if (tools::nearlyEqual(pos, nodes[i])) {
      out = values[i];
      return true;
    }
  }

  return false;
}

bool InterpolationMethod::hasTrivialResult(const double pos, const std::span<const double> nodes,
                                           const std::span<const double> values,
                                           const size_t nOutputs,
                                           const std::span<double> out) const {
  assert(out.size() == nOutputs);
  const size_t nNodes = nodes.size();

  if (nNodes == 0) {
    std::fill(out.begin(), out.end(), 0.0);
    return true;
  } else if (nNodes == 1) {
    std::copy_n(values.data(), nOutputs, out.data());
    return true;
  } else if (nNodes == 2) {
    for (size_t k = 0; k < nOutputs; k++) {
      out[k] =
          (values[nOutputs + k] - values[k]) / (nodes[1] - nodes[0]) * (pos - nodes[0]) + values[k];
    }
    return true;
  }

  for (size_t i = 0; i < nNodes; i++) {
    if (tools::nearlyEqual(pos, nodes[i])) {
      std::copy_n(values.data() + i * nOutputs, nOutputs, out.data());
      return true;
    }
  }

  return false;
}

bool InterpolationMethod::hasTrivialBasisValues(const double pos,
                                                const std::span<const double> nodes,
                                                const std::span<double> out) const {
  assert(out.size() == nodes.size());
  const size_t nNodes = nodes.size();

  if (nNodes == 0) {
    return true;
  } else if (nNodes == 1) {
    out[0] = 1.0;
    return true;
  } else if (nNodes == 2) {
    const double t = (pos - nodes[0]) / (nodes[1] - nodes[0]);
    out[0] = 1.0 - t;
    out[1] = t;
    return true;
  }

  for (size_t i = 0; i < nNodes; i++) {
    if (tools::nearlyEqual(pos, nodes[i])) {
      std::fill(out.begin(), out.end(), 0.0);
      out[i] = 1.0;
      return true;
    }
  }

  return false;
}

}  // namespace combigrid
}  // namespace sgpp
