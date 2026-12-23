// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <cassert>
#include <cstddef>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/node_families/node_family_base.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/default_methods/barycentric_formula.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/interpolation_method.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <stdexcept>

namespace sgpp {
namespace combigrid {

namespace {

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
  if (includeBoundary) {
    genNodesWithBoundary(nNodes, out);
  } else {
    genNodesWithoutBoundary(nNodes, out);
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
    genNodesWithoutBoundary(nNodes - 2, out.subspan(1, nNodes - 2));
    out[0] = 0.0;
    out[nNodes - 1] = 1.0;
  }
}

base::DataVector NodeFamilyBase::genNodesWithBoundary(const GPCntType nNodes) const {
  base::DataVector result(nNodes);
  genNodesWithBoundary(nNodes, std::span<double>(result));
  return result;
}

base::DataVector NodeFamilyBase::genNodesWithoutBoundary(const GPCntType nNodes) const {
  base::DataVector result(nNodes);
  genNodesWithoutBoundary(nNodes, std::span<double>(result));
  return result;
}

/**************
Delta nodes
**************/

void NodeFamilyBase::genDeltaNodes(const GPCntType nInnerNodes,
                                   const GPCntType nInnerNodesOfCoarserSet,
                                   const std::span<double> out, const bool includeBoundary) const {
  if (includeBoundary) {
    genDeltaNodesWithBoundary(nInnerNodes, nInnerNodesOfCoarserSet, out);
  } else {
    assert(out.size() == nDeltaNodes(nInnerNodes, nInnerNodesOfCoarserSet));
    genDeltaNodesWithoutBoundary(nInnerNodes, nInnerNodesOfCoarserSet, out);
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

  genDeltaNodesWithoutBoundary(nInnerNodes, nInnerNodesOfCoarserSet, out.subspan(1, nDelta));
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

base::DataVector NodeFamilyBase::genDeltaNodesWithoutBoundary(
    const GPCntType nInnerNodes, const GPCntType nInnerNodesOfCoarserSet) const {
  base::DataVector result(nDeltaNodes(nInnerNodes, nInnerNodesOfCoarserSet));
  genDeltaNodesWithoutBoundary(nInnerNodes, nInnerNodesOfCoarserSet, std::span<double>(result));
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
