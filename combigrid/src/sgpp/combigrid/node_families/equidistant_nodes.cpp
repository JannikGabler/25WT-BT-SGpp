// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <cassert>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/base/exception/not_implemented_exception.hpp>
#include <sgpp/combigrid/functions/level_to_grid_point_count_functions/level_to_grid_point_count_functions.hpp>
#include <sgpp/combigrid/node_families/equidistant_nodes.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/getters/barycentric_formula_getter.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/getters/simpson_quadrature_rule_getter.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/getters/trapezoidal_quadrature_rule_getter.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/quadrature_rule.hpp>
#include <sgpp/combigrid/tools/node_families/equidistant_nodes_utilities.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <stdexcept>

using sgpp::combigrid::tools::equidistant_nodes::mapNodeIdxBetweenLvlsForDoublingLvl2GPCntFunction;
using sgpp::combigrid::tools::equidistant_nodes::
    mapNodeIdxFromDeltaTGLvlToRegularLvlForDoublingLvl2GPCntFunction;

namespace sgpp {
namespace combigrid {

namespace node_families {

/**************
Node generation
**************/

void EquidistantNodes::genNodesWithoutBoundary(const GPCntType nNodes,
                                               const std::span<double> out) const {
  assert(out.size() == nNodes);

  const double factor = 1.0 / static_cast<double>(nNodes + 1);

  // 32-bit node numbers (AVX2 converts them to double in vector registers, 64-bit integers not)
  // and a 64-bit output index (no zero extension per store)
  size_t k = 0;
  for (GPCntType i = 1; i <= nNodes; i++) {
    out[k++] = static_cast<double>(i) * factor;
  }
}

/**
 * The inner nodes of the set of n are j / (n + 1), j = 1, ..., n; those of the coarser set are the
 * ones whose j is a multiple of r = (n + 1) / (m + 1), so the delta nodes form m + 1 blocks of
 * r - 1 consecutive indices. The outer loop runs over the position within a block, the inner one
 * over the blocks (no division per node; contiguous and vectorizable for r = 2, e.g. the doubling
 * growth: block-major order cost 15 % on the generation of a d = 3, level 16 deltas sparse grid).
 * The nodes are computed exactly as in genNodesWithoutBoundary (bitwise the same values).
 */
void EquidistantNodes::genDeltaNodesWithoutBoundary(const GPCntType nInnerNodes,
                                                    const GPCntType nInnerNodesOfCoarserSet,
                                                    const std::span<double> out) const {
  if (nInnerNodesOfCoarserSet > nInnerNodes ||
      (nInnerNodes + 1) % (nInnerNodesOfCoarserSet + 1) != 0) {
    throw std::invalid_argument(
        "EquidistantNodes::genDeltaNodesWithoutBoundary: the node sets are not nested.");
  }
  assert(out.size() == nInnerNodes - nInnerNodesOfCoarserSet);

  const GPCntType ratio = (nInnerNodes + 1) / (nInnerNodesOfCoarserSet + 1);
  const double factor = 1.0 / static_cast<double>(nInnerNodes + 1);
  const size_t stride = ratio - 1;  // Delta nodes per block

  // 32-bit node numbers, 64-bit output indices (as in genNodesWithoutBoundary)
  for (GPCntType offset = 1; offset < ratio; offset++) {
    for (GPCntType block = 0; block <= nInnerNodesOfCoarserSet; block++) {
      out[block * stride + offset - 1] = static_cast<double>(block * ratio + offset) * factor;
    }
  }
}

/******
Getters
******/

// TODO: includeBoundary is currently ignored
QuadRule* EquidistantNodes::getQuadRule(const GPCntType nNodes, bool includeBoundary) const {
  if (nNodes & 1) {  // nNodes is odd
    return getSimpsonQuadRule();
  } else {  // nNodes is even
    return getTrapezoidalQuadRule();
  }
}

InterpolationMethod* EquidistantNodes::getInterpolationMethod(const GPCntType nNodes) const {
  return getBarycentricFormula();
}

bool EquidistantNodes::isNested(const Lvl2GPCntFunc lvl2GPCntFunc) const {
  if (lvl2GPCntFunc == linearLvl2GPCntFunction) {
    return false;
  } else if (lvl2GPCntFunc == doublingLvl2GPCntFunction) {
    return true;
  } else [[unlikely]] {
    throw base::not_implemented_exception(
        "EquidistantNodes::isNested: Unknown Lvl2GPCntFunc function.");
  }
}

/********
Utilities
********/

NodeIdxLvlMapFunc EquidistantNodes::getNodeIdxMapBetweenLvls(
    const Lvl2GPCntFunc lvl2GPCntFunc) const {
  if (lvl2GPCntFunc == doublingLvl2GPCntFunction) [[likely]] {
    return mapNodeIdxBetweenLvlsForDoublingLvl2GPCntFunction;
  } else {
    if (isNested(lvl2GPCntFunc)) {
      throw base::not_implemented_exception(
          "EquidistantNodes::getNodeIdxMapBetweenLvls: Unknown level-to-grid-point-count "
          "function.");
    } else {
      throw std::invalid_argument(
          "EquidistantNodes::getNodeIdxMapBetweenLvls: Equidistant nodes are not nested "
          "w.r.t. the provided level-to-grid-point-count function.");
    }
  }
}

NodeIdxLvlMapFunc EquidistantNodes::getNodeIdxMapFromDeltaTGLvlToRegularLvl(
    const Lvl2GPCntFunc lvl2GPCntFunc) const {
  if (lvl2GPCntFunc == doublingLvl2GPCntFunction) [[likely]] {
    return mapNodeIdxFromDeltaTGLvlToRegularLvlForDoublingLvl2GPCntFunction;
  } else {
    if (isNested(lvl2GPCntFunc)) {
      throw base::not_implemented_exception(
          "EquidistantNodes::getNodeIdxMapFromDeltaTGLvlToRegularLvl: Unknown "
          "level-to-grid-point-count function.");
    } else {
      throw std::invalid_argument(
          "EquidistantNodes::getNodeIdxMapFromDeltaTGLvlToRegularLvl: Equidistant nodes are "
          "not nested w.r.t. the provided level-to-grid-point-count function.");
    }
  }
}

/********
Operators
********/

bool EquidistantNodes::operator==(const NodeFamily& other) const {
  return typeid(*this) == typeid(other);
}

}  // namespace node_families

}  // namespace combigrid
}  // namespace sgpp
