// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <cassert>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/grids/tensor_grid.hpp>
#include <sgpp/combigrid/grids/tensor_grid_view.hpp>
#include <sgpp/combigrid/miscellaneous/sparse_grid_nodes/sparse_grid_node_handler.hpp>
#include <sgpp/combigrid/node_storage/node_line.hpp>
#include <sgpp/combigrid/tools/comparison/nearly_equal.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace sgpp {
namespace combigrid {

size_t TensorGridView::nGP() const noexcept {
  if (nDim_ == 0) {
    return 0;  // As TensorGrid
  }

  size_t result = 1;
  for (size_t dim = 0; dim < nDim_; dim++) {
    result *= nGPInDim(dim);
  }
  return result;
}

size_t TensorGridView::sumOfGPCntsPerDim() const noexcept {
  size_t result = 0;
  for (size_t dim = 0; dim < nDim_; dim++) {
    result += nGPInDim(dim);
  }
  return result;
}

GPMI TensorGridView::getGPCntPerDim() const {
  GPMI result(nDim_);
  for (size_t dim = 0; dim < nDim_; dim++) {
    result[dim] = nGPInDim(dim);
  }
  return result;
}

base::DataVector TensorGridView::getNodesPerDim() const {
  base::DataVector result(sumOfGPCntsPerDim());
  double* out = result.data();
  for (size_t dim = 0; dim < nDim_; dim++) {
    out = std::ranges::copy(nodesInDim(dim), out).out;
  }
  return result;
}

void TensorGridView::getGridPoint(size_t idx, base::DataVector& out) const {
  assert(idx < nGP() && out.size() >= nDim_);

  for (size_t dim = 0; dim < nDim_; dim++) {
    const GPCntType nGPInDim = this->nGPInDim(dim);
    out[dim] = nodesInDim(dim)[idx % nGPInDim];
    idx /= nGPInDim;
  }
}

base::DataVector TensorGridView::getGridPoint(const size_t idx) const {
  base::DataVector result(nDim_);
  getGridPoint(idx, result);
  return result;
}

TensorGrid TensorGridView::toTensorGrid() const {
  if (nodeHandler_ == nullptr) {
    throw std::logic_error("TensorGridView::toTensorGrid: the view has no nodes of its grid.");
  }

  // The slots are either the unit or the domain slots of the grid (on [0, 1], the domain slots
  // point into the unit lines: either line index gives the same line)
  const bool unitSlots = slots_ == nodeHandler_->unitSlots().data();
  assert(unitSlots || slots_ == nodeHandler_->domainSlots().data());
  const std::span<const NodeLine> lines = nodeHandler_->lines();
  std::vector<NodeLine> linesOfDim(nDim_);
  std::vector<bool> includeBoundary(nDim_);

  for (size_t dim = 0; dim < nDim_; dim++) {
    const LvlType lvl = lvls_[dim];
    const NodeLine& line = lines[unitSlots ? nodeHandler_->unitLineIdx(dim, lvl)
                                           : nodeHandler_->domainLineIdx(dim, lvl)];
    // A slot is the whole line or its inner nodes (two fewer)
    includeBoundary[dim] = slot(dim).size() == line.nStoredNodes();
    linesOfDim[dim] = line;
  }

  TensorGrid result(std::move(linesOfDim), includeBoundary);
  for ([[maybe_unused]] size_t dim = 0; dim < nDim_; dim++) {
    assert(result.nodesInDim(dim).data() == slot(dim).data() &&
           result.nGPInDim(dim) == nGPInDim(dim));
  }
  return result;
}

bool TensorGridView::operator==(const TensorGridView& other) const {
  if (nDim_ != other.nDim_) {
    return false;
  }

  for (size_t dim = 0; dim < nDim_; dim++) {
    if (nGPInDim(dim) != other.nGPInDim(dim)) {
      return false;
    }
    for (GPCntType i = 0; i < nGPInDim(dim); i++) {
      if (!tools::nearlyEqual(nodesInDim(dim)[i], other.nodesInDim(dim)[i])) {
        return false;
      }
    }
  }

  return true;
}

}  // namespace combigrid
}  // namespace sgpp
