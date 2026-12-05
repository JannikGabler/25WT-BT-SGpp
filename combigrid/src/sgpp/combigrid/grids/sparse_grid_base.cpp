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
#include <sgpp/combigrid/tools/sparse_grid/tensor_grid_processing_order.hpp>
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

// TODO: Maybe change logic to only compare the nDim, nTG, levels, coefficients, node families,
// lvl2GPCnt funcs, and domain bounds. The nodes are derived from these values and do not need to
// be compared.
bool SparseGridBase::operator==(const SparseGridBase& other) const {
  if (nDim() != other.nDim() || nTG() != other.nTG()) {
    return false;
  }

  const TensorGridRange otherTGs = other.domainTensorGrids();
  for (const TensorGridCTDataView data : domainTensorGrids()) {
    if (std::ranges::find(otherTGs, data) == otherTGs.end()) {
      return false;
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
 * hundreds of thousands of tensor grids), with the counts read from the node slots; then the
 * serial counting sort of the size classes (O(nTG)).
 */
void SparseGridBase::computeMetaValues() {
  const size_t nDim = nDim_;
  const size_t nTG = this->nTG();
  const LvlType* const lvls = levels_.data();
  const std::span<const size_t> firstSlotOfDim = nodeHandler_.firstSlotOfDim();
  const std::span<const std::span<const double>> slots = nodeHandler_.unitSlots();
  std::vector<tools::sparse_grid::SizeClassType> sizeClasses(nTG);
  size_t maxGPCnt = 0, maxSum = 0, totalGPCnt = 0;
  const bool parallel = nTG >= constants::sparse_grid_storage::MIN_TG_FOR_CONCURRENCY;

#pragma omp parallel for schedule(static) if (parallel) reduction(max : maxGPCnt, maxSum) \
    reduction(+ : totalGPCnt)
  for (size_t tg = 0; tg < nTG; tg++) {
    size_t product = (nDim == 0) ? 0 : 1;
    size_t sum = 0;
    for (size_t dim = 0; dim < nDim; dim++) {
      assert(lvls[tg * nDim + dim] <= nodeHandler_.maxLvl(dim));
      const size_t nNodes = slots[firstSlotOfDim[dim] + lvls[tg * nDim + dim]].size();
      product *= nNodes;
      sum += nNodes;
    }
    sizeClasses[tg] = tools::sparse_grid::sizeClassOf(product);
    maxGPCnt = std::max(maxGPCnt, product);
    maxSum = std::max(maxSum, sum);
    totalGPCnt += product;
  }

  maxTGGPCnt_ = maxGPCnt;
  maxTGSumOverGPCntsPerDim_ = maxSum;
  tgProcessingOrder_ = tools::sparse_grid::largestFirstOrder(sizeClasses, totalGPCnt);
}

}  // namespace combigrid
}  // namespace sgpp
