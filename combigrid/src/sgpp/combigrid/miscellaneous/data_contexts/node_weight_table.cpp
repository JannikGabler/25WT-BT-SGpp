// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <mutex>
#include <numeric>
#include <sgpp/combigrid/grids/sparse_grid_base.hpp>
#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/node_weight_funcs.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/node_weight_table.hpp>
#include <sgpp/combigrid/miscellaneous/sparse_grid_nodes/sparse_grid_node_handler.hpp>
#include <sgpp/combigrid/node_cache/node_cache.hpp>
#include <sgpp/combigrid/node_families/node_set.hpp>
#include <sgpp/combigrid/tools/collections/vector_bytes.hpp>
#include <sgpp/combigrid/tools/parallel/parallel_exception_capture.hpp>
#include <sgpp/combigrid/tools/sparse_grid_generation/sparse_grid_node_generation.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <utility>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace misc {

NodeWeightTable::NodeWeightTable(NodeWeightFuncs weightFuncs)
    : weightFuncs_(std::move(weightFuncs)) {}

NodeWeightTable::NodeWeightTable(const SparseGridBase& sg, NodeWeightFuncs weightFuncs)
    : NodeWeightTable(std::move(weightFuncs)) {
  extend(sg.getCoreAttributes(), sg.getSGNodeHandler());
}

NodeWeightTable& NodeWeightTable::operator=(const NodeWeightTable& other) {
  if (this != &other) {
    clear();
    weightFuncs_ = other.weightFuncs_;
  }
  return *this;
}

void NodeWeightTable::extend(const SGCoreAttributes& coreAttributes,
                             const SGNodeHandler& nodeHandler) {
  if (!allRowsComputed()) setNodeCacheOfOpenRows(nodeHandler.nodeCache());

  bool hasAllLvls = true;
  for (size_t dim = 0; dim < nodeHandler.nDim(); dim++) {
    hasAllLvls = hasAllLvls && nodeHandler.maxLvl(dim) < nLvls(dim);
  }
  if (hasAllLvls) return;

  try {
    addSlots(coreAttributes, nodeHandler);
    setUpNewRows();
  } catch (...) {
    clear();  // The bookkeeping may be incomplete
    throw;
  }
}

void NodeWeightTable::clear() noexcept {
  firstSlotOfDim_.clear();
  rowOfSlot_.clear();
  nodeSets_.clear();
  funcOfRow_.clear();
  rowsBySize_.clear();
  rowStart_.clear();
  blocks_.clear();
  published_.clear();
  rowMutexes_.clear();
  nComputedRows_.store(0, std::memory_order_relaxed);
}

/// The slots are renumbered (dimension-major), those of the known levels keep their rows.
void NodeWeightTable::addSlots(const SGCoreAttributes& coreAttributes,
                               const SGNodeHandler& nodeHandler) {
  std::vector<size_t> firstSlotOfDim;
  std::vector<uint32_t> rowOfSlot;
  firstSlotOfDim.reserve(nodeHandler.nDim() + 1);
  rowOfSlot.reserve(std::max(nodeHandler.nSlots(), rowOfSlot_.size()));

  for (size_t dim = 0; dim < nodeHandler.nDim(); dim++) {
    firstSlotOfDim.push_back(rowOfSlot.size());
    for (size_t lvl = 0; lvl < nLvls(dim); lvl++) {
      rowOfSlot.push_back(rowOfSlot_[firstSlotOfDim_[dim] + lvl]);
    }
    for (auto lvl = static_cast<LvlType>(nLvls(dim)); lvl <= nodeHandler.maxLvl(dim); lvl++) {
      rowOfSlot.push_back(rowOfSet(tools::sparse_grid_node_generation::regularNodeSet(
                                       coreAttributes, nodeHandler.nodeCache(), dim, lvl),
                                   weightFuncs_.numberOfDim(dim)));
    }
  }
  firstSlotOfDim.push_back(rowOfSlot.size());

  firstSlotOfDim_ = std::move(firstSlotOfDim);
  rowOfSlot_ = std::move(rowOfSlot);
}

/// A grid has few rows (one per level and distinct family, growth or weight function): they are
/// searched linearly.
uint32_t NodeWeightTable::rowOfSet(const NodeSet& set, const uint32_t func) {
  uint32_t row = 0;
  while (row < nodeSets_.size() && !(funcOfRow(row) == func && nodeSets_[row] == set)) row++;

  if (row == nodeSets_.size()) {
    nodeSets_.push_back(set);
    if (!weightFuncs_.sameForAllDims()) funcOfRow_.push_back(func);
  }
  return row;
}

/**
 * One block for all new rows, allocated here by the calling thread: rows allocated by the threads
 * that compute them would stay in the threads' malloc arenas while the table is kept and slowed
 * down the per-call allocations there (glibc took the slow path of aligned allocations: on a
 * one-row grid at 2 to 16 threads, a call took 5.3 instead of 3.1 us). The block is not initialized
 * (its pages are touched by the threads that compute the rows).
 *
 * Atomics and mutexes cannot be moved: their lists are made anew.
 */
void NodeWeightTable::setUpNewRows() {
  const size_t nRows = nodeSets_.size();
  const size_t nOldRows = rowStart_.size();
  if (nRows == nOldRows) return;

  size_t nNewWeights = 0;
  for (size_t row = nOldRows; row < nRows; row++) nNewWeights += nodeSets_[row].size();
  blocks_.push_back(std::make_unique_for_overwrite<double[]>(nNewWeights));

  double* start = blocks_.back().get();
  rowStart_.reserve(nRows);
  for (size_t row = nOldRows; row < nRows; row++) {
    rowStart_.push_back(start);
    start += nodeSets_[row].size();
  }

  std::vector<std::atomic<const double*>> published(nRows);
  for (size_t row = 0; row < nOldRows; row++) published[row] = published_[row].load();
  published_ = std::move(published);
  rowMutexes_ = std::vector<std::mutex>(nRows);

  rowsBySize_.resize(nRows);
  std::iota(rowsBySize_.begin(), rowsBySize_.end(), uint32_t{0});
  std::ranges::stable_sort(rowsBySize_, std::ranges::greater{},
                           [this](const uint32_t row) { return nodeSets_[row].size(); });
}

void NodeWeightTable::setNodeCacheOfOpenRows(NodeCache& nodeCache) {
  for (size_t row = 0; row < nodeSets_.size(); row++) {
    if (published_[row].load() == nullptr) {
      const NodeSet set = nodeSets_[row];
      nodeSets_[row] =
          NodeSet(set.nodeFamily(), set.nInnerNodes(), set.includesBoundary(), nodeCache);
    }
  }
}

void NodeWeightTable::computeAllRows(tools::parallel::ParallelExceptionCapture& exceptions) const {
#pragma omp for schedule(dynamic, 1) nowait
  for (size_t i = 0; i < rowsBySize_.size(); i++) {
    exceptions.run([&]() { rowWeights(rowsBySize_[i]); });
  }
}

void NodeWeightTable::computeAllRowsSerially() const {
  if (allRowsComputed()) return;
  for (const uint32_t row : rowsBySize_) rowWeights(row);
}

/**
 * A mutex instead of std::call_once, which hangs on some platforms after a call that threw (GCC bug
 * 66146). The weights are computed for a copy of the node set: nodes the weight function asks for
 * are released again.
 */
const double* NodeWeightTable::computeRow(const size_t row) const {
  const std::lock_guard<std::mutex> lock(rowMutexes_[row]);

  if (const double* const published = published_[row].load(std::memory_order_relaxed)) {
    return published;  // Another thread computed the row meanwhile
  }

  double* const weights = rowStart_[row];
  weightFuncs_[funcOfRow(row)](NodeSet(nodeSets_[row]),
                               std::span<double>(weights, nodeSets_[row].size()));
  published_[row].store(weights, std::memory_order_release);
  nComputedRows_.fetch_add(1, std::memory_order_release);
  return weights;
}

size_t NodeWeightTable::memoryBytes() const noexcept {
  using tools::vectorBytes;

  size_t bytes = sizeof(*this) + vectorBytes(firstSlotOfDim_) + vectorBytes(rowOfSlot_) +
                 vectorBytes(nodeSets_) + vectorBytes(funcOfRow_) + vectorBytes(rowsBySize_) +
                 vectorBytes(rowStart_) + vectorBytes(blocks_) + vectorBytes(published_) +
                 vectorBytes(rowMutexes_);
  for (const NodeSet& set : nodeSets_) {
    bytes += set.size() * sizeof(double);
  }
  return bytes;
}

}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
