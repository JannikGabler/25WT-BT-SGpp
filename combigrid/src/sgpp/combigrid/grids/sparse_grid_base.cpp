// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <sgpp/combigrid/constants.hpp>
#include <sgpp/combigrid/grids/cross_call_operator_data_info.hpp>
#include <sgpp/combigrid/grids/sparse_grid_base.hpp>
#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <sgpp/combigrid/miscellaneous/sparse_grid_nodes/sparse_grid_nodes_handler.hpp>
#include <sgpp/combigrid/node_storage/node_storage.hpp>
#include <sgpp/combigrid/tools/sparse_grid/tensor_grid_order.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <utility>
#include <vector>

namespace sgpp {
namespace combigrid {

SparseGridBase::const_iterator SparseGridBase::getDomainTensorGrid(
    const LvlMIView& mi) const noexcept {
  return findTensorGrid(domainTensorGrids(), mi);
}

SparseGridBase::const_iterator SparseGridBase::getUnitTensorGrid(
    const LvlMIView& mi) const noexcept {
  return findTensorGrid(unitTensorGrids(), mi);
}

void SparseGridBase::clearCrossCallOperatorDataCache() const {
  crossCallOperatorDataCache_.clear();
}

std::vector<CrossCallOperatorDataInfo> SparseGridBase::getCrossCallOperatorDataCacheEntries()
    const {
  return crossCallOperatorDataCache_.entries();
}

size_t SparseGridBase::getCrossCallOperatorDataCacheBytes() const {
  return crossCallOperatorDataCache_.memoryBytes();
}

SparseGridBase::const_iterator SparseGridBase::findTensorGrid(const TensorGridRange range,
                                                              const LvlMIView& mi) noexcept {
  return std::ranges::find_if(range,
                              [&mi](const TensorGridCTDataView& data) { return data.mi == mi; });
}

/**
 * The canonical order makes equal sets of tensor grids equal sequences; the nodes are compared
 * per (dimension, level) slot (the same node line in the common case of a shared storage).
 */
bool SparseGridBase::operator==(const SparseGridBase& other) const {
  if (nDim() != other.nDim() || nTG() != other.nTG() || levels_ != other.levels_ ||
      coefficients_ != other.coefficients_) {
    return false;
  }
  if (nTG() == 0) return true;  // No nodes

  for (size_t dim = 0; dim < nDim(); dim++) {
    for (LvlType lvl = 0; lvl <= maxLvl(dim); lvl++) {
      const std::span<const double> nodes = getDomainNodes(dim, lvl);
      const std::span<const double> otherNodes = other.getDomainNodes(dim, lvl);
      if (nodes.data() != otherNodes.data() && !std::ranges::equal(nodes, otherNodes)) {
        return false;
      }
    }
  }

  return true;
}

SparseGridBase::SparseGridBase(const SGCoreAttributes& coreAttributes, NodeStorage& nodeStorage)
    : nDim_(coreAttributes.nDim()),
      coreAttributes_(coreAttributes),
      levels_(nDim_, 0),
      nodeHandler_(nodeStorage) {}

void SparseGridBase::setTensorGrids(std::pair<LvlMIVec, std::vector<CTCoeffType>> mis,
                                    misc::SGNodesHandler nodeHandler) {
  assert(mis.first.nDim() == nDim_ && mis.first.size() == mis.second.size());
  assert(nodeHandler.nDim() == nDim_ && &nodeHandler.storage() == &getNodeStorage());

  crossCallOperatorDataCache_.clear();
  levels_ = std::move(mis.first);
  coefficients_ = std::move(mis.second);
  nodeHandler_ = std::move(nodeHandler);  // Releases old unused node lines
  computeMetaValues();
}

// TODO: Make virtual to allow sub classes to compute their own meta values?
/**
 * One pass over the contiguous levels (in parallel: a deltas sparse grid in high dimensions has
 * hundreds of thousands of tensor grids), with the counts read from the node slots; the grid-point
 * counts and level sums of the pass then drive the sort into the canonical order.
 */
void SparseGridBase::computeMetaValues() {
  const size_t nDim = nDim_;
  const size_t nTG = this->nTG();
  const LvlType* const lvls = levels_.data();
  const std::span<const size_t> firstSlotOfDim = nodeHandler_.firstSlotOfDim();
  const std::span<const std::span<const double>> slots = nodeHandler_.unitSlots();
  std::vector<size_t> nGP(nTG), lvlSums(nTG);
  size_t maxGPCnt = 0, maxSum = 0, totalGPCnt = 0;
  const bool parallel = nTG >= constants::sparse_grid_storage::MIN_TG_FOR_CONCURRENCY;

#pragma omp parallel for schedule(static) if (parallel) reduction(max : maxGPCnt, maxSum) \
    reduction(+ : totalGPCnt)
  for (size_t tg = 0; tg < nTG; tg++) {
    size_t product = (nDim == 0) ? 0 : 1;
    size_t sum = 0, lvlSum = 0;
    for (size_t dim = 0; dim < nDim; dim++) {
      const LvlType lvl = lvls[tg * nDim + dim];
      assert(lvl <= nodeHandler_.maxLvl(dim));
      const size_t nNodes = slots[firstSlotOfDim[dim] + lvl].size();
      product *= nNodes;
      sum += nNodes;
      lvlSum += lvl;
    }
    nGP[tg] = product;
    lvlSums[tg] = lvlSum;
    maxGPCnt = std::max(maxGPCnt, product);
    maxSum = std::max(maxSum, sum);
    totalGPCnt += product;
  }

  maxTGGPCnt_ = maxGPCnt;
  maxTGSumOverGPCntsPerDim_ = maxSum;
  tools::sparse_grid::sortTensorGrids(levels_, coefficients_, nGP, lvlSums, totalGPCnt);
}

}  // namespace combigrid
}  // namespace sgpp
