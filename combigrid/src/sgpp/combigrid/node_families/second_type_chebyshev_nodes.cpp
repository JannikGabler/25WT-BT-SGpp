// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <cassert>
#include <cmath>
#include <optional>
#include <sgpp/combigrid/node_families/node_family_base.hpp>
#include <sgpp/combigrid/node_families/second_type_chebyshev_nodes.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/default_methods/second_type_chebyshev_barycentric_formula.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/interpolation_method.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/default_rules/second_type_chebyshev_quadrature_rule.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/quadrature_rule.hpp>
#include <sgpp/combigrid/tools/node_families/uniform_index_nesting.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <stdexcept>
#include <typeinfo>
#include <vector>

namespace sgpp {
namespace combigrid {

/**************
Node generation
**************/

void SecondTypeChebyshevNodes::genInnerNodes(const std::span<double> out) const {
  const size_t nNodes = out.size();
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
 * EquidistantNodes::genDeltaNodes; the nodes are computed exactly as in
 * genInnerNodes (bitwise the same values).
 */
void SecondTypeChebyshevNodes::genDeltaNodes(const GPCntType nInnerNodes,
                                             const GPCntType nInnerNodesOfCoarserSet,
                                             const std::span<double> out) const {
  if (!tools::uniform_index_nesting::isNested(nInnerNodesOfCoarserSet, nInnerNodes)) {
    throw std::invalid_argument("The node sets are not nested.");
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

std::optional<std::vector<GPCntType>> SecondTypeChebyshevNodes::positionsInFinerSet(
    const GPCntType nInnerNodes, const GPCntType nInnerNodesOfFinerSet) const {
  return tools::uniform_index_nesting::positionsInFinerSet(nInnerNodes, nInnerNodesOfFinerSet);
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
