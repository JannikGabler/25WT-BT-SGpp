// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <cassert>
#include <cstddef>
#include <optional>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/node_families/node_family_base.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/default_methods/barycentric_formula.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/interpolation_method.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <stdexcept>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace {

/// Nodes of two sets closer than this are the same node: far above the round-off of nodes in [0, 1]
/// (a few 1e-16), far below the distance of neighbours (second-type Chebyshev nodes: 1.7e-12 for
/// 2^21 - 1 inner nodes).
constexpr double SAME_NODE_TOLERANCE = 4e-15;

}  // namespace

base::DataVector NodeFamilyBase::genInnerNodes(const GPCntType nNodes) const {
  base::DataVector result(nNodes);
  genInnerNodes(std::span<double>(result));
  return result;
}

base::DataVector NodeFamilyBase::genNodes(const GPCntType nNodes,
                                          const bool includeBoundary) const {
  if (!includeBoundary) return genInnerNodes(nNodes);
  if (nNodes == 1) return base::DataVector{0.5};

  base::DataVector result(nNodes);
  if (nNodes >= 2) {
    genInnerNodes(std::span<double>(result).subspan(1, nNodes - 2));
    result.front() = 0.0;
    result.back() = 1.0;
  }
  return result;
}

/// Both sets are ascending: one pass over the finer set.
std::optional<std::vector<GPCntType>> NodeFamilyBase::positionsInFinerSet(
    const GPCntType nInnerNodes, const GPCntType nInnerNodesOfFinerSet) const {
  if (nInnerNodes > nInnerNodesOfFinerSet) return std::nullopt;

  const base::DataVector nodes = genInnerNodes(nInnerNodes);
  const base::DataVector finerNodes = genInnerNodes(nInnerNodesOfFinerSet);
  std::vector<GPCntType> positions;
  positions.reserve(nInnerNodes);

  GPCntType k = 0;
  for (const double node : nodes) {
    while (k < nInnerNodesOfFinerSet && finerNodes[k] < node - SAME_NODE_TOLERANCE) k++;
    if (k == nInnerNodesOfFinerSet || !(finerNodes[k] <= node + SAME_NODE_TOLERANCE)) {
      return std::nullopt;
    }
    positions.push_back(k++);
  }
  return positions;
}

/// The positions are ascending, so the delta nodes are the gaps between them.
void NodeFamilyBase::genDeltaNodes(const GPCntType nInnerNodes,
                                   const GPCntType nInnerNodesOfCoarserSet,
                                   const std::span<double> out) const {
  const std::optional<std::vector<GPCntType>> positions =
      positionsInFinerSet(nInnerNodesOfCoarserSet, nInnerNodes);
  if (!positions) {
    throw std::invalid_argument("The node sets are not nested.");
  }
  assert(out.size() == nInnerNodes - nInnerNodesOfCoarserSet);

  const base::DataVector nodes = genInnerNodes(nInnerNodes);
  size_t writeIdx = 0;
  auto nextCoarser = positions->begin();
  for (GPCntType i = 0; i < nInnerNodes; i++) {
    if (nextCoarser != positions->end() && *nextCoarser == i) {
      ++nextCoarser;
    } else {
      out[writeIdx++] = nodes[i];
    }
  }
  assert(writeIdx == out.size());
}

base::DataVector NodeFamilyBase::genDeltaNodes(const GPCntType nInnerNodes,
                                               const GPCntType nInnerNodesOfCoarserSet) const {
  if (nInnerNodesOfCoarserSet > nInnerNodes) {
    throw std::invalid_argument("The coarser node set has more nodes than the node set.");
  }

  base::DataVector result(nInnerNodes - nInnerNodesOfCoarserSet);
  genDeltaNodes(nInnerNodes, nInnerNodesOfCoarserSet, std::span<double>(result));
  return result;
}

InterpolationMethod NodeFamilyBase::getInterpolationMethod() const {
  return global_interpolation::BarycentricFormula();
}

size_t NodeFamilyBase::getSuggestedNodeCacheKeepThreshold() const { return 0; }

}  // namespace combigrid
}  // namespace sgpp
