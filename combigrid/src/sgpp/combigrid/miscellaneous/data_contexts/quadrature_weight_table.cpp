// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <mutex>
#include <numeric>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/quadrature_weight_table.hpp>
#include <sgpp/combigrid/miscellaneous/sparse_grid_nodes/sparse_grid_nodes_handler.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/tools/collections/vector_bytes.hpp>
#include <sgpp/combigrid/tools/parallel/parallel_exception_capture.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <unordered_map>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace misc {

/**
 * The rows are obtained serially here (the quadrature rules may throw, which an OpenMP region of
 * the operator must not see); the weights are computed later, on first use.
 */
QuadWeightTable::QuadWeightTable(const SparseGrid& sparseGrid)
    : firstSlotOfDim_(sparseGrid.getSGNodesHandler().firstSlotOfDim()),
      rowOfSlot_(sparseGrid.getSGNodesHandler().nSlots()) {
  addRows(sparseGrid);

  const size_t nRows = rowSizes_.size();
  rows_ = std::vector<std::vector<double>>(nRows);
  published_ = std::vector<std::atomic<const double*>>(nRows);
  onceFlags_ = std::vector<std::once_flag>(nRows);

  rowsBySize_.resize(nRows);
  std::iota(rowsBySize_.begin(), rowsBySize_.end(), uint32_t{0});
  std::ranges::stable_sort(rowsBySize_, std::ranges::greater{},
                           [this](const uint32_t row) { return rowSizes_[row]; });
}

/**
 * A row is a distinct (unit line, number of nodes) of the slots: the number of nodes of a slot
 * of a line tells whether the level includes the boundary nodes of the line.
 */
void QuadWeightTable::addRows(const SparseGrid& sparseGrid) {
  const misc::SGNodesHandler& nodes = sparseGrid.getSGNodesHandler();
  const SGCoreAttributes& coreAttributes = sparseGrid.getCoreAttributes();
  const LvlType boundaryLvlOffset = coreAttributes.getBoundaryLevelOffset();
  std::unordered_map<uint64_t, uint32_t> rowOfKey;

  for (size_t dim = 0; dim < nodes.nDim(); dim++) {
    for (LvlType lvl = 0; lvl <= nodes.maxLvl(dim); lvl++) {
      const GPCntType nNodes = nodes.nNodes(dim, lvl);
      const uint64_t key = (uint64_t{nodes.unitLineIdx(dim, lvl)} << 32) | uint64_t{nNodes};
      const auto [it, inserted] =
          rowOfKey.try_emplace(key, static_cast<uint32_t>(rowSizes_.size()));
      if (inserted) {
        rowSizes_.push_back(nNodes);
        rules_.push_back(
            coreAttributes.getNodeFamilyForDim(dim)->getQuadRule(nNodes, lvl >= boundaryLvlOffset));
      }
      rowOfSlot_[nodes.slotIdx(dim, lvl)] = it->second;
    }
  }
}

void QuadWeightTable::computeAllRows(tools::parallel::ParallelExceptionCapture& exceptions) const {
#pragma omp for schedule(dynamic, 1) nowait
  for (size_t i = 0; i < rowsBySize_.size(); i++) {
    exceptions.run([&]() { rowWeights(rowsBySize_[i]); });
  }
}

size_t QuadWeightTable::memoryBytes() const noexcept {
  size_t bytes = sizeof(*this) + tools::vectorBytes(rowOfSlot_) + tools::vectorBytes(rowSizes_) +
                 tools::vectorBytes(rowsBySize_) + tools::vectorBytes(rules_) +
                 tools::vectorBytes(rows_) +
                 published_.capacity() * sizeof(std::atomic<const double*>) +
                 onceFlags_.capacity() * sizeof(std::once_flag);
  for (const GPCntType nNodes : rowSizes_) {
    bytes += nNodes * sizeof(double);
  }
  return bytes;
}

const double* QuadWeightTable::weights(const size_t dim, const LvlType lvl) const {
  return rowWeights(rowOfSlot_[firstSlotOfDim_[dim] + lvl]);
}

const double* QuadWeightTable::rowWeights(const size_t row) const {
  const double* const published = published_[row].load(std::memory_order_acquire);

  return (published != nullptr) ? published : computeRow(row);
}

const double* QuadWeightTable::computeRow(const size_t row) const {
  // call_once lets the threads that need the row meanwhile wait for it and makes its weights
  // visible to them. The rule of the row was obtained by the constructor. If the computation
  // throws, the row stays unpublished and the next request computes it again.
  std::call_once(onceFlags_[row], [this, row]() {
    std::vector<double>& weights = rows_[row];

    weights.resize(rowSizes_[row]);
    rules_[row]->genWeightsInplace(weights);
    published_[row].store(weights.data(), std::memory_order_release);
  });

  return rows_[row].data();
}

}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
