// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <memory>
#include <sgpp/combigrid/constants.hpp>
#include <sgpp/combigrid/grids/cross_call_operator_data_info.hpp>
#include <sgpp/combigrid/grids/sparse_grid_base.hpp>
#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <sgpp/combigrid/grids/tensor_grid_selection.hpp>
#include <sgpp/combigrid/miscellaneous/sparse_grid_nodes/sparse_grid_node_handler.hpp>
#include <sgpp/combigrid/multiindices/ct_coeff_mi_closure.hpp>
#include <sgpp/combigrid/node_storage/node_storage.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <utility>
#include <vector>

namespace sgpp {
namespace combigrid {

SparseGridBase::const_iterator SparseGridBase::getDomainTensorGrid(
    const LvlMIView& mi, const TGSelection selection) const {
  return findTensorGrid(domainTensorGrids(selection), mi);
}

SparseGridBase::const_iterator SparseGridBase::getUnitTensorGrid(
    const LvlMIView& mi, const TGSelection selection) const {
  return findTensorGrid(unitTensorGrids(selection), mi);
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

/// The selections are prefixes of the closure: an index beyond the range is outside the selection.
SparseGridBase::const_iterator SparseGridBase::findTensorGrid(const TensorGridRange range,
                                                              const LvlMIView& mi) const {
  if (mi.size() != nDim_) return range.end();
  const size_t idx = closure_.find(mi);
  return idx < range.size() ? range.begin() + static_cast<std::ptrdiff_t>(idx) : range.end();
}

/**
 * The canonical order makes equal sets of tensor grids equal sequences; the nodes are compared
 * per (dimension, level) slot (the same node line in the common case of a shared storage).
 */
bool SparseGridBase::operator==(const SparseGridBase& other) const {
  if (nDim() != other.nDim() || nTG() != other.nTG() || !(closure_ == other.closure_)) {
    return false;
  }
  if (closure_.size() == 0) return true;  // No nodes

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

SparseGridBase::SparseGridBase(const SGCoreAttributes& coreAttributes,
                               misc::SGNodeHandler nodeHandler, const TGSelection defaultSelection)
    : nDim_(coreAttributes.nDim()),
      coreAttributes_(coreAttributes),
      defaultSelection_(defaultSelection),
      closure_(nDim_, coreAttributes.getNewCTCoeffStrategyInstance()),
      nodeHandler_(std::move(nodeHandler)) {
  assert(nodeHandler_.nDim() == 0);  // without levels
}

/// The cache first: its data may refer to the old nodes. The handler keeps the lines of kept
/// (dimension, level) pairs and releases the others.
void SparseGridBase::updateClosureDependentData() {
  assert(closure_.nDim() == nDim_);

  crossCallOperatorDataCache_.clear();
  nodeHandler_.update(coreAttributes_, closure_.maxLvls());
  computeMetaValues();
}

// TODO: Move to anonymous namespace?
/**
 * One pass over the contiguous levels of the whole closure (in parallel: a deltas sparse grid in
 * high dimensions has hundreds of thousands of tensor grids), with the counts read from the node
 * slots; the maxima cover the default selection (the coefficients decide membership before the
 * sort). The grid-point counts and level sums of the pass then drive the sort into the canonical
 * order.
 */
void SparseGridBase::computeMetaValues() {
  const size_t nDim = nDim_;
  const size_t nMI = closure_.size();
  const LvlType* const lvls = closure_.levels().data();
  const CTCoeffType* const coeffs = closure_.getCoefficients().data();
  const bool all = defaultSelection_ == TGSelection::All;
  const std::span<const size_t> firstSlotOfDim = nodeHandler_.firstSlotOfDim();
  const std::span<const std::span<const double>> slots = nodeHandler_.unitSlots();
  // Written completely by the pass: no zero-initialization
  const std::unique_ptr<size_t[]> nGP = std::make_unique_for_overwrite<size_t[]>(nMI);
  const std::unique_ptr<size_t[]> lvlSums = std::make_unique_for_overwrite<size_t[]>(nMI);
  size_t maxGPCnt = 0, maxSum = 0;
  const bool parallel = nMI >= constants::sparse_grid_storage::MIN_TG_FOR_CONCURRENCY;

#pragma omp parallel for schedule(static) if (parallel) reduction(max : maxGPCnt, maxSum)
  for (size_t tg = 0; tg < nMI; tg++) {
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
    const size_t inSelection = (all || coeffs[tg] != 0) ? 1 : 0;  // branchless
    maxGPCnt = std::max(maxGPCnt, inSelection * product);
    maxSum = std::max(maxSum, inSelection * sum);
  }

  maxTGGPCnt_ = maxGPCnt;
  maxTGSumOverGPCntsPerDim_ = maxSum;
  closure_.sortTensorGrids(std::span(nGP.get(), nMI), std::span(lvlSums.get(), nMI));
}

}  // namespace combigrid
}  // namespace sgpp
