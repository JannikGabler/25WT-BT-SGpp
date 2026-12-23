// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file weight_test_tools.hpp
 * @brief Test helpers: the quadrature weights and the interpolation weights / basis values of the
 * rules and methods of a node family for a node set given by its node count, as the operators use
 * them.
 */
#pragma once

#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/node_families/node_set.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <vector>

namespace weight_test_tools {

/// The node set of @p nNodes nodes (including the boundary nodes if @p includeBoundary).
inline sgpp::combigrid::NodeSet nodeSetOf(const sgpp::combigrid::NodeFamily& family,
                                          const sgpp::combigrid::GPCntType nNodes,
                                          const bool includeBoundary) {
  return sgpp::combigrid::NodeSet(family, nNodes - (includeBoundary ? 2 : 0), includeBoundary);
}

/// The weights of the quadrature rule of @p family for @p nNodes nodes.
inline sgpp::base::DataVector quadWeights(const sgpp::combigrid::NodeFamily& family,
                                          const sgpp::combigrid::GPCntType nNodes,
                                          const bool includeBoundary) {
  sgpp::base::DataVector weights(nNodes);
  family->getQuadRule()->genWeights(nodeSetOf(family, nNodes, includeBoundary),
                                    std::span<double>(weights));
  return weights;
}

/// The weights of the interpolation method of @p family for @p nNodes nodes.
inline std::vector<double> interpWeights(const sgpp::combigrid::NodeFamily& family,
                                         const sgpp::combigrid::GPCntType nNodes,
                                         const bool includeBoundary) {
  std::vector<double> weights(nNodes);
  family->getInterpolationMethod()->genWeights(nodeSetOf(family, nNodes, includeBoundary), weights);
  return weights;
}

/// The basis values at @p x of the interpolation method of @p family on its @p nNodes nodes
/// @p nodes.
inline std::vector<double> basisValues(const sgpp::combigrid::NodeFamily& family,
                                       const bool includeBoundary, const double x,
                                       const std::span<const double> nodes) {
  const auto nNodes = static_cast<sgpp::combigrid::GPCntType>(nodes.size());
  const std::vector<double> weights = interpWeights(family, nNodes, includeBoundary);
  std::vector<double> out(nNodes);
  family->getInterpolationMethod()->basisValues(x, nodes, weights, out);
  return out;
}

}  // namespace weight_test_tools
