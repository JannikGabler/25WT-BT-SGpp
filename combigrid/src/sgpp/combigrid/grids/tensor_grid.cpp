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
#include <sgpp/combigrid/node_cache/node_line.hpp>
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
    : nGP_(lines.empty() ? 0 : 1), lines_(std::move(lines)) {
  if (includeBoundary.size() != lines_.size()) {
    throw std::invalid_argument("Lines and boundary choices must have one entry per dimension.");
  }

  nodesOfDim_.reserve(lines_.size());
  for (size_t dim = 0; dim < lines_.size(); dim++) {
    if (!lines_[dim]) {
      throw std::invalid_argument("Every node-line handle must refer to a line.");
    }
    nodesOfDim_.push_back(lines_[dim].nodes(includeBoundary[dim]));
    nGP_ *= nodesOfDim_[dim].size();
  }
}

/*****
Getter
*****/

size_t TensorGrid::nDim() const noexcept { return lines_.size(); }

size_t TensorGrid::nGP() const noexcept { return nGP_; }

GPMI TensorGrid::getGPCntPerDim() const {
  GPMI result(nDim());
  for (size_t dim = 0; dim < nDim(); dim++) result[dim] = nGPInDim(dim);
  return result;
}

base::DataVector TensorGrid::getNodesPerDim() const {
  base::DataVector result(getGPCntPerDim().sumOfElems<size_t>());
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
  return nodesOfDim_[dim].size() == lines_[dim].nStoredNodes();
}

void TensorGrid::getGridPoint(size_t idx, base::DataVector& out) const {
  assert(idx < nGP_ && out.size() >= nDim());

  for (size_t dim = 0; dim < nDim(); dim++) {
    const std::span<const double> nodes = nodesOfDim_[dim];
    out[dim] = nodes[idx % nodes.size()];
    idx /= nodes.size();
  }
}

base::DataVector TensorGrid::getGridPoint(const size_t idx) const {
  base::DataVector result(nDim());
  getGridPoint(idx, result);
  return result;
}

void TensorGrid::getGridPoint(const GPMI& mi, base::DataVector& out) const {
  assert(mi.size() >= nDim() && out.size() >= nDim() && mi < getGPCntPerDim());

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
    const std::span<const double> nodes = nodesOfDim_[dim];
    const GPCntType localIdx = static_cast<GPCntType>(idx % nodes.size());
    idx /= nodes.size();

    outGP[dim] = nodes[localIdx];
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
      const std::span<const double> nodes = nodesOfDim_[dim];
      out(i, dim) = nodes[idx % nodes.size()];
      idx /= nodes.size();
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
  const auto sameNode = [](const double a, const double b) { return tools::nearlyEqual(a, b); };
  return std::ranges::equal(nodesOfDim_, other.nodesOfDim_,
                            [&](const std::span<const double> a, const std::span<const double> b) {
                              return std::ranges::equal(a, b, sameNode);
                            });
}

}  // namespace combigrid
}  // namespace sgpp
