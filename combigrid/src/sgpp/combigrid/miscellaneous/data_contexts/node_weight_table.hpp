// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file node_weight_table.hpp
 * @brief One list of weights per distinct 1D node set of a sparse grid, computed on first use and
 * shared by all threads of an operator call.
 */
#pragma once

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <memory>
#include <mutex>
#include <sgpp/combigrid/grids/sparse_grid_base.hpp>
#include <sgpp/combigrid/node_families/node_set.hpp>
#include <sgpp/combigrid/tools/parallel/parallel_exception_capture.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace misc {

/**
 * @brief Weights of the 1D nodes of every (dimension, level) pair of a sparse grid, e.g. the
 * quadrature weights or the barycentric weights; what they are is up to the weight function.
 *
 * The weights depend on the regular nodes of the pair only (@c NodeSet; the nodes of the level in a
 * @c SparseGrid, also if the grid is a @c DeltasSparseGrid). Pairs with the same node set, also of
 * different dimensions, share one list ("row").
 *
 * The storage of all rows is allocated with the table (one block, not initialized); a row is
 * computed once, by the thread that requests it first, and threads that need it meanwhile wait
 * for it. Rows are requested on their first use (@ref weights) or all
 * at once by the threads of a parallel region (@ref computeAllRows), the largest first, so that the
 * most expensive rows start before the tensor grids that need them. Both may be called
 * concurrently; the weights do not depend on the thread or the order that computes them.
 *
 * If the weight function throws, the exception reaches the requesting thread, the row stays
 * uncomputed and the next request computes it again (also one that was waiting).
 */
class NodeWeightTable {
 public:
  /// Writes the weights of a node set (one per node) to a span of its size; may be called
  /// concurrently.
  using WeightFunc = std::function<void(const NodeSet&, std::span<double>)>;

  /**
   * @brief Constructs the table of @p sg with all rows not yet computed.
   * @param sg         Sparse grid of either type; must outlive the table and not change.
   * @param weightFunc Computes the weights of a row.
   */
  NodeWeightTable(const SparseGridBase& sg, WeightFunc weightFunc);

  NodeWeightTable(const NodeWeightTable&) = delete;
  NodeWeightTable& operator=(const NodeWeightTable&) = delete;

  /**
   * @brief Returns the weights of (dimension @p dim, level @p lvl), one per regular node of the
   * level in the order of the nodes; computes them on the first call. Thread-safe.
   * @throws whatever the weight function throws.
   */
  std::span<const double> weights(const size_t dim, const LvlType lvl) const {
    return weightsOfSlot(firstSlotOfDim_[dim] + lvl);
  }

  /// @brief Returns the weights of the node slot @p slot of the grid (@c SGNodeHandler::slotIdx);
  /// see @ref weights.
  std::span<const double> weightsOfSlot(const size_t slot) const {
    return rowWeights(rowOfSlot_[slot]);
  }

  /**
   * @brief Computes all rows not computed yet, the rows with the most nodes first, distributed
   * dynamically over the threads of the innermost enclosing OpenMP parallel region.
   *
   * An orphaned worksharing loop without barrier: every thread of the region must call it (outside
   * a parallel region, the calling thread computes all rows). A thread returns once every row is
   * computed or being computed by another thread; @ref weights then waits for the latter.
   *
   * @param exceptions Captures an exception of a row and skips the remaining rows; the caller
   *                   rethrows it after the parallel region.
   */
  void computeAllRows(tools::parallel::ParallelExceptionCapture& exceptions) const;

  /**
   * @brief Returns whether every row is computed (e.g. a table kept from earlier calls): then a
   * call may skip @ref computeAllRows. Thread-safe; decide it once before the parallel region, so
   * that all threads of the region make the same choice.
   */
  bool allRowsComputed() const noexcept {
    return nComputedRows_.load(std::memory_order_acquire) == nodeSets_.size();
  }

  /**
   * @brief Returns the memory of the table in bytes once all rows are computed (the object, its
   * per-row bookkeeping and one double per node of every row). Independent of the rows computed
   * so far, so it may be called concurrently with @ref weights.
   */
  size_t memoryBytes() const noexcept;

 private:
  /// @brief Adds the rows of the node sets of dimension @p dim not seen yet and sets its entries of
  /// @ref rowOfSlot_.
  void addRowsOfDim(const SparseGridBase& sg, size_t dim);

  /// @brief Allocates @ref storage_ and sets @ref rowStart_.
  void allocateRows();

  /// @brief Returns the weights of row @p row; computes them on the first call.
  std::span<const double> rowWeights(const size_t row) const {
    const double* const published = published_[row].load(std::memory_order_acquire);
    return {(published != nullptr) ? published : computeRow(row), nodeSets_[row].size()};
  }

  /// @brief Computes the weights of row @p row unless another thread did, and returns them.
  const double* computeRow(size_t row) const;

  /// Computes the weights of a row.
  WeightFunc weightFunc_;
  /// Per dimension: the slot of level 0 in the node slots of the grid.
  std::span<const size_t> firstSlotOfDim_;
  /// Per node slot of the grid ((dimension, level) pair): its row.
  std::vector<uint32_t> rowOfSlot_;
  /// Per row: its node set (never asked for its nodes, so it holds none).
  std::vector<NodeSet> nodeSets_;
  /// The rows, sorted by decreasing node count.
  std::vector<uint32_t> rowsBySize_;
  /// Per row: the start of its weights in @ref storage_.
  std::vector<size_t> rowStart_;
  /// The weights of all rows (written once per row, under its mutex).
  std::unique_ptr<double[]> storage_;
  /// Per row: the start of its weights once they are computed, else @c nullptr.
  mutable std::vector<std::atomic<const double*>> published_;
  /// Per row: held while its weights are computed.
  mutable std::vector<std::mutex> rowMutexes_;
  /// Number of computed rows.
  mutable std::atomic<size_t> nComputedRows_{0};
};

}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
