// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <cassert>
#include <cmath>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/base/exception/not_implemented_exception.hpp>
#include <sgpp/combigrid/functions/level_to_grid_point_count_functions/level_to_grid_point_count_functions.hpp>
#include <sgpp/combigrid/node_families/first_type_chebyshev_nodes.hpp>
#include <sgpp/combigrid/node_families/node_family_base.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/default_methods/first_type_chebyshev_barycentric_formula.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/interpolation_method.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/default_rules/first_type_chebyshev_quadrature_rule.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/quadrature_rule.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <stdexcept>
#include <typeinfo>

namespace sgpp {
namespace combigrid {

/**************
Node generation
**************/

void FirstTypeChebyshevNodes::genNodesWithoutBoundary(const GPCntType nNodes,
                                                      const std::span<double> out) const {
  assert(out.size() == nNodes);

  const double f1 = M_PI / (2 * static_cast<double>(nNodes));

  for (size_t i = 0; i < nNodes; i++) {  // 64-bit indices: no zero extension per store
    const double f2 = 2 * static_cast<double>(nNodes - 1 - i) + 1;  // Reverse order
    const double nonTransformedNode = std::cos(f1 * f2);
    out[i] = nonTransformedNode / 2 + 0.5;
  }
}

void FirstTypeChebyshevNodes::genDeltaNodesWithoutBoundary(const GPCntType nInnerNodes,
                                                           const GPCntType nInnerNodesOfCoarserSet,
                                                           const std::span<double> out) const {
  if (nInnerNodesOfCoarserSet == 0) {
    genNodesWithoutBoundary(nInnerNodes, out);
  } else if (nInnerNodesOfCoarserSet != nInnerNodes) {
    throw std::invalid_argument(
        "FirstTypeChebyshevNodes::genDeltaNodesWithoutBoundary: only the trivially nested pairs "
        "of node sets are supported.");
  }
  assert(out.size() == nInnerNodes - nInnerNodesOfCoarserSet);
}

/******
Getters
******/

QuadRule FirstTypeChebyshevNodes::getQuadRule() const {
  static const QuadRule rule = quadrature_rules::FirstTypeChebyshevQuadRule();
  return rule;
}

InterpolationMethod FirstTypeChebyshevNodes::getInterpolationMethod() const {
  static const InterpolationMethod method =
      global_interpolation::FirstTypeChebyshevBarycentricFormula();
  return method;
}

bool FirstTypeChebyshevNodes::isNested(const Lvl2GPCntFunc lvl2GPCntFunc) const {
  if (lvl2GPCntFunc == linearLvl2GPCntFunction) {
    return false;
  } else if (lvl2GPCntFunc == doublingLvl2GPCntFunction) {
    return false;
  } else {
    throw base::not_implemented_exception(
        "FirstTypeChebyshevNodes::isNested: Unknown level-to-grid-point-count function.");
  }
}

/********
Utilities
********/

NodeIdxLvlMapFunc FirstTypeChebyshevNodes::getNodeIdxMapBetweenLvls(
    const Lvl2GPCntFunc lvl2GPCntFunc) const {
  if (isNested(lvl2GPCntFunc)) {
    throw base::not_implemented_exception("Unknown level-to-grid-point-count function.");
  } else {
    throw std::invalid_argument(
        "Chebyshev nodes of the first type are not nested w.r.t. the provided "
        "level-to-grid-point-count function.");
  }
}

NodeIdxLvlMapFunc FirstTypeChebyshevNodes::getNodeIdxMapFromDeltaTGLvlToRegularLvl(
    const Lvl2GPCntFunc lvl2GPCntFunc) const {
  if (isNested(lvl2GPCntFunc)) {
    throw base::not_implemented_exception("Unknown level-to-grid-point-count function.");
  } else {
    throw std::invalid_argument(
        "Chebyshev nodes of the first type are not nested w.r.t. the provided "
        "level-to-grid-point-count function.");
  }
}

/********
Operators
********/

/// An object of a class derived from this one may have other nodes: it equals only itself.
bool FirstTypeChebyshevNodes::operator==(const NodeFamilyBase& other) const {
  if (typeid(*this) != typeid(FirstTypeChebyshevNodes)) return this == &other;
  return typeid(other) == typeid(FirstTypeChebyshevNodes);
}

}  // namespace combigrid
}  // namespace sgpp
