// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <cassert>
#include <cmath>
#include <sgpp/base/datatypes/DataMatrix.hpp>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/grids/tensor_grid.hpp>
#include <sgpp/combigrid/node_storage/node_line.hpp>
#include <sgpp/combigrid/tools/comparison/nearly_equal.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace sgpp {
namespace combigrid {

/**********
Constructor
**********/
TensorGrid::TensorGrid() noexcept : nGP_(0) {}

TensorGrid::TensorGrid(std::vector<NodeLine> lines, const std::vector<bool>& includeBoundary)
    : nGP_(lines.empty() ? 0 : 1),
      nGPPerDim_(lines.size()),
      lines_(std::move(lines)),
      nodesOfDim_(lines_.size()) {
  if (includeBoundary.size() != lines_.size()) {
    throw std::invalid_argument("Lines and boundary choices must have one entry per dimension.");
  }

  for (size_t dim = 0; dim < lines_.size(); dim++) {
    if (!lines_[dim]) {
      throw std::invalid_argument("Every node-line handle must refer to a line.");
    }
    const std::span<const double> nodes = lines_[dim].nodes(includeBoundary[dim]);
    nodesOfDim_[dim] = nodes.data();
    nGPPerDim_[dim] = static_cast<GPCntType>(nodes.size());
    nGP_ *= nodes.size();
  }
}

/*****
Getter
*****/

size_t TensorGrid::nDim() const noexcept { return lines_.size(); }

size_t TensorGrid::nGP() const noexcept { return nGP_; }

const GPMI& TensorGrid::getGPCntPerDim() const noexcept { return nGPPerDim_; }

base::DataVector TensorGrid::getNodesPerDim() const {
  base::DataVector result(nGPPerDim_.sumOfElems<size_t>());
  double* out = result.data();
  for (size_t dim = 0; dim < nDim(); dim++) {
    out = std::ranges::copy(nodesInDim(dim), out).out;
  }
  return result;
}

std::span<const NodeLine> TensorGrid::getLines() const noexcept { return lines_; }

bool TensorGrid::includesBoundaryInDim(const size_t dim) const noexcept {
  assert(dim < nDim());
  // The inner nodes are the stored nodes without the two boundary nodes
  return nGPPerDim_[dim] == lines_[dim].nStoredNodes();
}

void TensorGrid::getGridPoint(size_t idx, base::DataVector& out) const {
  assert(idx < nGP_ && out.size() >= nDim());

  for (size_t dim = 0; dim < nDim(); dim++) {
    const GPCntType nGPInDim = nGPPerDim_[dim];
    out[dim] = nodesOfDim_[dim][idx % nGPInDim];
    idx /= nGPInDim;
  }
}

base::DataVector TensorGrid::getGridPoint(const size_t idx) const {
  base::DataVector result(nDim());
  getGridPoint(idx, result);
  return result;
}

void TensorGrid::getGridPoint(const GPMI& mi, base::DataVector& out) const {
  assert(mi.size() >= nDim() && out.size() >= nDim() && mi < nGPPerDim_);

  for (size_t dim = 0; dim < nDim(); dim++) {
    out[dim] = nodesOfDim_[dim][mi[dim]];
  }
}

base::DataVector TensorGrid::getGridPoint(const GPMI& mi) const {
  base::DataVector result(nDim());
  getGridPoint(mi, result);
  return result;
}

void TensorGrid::getGridPointAndMI(size_t idx, base::DataVector& outGP, GPMI& outMI) const {
  assert(idx < nGP_ && outGP.size() >= nDim() && outMI.size() >= nDim());

  for (size_t dim = 0; dim < nDim(); dim++) {
    const GPCntType nGPInDim = nGPPerDim_[dim];
    const GPCntType localIdx = static_cast<GPCntType>(idx % nGPInDim);
    idx /= nGPInDim;

    outGP[dim] = nodesOfDim_[dim][localIdx];
    outMI[dim] = localIdx;
  }
}

std::pair<base::DataVector, GPMI> TensorGrid::getGridPointAndMI(const size_t idx) const {
  base::DataVector gp(nDim());
  GPMI mi(nDim());
  getGridPointAndMI(idx, gp, mi);
  return {gp, mi};
}

void TensorGrid::getGridPoints(base::DataMatrix& out) const {
  assert(out.getNrows() >= nGP_ && out.getNcols() >= nDim());

  for (size_t i = 0; i < nGP_; i++) {
    size_t idx = i;
    for (size_t dim = 0; dim < nDim(); dim++) {
      const GPCntType nGPInDim = nGPPerDim_[dim];
      out(i, dim) = nodesOfDim_[dim][idx % nGPInDim];
      idx /= nGPInDim;
    }
  }
}

base::DataMatrix TensorGrid::getGridPoints() const {
  base::DataMatrix result(nGP_, nDim());
  getGridPoints(result);
  return result;
}

/********
Operators
********/

bool TensorGrid::operator==(const TensorGrid& other) const {
  if (nGPPerDim_ != other.nGPPerDim_) {
    return false;
  }

  for (size_t dim = 0; dim < nDim(); dim++) {
    const std::span<const double> nodes = nodesInDim(dim), otherNodes = other.nodesInDim(dim);
    for (size_t i = 0; i < nodes.size(); i++) {
      if (!tools::nearlyEqual(nodes[i], otherNodes[i])) {
        return false;
      }
    }
  }
  return true;
}

/*****************
Utility operations
*****************/
void TensorGrid::getNeighborsForLinInterpolation(
    const base::DataVector& point, std::vector<std::pair<double, double>>& out) const {
  assert(point.size() >= nDim() && out.size() >= nDim());

  if (nGP_ == 0) {
    return;
  }

  for (size_t dim = 0; dim < nDim(); dim++) {
    const std::span<const double> nodes = nodesInDim(dim);
    const double value = point[dim];
    const auto it = std::ranges::lower_bound(nodes, value);

    if (it == nodes.end()) {  // No node >= value
      out[dim] = {nodes.back(), 1.0};
    } else if (std::abs(*it - value) <= 1E-12) {  // There is a node equal to value
      out[dim] = {*it, *it};
    } else if (it == nodes.begin()) {  // No node <= value
      out[dim] = {0.0, nodes.front()};
    } else {
      out[dim] = {*(it - 1), *it};
    }
  }
}

std::vector<std::pair<double, double>> TensorGrid::getNeighborsForLinInterpolation(
    const base::DataVector& point) const {
  assert(point.size() >= nDim());

  std::vector<std::pair<double, double>> result(nDim());
  getNeighborsForLinInterpolation(point, result);
  return result;
}

}  // namespace combigrid
}  // namespace sgpp
