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

/// Number of delta nodes of the pair (@p nInnerNodes, @p nInnerNodesOfCoarserSet).
GPCntType nDeltaNodes(const GPCntType nInnerNodes, const GPCntType nInnerNodesOfCoarserSet) {
  if (nInnerNodesOfCoarserSet > nInnerNodes) {
    throw std::invalid_argument("The coarser node set has more nodes than the node set.");
  }
  return nInnerNodes - nInnerNodesOfCoarserSet;
}

}  // namespace

/**************
Regular nodes
**************/

void NodeFamilyBase::genNodes(const GPCntType nNodes, const std::span<double> out,
                              const bool includeBoundary) const {
  assert(out.size() == nNodes);

  if (includeBoundary) {
    genNodesWithBoundary(nNodes, out);
  } else {
    genInnerNodes(out);
  }
}

base::DataVector NodeFamilyBase::genNodes(const GPCntType nNodes,
                                          const bool includeBoundary) const {
  base::DataVector result(nNodes);
  genNodes(nNodes, std::span<double>(result), includeBoundary);
  return result;
}

void NodeFamilyBase::genNodesWithBoundary(const GPCntType nNodes,
                                          const std::span<double> out) const {
  assert(out.size() == nNodes);

  if (nNodes == 1) {
    out[0] = 0.5;
  } else if (nNodes >= 2) {
    genInnerNodes(out.subspan(1, nNodes - 2));
    out[0] = 0.0;
    out[nNodes - 1] = 1.0;
  }
}

base::DataVector NodeFamilyBase::genNodesWithBoundary(const GPCntType nNodes) const {
  base::DataVector result(nNodes);
  genNodesWithBoundary(nNodes, std::span<double>(result));
  return result;
}

base::DataVector NodeFamilyBase::genInnerNodes(const GPCntType nNodes) const {
  base::DataVector result(nNodes);
  genInnerNodes(std::span<double>(result));
  return result;
}

/**************
Nested node sets
**************/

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

void NodeFamilyBase::genDeltaNodes(const GPCntType nInnerNodes,
                                   const GPCntType nInnerNodesOfCoarserSet,
                                   const std::span<double> out, const bool includeBoundary) const {
  if (includeBoundary) {
    genDeltaNodesWithBoundary(nInnerNodes, nInnerNodesOfCoarserSet, out);
  } else {
    assert(out.size() == nDeltaNodes(nInnerNodes, nInnerNodesOfCoarserSet));
    genDeltaNodes(nInnerNodes, nInnerNodesOfCoarserSet, out);
  }
}

base::DataVector NodeFamilyBase::genDeltaNodes(const GPCntType nInnerNodes,
                                               const GPCntType nInnerNodesOfCoarserSet,
                                               const bool includeBoundary) const {
  base::DataVector result(nDeltaNodes(nInnerNodes, nInnerNodesOfCoarserSet) +
                          (includeBoundary ? 2 : 0));
  genDeltaNodes(nInnerNodes, nInnerNodesOfCoarserSet, std::span<double>(result), includeBoundary);
  return result;
}

void NodeFamilyBase::genDeltaNodesWithBoundary(const GPCntType nInnerNodes,
                                               const GPCntType nInnerNodesOfCoarserSet,
                                               const std::span<double> out) const {
  const GPCntType nDelta = nDeltaNodes(nInnerNodes, nInnerNodesOfCoarserSet);
  assert(out.size() == static_cast<size_t>(nDelta) + 2);

  genDeltaNodes(nInnerNodes, nInnerNodesOfCoarserSet, out.subspan(1, nDelta));
  out[0] = 0.0;
  out[nDelta + 1] = 1.0;
}

base::DataVector NodeFamilyBase::genDeltaNodesWithBoundary(
    const GPCntType nInnerNodes, const GPCntType nInnerNodesOfCoarserSet) const {
  base::DataVector result(static_cast<size_t>(nDeltaNodes(nInnerNodes, nInnerNodesOfCoarserSet)) +
                          2);
  genDeltaNodesWithBoundary(nInnerNodes, nInnerNodesOfCoarserSet, std::span<double>(result));
  return result;
}

base::DataVector NodeFamilyBase::genDeltaNodes(const GPCntType nInnerNodes,
                                               const GPCntType nInnerNodesOfCoarserSet) const {
  base::DataVector result(nDeltaNodes(nInnerNodes, nInnerNodesOfCoarserSet));
  genDeltaNodes(nInnerNodes, nInnerNodesOfCoarserSet, std::span<double>(result));
  return result;
}

/**************
Getters
**************/

InterpolationMethod NodeFamilyBase::getInterpolationMethod() const {
  static const InterpolationMethod method = global_interpolation::BarycentricFormula();
  return method;
}

size_t NodeFamilyBase::getSuggestedNodeCacheKeepThreshold() const { return 0; }

}  // namespace combigrid
}  // namespace sgpp
