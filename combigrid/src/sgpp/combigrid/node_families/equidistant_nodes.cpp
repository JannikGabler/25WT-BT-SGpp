// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <cassert>
#include <optional>
#include <sgpp/combigrid/node_families/equidistant_nodes.hpp>
#include <sgpp/combigrid/node_families/node_family_base.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/default_rules/equidistant_quadrature_rule.hpp>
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

void EquidistantNodes::genInnerNodes(const std::span<double> out) const {
  const GPCntType nNodes = static_cast<GPCntType>(out.size());
  const double factor = 1.0 / static_cast<double>(nNodes + 1);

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
 * growth).
 * The nodes are computed exactly as in genInnerNodes (bitwise the same values).
 */
void EquidistantNodes::genDeltaNodes(const GPCntType nInnerNodes,
                                     const GPCntType nInnerNodesOfCoarserSet,
                                     const std::span<double> out) const {
  if (!tools::uniform_index_nesting::isNested(nInnerNodesOfCoarserSet, nInnerNodes)) {
    throw std::invalid_argument("The node sets are not nested.");
  }
  assert(out.size() == nInnerNodes - nInnerNodesOfCoarserSet);

  const GPCntType ratio = (nInnerNodes + 1) / (nInnerNodesOfCoarserSet + 1);
  const double factor = 1.0 / static_cast<double>(nInnerNodes + 1);
  const size_t stride = ratio - 1;  // Delta nodes per block

  // 32-bit node numbers, 64-bit output indices (as in genInnerNodes)
  for (GPCntType offset = 1; offset < ratio; offset++) {
    for (GPCntType block = 0; block <= nInnerNodesOfCoarserSet; block++) {
      out[block * stride + offset - 1] = static_cast<double>(block * ratio + offset) * factor;
    }
  }
}

std::optional<std::vector<GPCntType>> EquidistantNodes::positionsInFinerSet(
    const GPCntType nInnerNodes, const GPCntType nInnerNodesOfFinerSet) const {
  return tools::uniform_index_nesting::positionsInFinerSet(nInnerNodes, nInnerNodesOfFinerSet);
}

/******
Getters
******/

QuadRule EquidistantNodes::getQuadRule() const {
  static const QuadRule rule = quadrature_rules::EquidistantQuadRule();
  return rule;
}

/********
Operators
********/

/// An object of a class derived from this one may have other nodes: it equals only itself.
bool EquidistantNodes::operator==(const NodeFamilyBase& other) const {
  if (typeid(*this) != typeid(EquidistantNodes)) return this == &other;
  return typeid(other) == typeid(EquidistantNodes);
}

}  // namespace combigrid
}  // namespace sgpp
