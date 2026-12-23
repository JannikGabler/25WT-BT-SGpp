// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <cassert>
#include <cmath>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/functions/level_to_grid_point_count_functions/level_to_grid_point_count_functions.hpp>
#include <sgpp/combigrid/node_families/node_family_base.hpp>
#include <sgpp/combigrid/node_families/second_type_chebyshev_nodes.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/default_methods/second_type_chebyshev_barycentric_formula.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/interpolation_method.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/default_rules/second_type_chebyshev_quadrature_rule.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/quadrature_rule.hpp>
#include <sgpp/combigrid/tools/node_families/equidistant_nodes_utilities.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <stdexcept>
#include <typeinfo>

using sgpp::combigrid::tools::equidistant_nodes::mapNodeIdxBetweenLvlsForDoublingLvl2GPCntFunction;
using sgpp::combigrid::tools::equidistant_nodes::
    mapNodeIdxFromDeltaTGLvlToRegularLvlForDoublingLvl2GPCntFunction;

namespace sgpp {
namespace combigrid {

/**************
Node generation
**************/

void SecondTypeChebyshevNodes::genNodesWithoutBoundary(const GPCntType nNodes,
                                                       const std::span<double> out) const {
  assert(out.size() == nNodes);

  const double f1 = M_PI / static_cast<double>(nNodes + 1);

  for (size_t i = 1; i <= nNodes; i++) {  // 64-bit indices: no zero extension per store
    const double f2 = static_cast<double>(nNodes - i + 1);  // Reverse order
    const double nonTransformedNode = std::cos(f1 * f2);
    out[i - 1] = nonTransformedNode / 2 + 0.5;
  }
}

/**
 * The i-th inner node (1-based) of the set of n is (cos(pi (n + 1 - i) / (n + 1)) + 1) / 2; it is
 * a node of the coarser set iff n + 1 - i, equivalently i, is a multiple of
 * r = (n + 1) / (m + 1): m + 1 blocks of r - 1 delta nodes, visited position by position as in
 * EquidistantNodes::genDeltaNodesWithoutBoundary; the nodes are computed exactly as in
 * genNodesWithoutBoundary (bitwise the same values).
 */
void SecondTypeChebyshevNodes::genDeltaNodesWithoutBoundary(const GPCntType nInnerNodes,
                                                            const GPCntType nInnerNodesOfCoarserSet,
                                                            const std::span<double> out) const {
  if (nInnerNodesOfCoarserSet > nInnerNodes ||
      (nInnerNodes + 1) % (nInnerNodesOfCoarserSet + 1) != 0) {
    throw std::invalid_argument(
        "SecondTypeChebyshevNodes::genDeltaNodesWithoutBoundary: the node sets are not nested.");
  }
  assert(out.size() == nInnerNodes - nInnerNodesOfCoarserSet);

  const size_t ratio = (static_cast<size_t>(nInnerNodes) + 1) / (nInnerNodesOfCoarserSet + 1);
  const double f1 = M_PI / static_cast<double>(nInnerNodes + 1);
  const size_t stride = ratio - 1;  // Delta nodes per block

  for (size_t offset = 1; offset < ratio; offset++) {
    for (size_t block = 0; block <= nInnerNodesOfCoarserSet; block++) {
      const size_t i = block * ratio + offset;
      const double f2 = static_cast<double>(nInnerNodes - i + 1);  // Reverse order
      const double nonTransformedNode = std::cos(f1 * f2);
      out[block * stride + offset - 1] = nonTransformedNode / 2 + 0.5;
    }
  }
}

/******
Getters
******/

QuadRule SecondTypeChebyshevNodes::getQuadRule() const {
  static const QuadRule rule = quadrature_rules::SecondTypeChebyshevQuadRule();
  return rule;
}

InterpolationMethod SecondTypeChebyshevNodes::getInterpolationMethod() const {
  static const InterpolationMethod method =
      global_interpolation::SecondTypeChebyshevBarycentricFormula();
  return method;
}

bool SecondTypeChebyshevNodes::isNested(const Lvl2GPCntFunc lvl2GPCntFunc) const {
  if (lvl2GPCntFunc == linearLvl2GPCntFunction) {
    return false;
  } else if (lvl2GPCntFunc == doublingLvl2GPCntFunction) {
    return true;
  } else {
    throw base::not_implemented_exception(
        "SecondTypeChebyshevNodes::isNested: Unknown level-to-grid-point-count function.");
  }
}

/********
Utilities
********/

NodeIdxLvlMapFunc SecondTypeChebyshevNodes::getNodeIdxMapBetweenLvls(
    const Lvl2GPCntFunc lvl2GPCntFunc) const {
  if (lvl2GPCntFunc == doublingLvl2GPCntFunction) [[likely]] {
    // Intentionally returns the same as EquidistantNodes
    return mapNodeIdxBetweenLvlsForDoublingLvl2GPCntFunction;
  } else {
    if (isNested(lvl2GPCntFunc)) {
      throw base::not_implemented_exception(
          "SecondTypeChebyshevNodes::getNodeIdxMapBetweenLvls: Unknown "
          "level-to-grid-point-count function.");
    } else {
      throw std::invalid_argument(
          "SecondTypeChebyshevNodes::getNodeIdxMapBetweenLvls: Chebyshev nodes of the second "
          "type are not nested w.r.t. the provided level-to-grid-point-count function.");
    }
  }
}

NodeIdxLvlMapFunc SecondTypeChebyshevNodes::getNodeIdxMapFromDeltaTGLvlToRegularLvl(
    const Lvl2GPCntFunc lvl2GPCntFunc) const {
  if (lvl2GPCntFunc == doublingLvl2GPCntFunction) [[likely]] {
    // Intentionally returns the same as EquidistantNodes
    return mapNodeIdxFromDeltaTGLvlToRegularLvlForDoublingLvl2GPCntFunction;
  } else {
    if (isNested(lvl2GPCntFunc)) {
      throw base::not_implemented_exception(
          "SecondTypeChebyshevNodes::getNodeIdxMapFromDeltaTGLvlToRegularLvl: Unknown "
          "level-to-grid-point-count function.");
    } else {
      throw std::invalid_argument(
          "SecondTypeChebyshevNodes::getNodeIdxMapFromDeltaTGLvlToRegularLvl: Chebyshev "
          "nodes of the second type are not nested w.r.t. the provided level-to-grid-point-count "
          "function.");
    }
  }
}

/********
Operators
********/

/// An object of a class derived from this one may have other nodes: it equals only itself.
bool SecondTypeChebyshevNodes::operator==(const NodeFamilyBase& other) const {
  if (typeid(*this) != typeid(SecondTypeChebyshevNodes)) return this == &other;
  return typeid(other) == typeid(SecondTypeChebyshevNodes);
}

}  // namespace combigrid
}  // namespace sgpp
