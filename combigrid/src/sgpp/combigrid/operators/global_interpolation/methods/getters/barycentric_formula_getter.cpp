// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <memory>
#include <sgpp/combigrid/barycentric_weight_cache/barycentric_weight_cache.hpp>
#include <sgpp/combigrid/barycentric_weight_cache/barycentric_weight_cache_getter.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/default_methods/barycentric_formula.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/getters/barycentric_formula_getter.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/interpolation_method.hpp>
#include <sgpp/combigrid/type_defs.hpp>

namespace sgpp {
namespace combigrid {

InterpolationMethod* getBarycentricFormula() {
  static global_interpolation::BarycentricFormula instance;
  return &instance;
}

/**
 * Up to two nodes the formula needs no weights. From three on, a lookup is cheaper than computing
 * the weights.
 */
std::shared_ptr<const InterpolationMethod> getBarycentricFormula(const NodeFamily& nodeFamily,
                                                                 const GPCntType nNodes,
                                                                 const bool includeBoundary) {
  if (nNodes <= 2) {
    return std::shared_ptr<const InterpolationMethod>(std::shared_ptr<void>(),
                                                      getBarycentricFormula());
  }

  return std::make_shared<const global_interpolation::BarycentricFormula>(
      getGlobalBarycentricWeightCache().getWeights(
          {.nodeFamily = &nodeFamily,
           .nInnerNodes = nNodes - (includeBoundary ? 2 : 0),
           .includeBoundary = includeBoundary}));
}

}  // namespace combigrid
}  // namespace sgpp
