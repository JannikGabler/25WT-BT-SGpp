// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <memory>
#include <mutex>
#include <numeric>
#include <sgpp/combigrid/grids/sparse_grid_base.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/node_weight_table.hpp>
#include <sgpp/combigrid/miscellaneous/sparse_grid_nodes/sparse_grid_node_handler.hpp>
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

NodeWeightTable::NodeWeightTable(const SparseGridBase& sg, WeightFunc weightFunc)
    : weightFunc_(std::move(weightFunc)), firstSlotOfDim_(sg.getSGNodeHandler().firstSlotOfDim()) {
  rowOfSlot_.reserve(sg.getSGNodeHandler().nSlots());
  for (size_t dim = 0; dim < sg.nDim(); dim++) {
    addRowsOfDim(sg, dim);
  }

  const size_t nRows = nodeSets_.size();
  allocateRows();
  published_ = std::vector<std::atomic<const double*>>(nRows);
  rowMutexes_ = std::vector<std::mutex>(nRows);

  rowsBySize_.resize(nRows);
  std::iota(rowsBySize_.begin(), rowsBySize_.end(), uint32_t{0});
  std::ranges::stable_sort(rowsBySize_, std::ranges::greater{},
                           [this](const uint32_t row) { return nodeSets_[row].size(); });
}

/// A grid has few rows (one per level and distinct family or growth): they are searched linearly.
void NodeWeightTable::addRowsOfDim(const SparseGridBase& sg, const size_t dim) {
  for (LvlType lvl = 0; lvl <= sg.maxLvl(dim); lvl++) {
    const NodeSet set = tools::sparse_grid_node_generation::regularNodeSet(
        sg.getCoreAttributes(), sg.getNodeCache(), dim, lvl);
    const auto found = std::ranges::find(nodeSets_, set);

    rowOfSlot_.push_back(static_cast<uint32_t>(found - nodeSets_.begin()));
    if (found == nodeSets_.end()) {
      nodeSets_.push_back(set);
    }
  }
}

/**
 * One block for all rows, allocated here by the constructing thread: rows allocated by the threads
 * that compute them would stay in the threads' malloc arenas while the table is kept and slowed
 * down the per-call allocations there (glibc took the slow path of aligned allocations: on a
 * one-row grid at 2 to 16 threads, a call took 5.3 instead of 3.1 us). The block is not initialized
 * (its pages are touched by the threads that compute the rows).
 */
void NodeWeightTable::allocateRows() {
  rowStart_.resize(nodeSets_.size());
  size_t total = 0;
  for (size_t row = 0; row < nodeSets_.size(); row++) {
    rowStart_[row] = total;
    total += nodeSets_[row].size();
  }
  storage_ = std::make_unique_for_overwrite<double[]>(total);
}

void NodeWeightTable::computeAllRows(tools::parallel::ParallelExceptionCapture& exceptions) const {
#pragma omp for schedule(dynamic, 1) nowait
  for (size_t i = 0; i < rowsBySize_.size(); i++) {
    exceptions.run([&]() { rowWeights(rowsBySize_[i]); });
  }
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

  double* const weights = storage_.get() + rowStart_[row];
  weightFunc_(NodeSet(nodeSets_[row]), std::span<double>(weights, nodeSets_[row].size()));
  published_[row].store(weights, std::memory_order_release);
  nComputedRows_.fetch_add(1, std::memory_order_release);
  return weights;
}

size_t NodeWeightTable::memoryBytes() const noexcept {
  using tools::vectorBytes;

  size_t bytes = sizeof(*this) + vectorBytes(rowOfSlot_) + vectorBytes(nodeSets_) +
                 vectorBytes(rowsBySize_) + vectorBytes(rowStart_) + vectorBytes(published_) +
                 vectorBytes(rowMutexes_);
  for (const NodeSet& set : nodeSets_) {
    bytes += set.size() * sizeof(double);
  }
  return bytes;
}

}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
