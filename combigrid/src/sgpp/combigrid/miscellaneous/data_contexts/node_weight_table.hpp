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
#include <memory>
#include <mutex>
#include <sgpp/combigrid/grids/sparse_grid_base.hpp>
#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/node_weight_funcs.hpp>
#include <sgpp/combigrid/miscellaneous/sparse_grid_nodes/sparse_grid_node_handler.hpp>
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
 * different dimensions, share one list ("row"), unless their dimensions have different weight
 * functions (@c NodeWeightFuncs).
 *
 * The storage of all rows is allocated in advance (one block, not initialized); a row is computed
 * once, by the thread that requests it first, and threads that need it meanwhile wait for it. Rows
 * are requested on their first use (@ref weights) or all at once by the threads of a parallel
 * region (@ref computeAllRows), the largest first, so that the most expensive rows start before the
 * tensor grids that need them. Both may be called concurrently; the weights do not depend on the
 * thread or the order that computes them.
 *
 * If the weight function throws, the exception reaches the requesting thread, the row stays
 * uncomputed and the next request computes it again (also one that was waiting).
 *
 * A table of an operator call is made for one grid. A table that is kept while levels are added
 * (e.g. by an indicator of the dimension-adaptive refinement) starts empty and grows with @ref
 * extend.
 */
class NodeWeightTable {
 public:
  /// Computes the weights of a row.
  using WeightFunc = NodeWeightFuncs::Func;

  /**
   * @brief Constructs a table without (dimension, level) pairs.
   * @param weightFuncs Compute the weights of the rows; e.g. one function for all dimensions.
   */
  explicit NodeWeightTable(NodeWeightFuncs weightFuncs);

  /**
   * @brief Constructs the table of @p sg with all rows not yet computed.
   * @param sg          Sparse grid of either type; its node cache must outlive the table.
   * @param weightFuncs Compute the weights of the rows; e.g. one function for all dimensions.
   */
  NodeWeightTable(const SparseGridBase& sg, NodeWeightFuncs weightFuncs);

  /// @brief A copy has the weight functions only and starts empty (the rows are recomputed on
  /// demand): it makes the owner of a growing table copyable.
  NodeWeightTable(const NodeWeightTable& other) : NodeWeightTable(other.weightFuncs_) {}
  /// @brief See the copy constructor.
  NodeWeightTable& operator=(const NodeWeightTable& other);

  /**
   * @brief Adds the (dimension, level) pairs of @p nodeHandler the table does not have yet; no-op
   * if it has all of them.
   *
   * Computed rows are taken over: their weights are neither computed again nor moved. Rows not
   * computed yet take their nodes, if they need them, from the node cache of the latest call; so
   * the caches of earlier calls need not exist any longer.
   *
   * @warning Not thread-safe: must not run concurrently with any other function of the table.
   *
   * @param coreAttributes Node families, counts and boundary choices; the same in all calls (else
   *                       @ref clear before).
   * @param nodeHandler    Provides the levels of every dimension and the node cache.
   */
  void extend(const SGCoreAttributes& coreAttributes, const SGNodeHandler& nodeHandler);

  /// @brief Drops all (dimension, level) pairs and rows. Not thread-safe.
  void clear() noexcept;

  /**
   * @brief Returns the weights of (dimension @p dim, level @p lvl), one per regular node of the
   * level in the order of the nodes; computes them on the first call. Thread-safe.
   * @throws whatever the weight function throws.
   */
  std::span<const double> weights(const size_t dim, const LvlType lvl) const {
    return weightsOfSlot(firstSlotOfDim_[dim] + lvl);
  }

  /// @brief Returns the weights of the node slot @p slot (@c SGNodeHandler::slotIdx) of the grid
  /// the table was constructed for; see @ref weights.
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
   * @brief Computes all rows not computed yet by the calling thread, the rows with the most nodes
   * first. For serial code (also inside a caller's parallel region, where the worksharing loop of
   * @ref computeAllRows would bind to that region).
   * @throws whatever the weight function throws (the remaining rows stay uncomputed).
   */
  void computeAllRowsSerially() const;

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
  /// @brief Returns the number of levels of dimension @p dim the table has.
  size_t nLvls(const size_t dim) const noexcept {
    return firstSlotOfDim_.empty() ? 0 : firstSlotOfDim_[dim + 1] - firstSlotOfDim_[dim];
  }

  /// @brief Adds the missing slots; new node sets are appended to @ref nodeSets_.
  void addSlots(const SGCoreAttributes& coreAttributes, const SGNodeHandler& nodeHandler);

  /// @brief Returns the row of @p set with the weight function number @p func (appended if there is
  /// none).
  uint32_t rowOfSet(const NodeSet& set, uint32_t func);

  /// @brief Returns the number of the weight function of row @p row.
  uint32_t funcOfRow(const size_t row) const noexcept {
    return funcOfRow_.empty() ? 0 : funcOfRow_[row];
  }

  /// @brief Allocates the storage and the bookkeeping of the rows without them.
  void setUpNewRows();

  /// @brief Makes the rows not computed yet take their nodes from @p nodeCache.
  void setNodeCacheOfOpenRows(NodeCache& nodeCache);

  /// @brief Returns the weights of row @p row; computes them on the first call.
  std::span<const double> rowWeights(const size_t row) const {
    const double* const published = published_[row].load(std::memory_order_acquire);
    return {(published != nullptr) ? published : computeRow(row), nodeSets_[row].size()};
  }

  /// @brief Computes the weights of row @p row unless another thread did, and returns them.
  const double* computeRow(size_t row) const;

  /// Compute the weights of the rows.
  NodeWeightFuncs weightFuncs_;
  /// Per dimension: the slot of level 0; last entry: the number of slots. Dimension-major, as the
  /// node slots of a grid.
  std::vector<size_t> firstSlotOfDim_;
  /// Per slot ((dimension, level) pair): its row.
  std::vector<uint32_t> rowOfSlot_;
  /// Per row: its node set (never asked for its nodes, so it holds none).
  std::vector<NodeSet> nodeSets_;
  /// Per row: the number of its weight function; empty if all dimensions have the same.
  std::vector<uint32_t> funcOfRow_;
  /// The rows, sorted by decreasing node count.
  std::vector<uint32_t> rowsBySize_;
  /// Per row: the start of its weights in a block of @ref blocks_.
  std::vector<double*> rowStart_;
  /// The weights (written once per row, under its mutex): one block per call that added rows.
  std::vector<std::unique_ptr<double[]>> blocks_;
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
