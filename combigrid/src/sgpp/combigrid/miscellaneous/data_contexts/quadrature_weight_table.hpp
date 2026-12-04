// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file quadrature_weight_table.hpp
 * @brief The 1D quadrature weights of a sparse grid, one list per distinct (unit node line,
 * boundary choice) of the grid, computed on first use and shared by all threads of a quadrature
 * call.
 */
#pragma once

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <mutex>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/quadrature_rule.hpp>
#include <sgpp/combigrid/tools/parallel/parallel_exception_capture.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace misc {

/**
 * @brief The 1D quadrature weights of the (dimension, level) pairs of a @c SparseGrid.
 *
 * The weights of a tensor grid in dimension @f$k@f$ depend only on the quadrature rule of
 * dimension @f$k@f$ and the number of nodes of level @f$\ell_k@f$, i.e. on the unit node line of
 * @f$(k, \ell_k)@f$ and on whether its boundary nodes belong to the level (the line determines
 * the node family and the counts; @c misc::SGNodesHandler): (dimension, level) pairs with the same
 * unit line and boundary choice, also of different dimensions, have the same weights. The table
 * therefore holds one weight list ("row") per distinct (unit line, boundary choice),
 * @c getQuadRule(n, includeBoundary)->genWeightsInplace for the @c n nodes of the row (bitwise the
 * weights of the rule; @c includeBoundary iff the level is at least the boundary level offset), on
 * the unit interval (the domain volume is applied by the operator).
 *
 * A row is computed once, by the thread that requests it first, which also allocates it; threads
 * that need it meanwhile wait for it. Rows are requested on their first use (@ref weights) or all
 * at once by the threads of a parallel region (@ref computeAllRows), the largest first, so that
 * the most expensive rows (Clenshaw-Curtis weights by FFT for many nodes) start before the tensor
 * grids that need them. @ref weights and @ref computeAllRows may be called concurrently; the
 * weights do not depend on the thread or the order that computes them.
 */
class QuadWeightTable {
 public:
  /**
   * @brief Constructs the table of @p sparseGrid with all rows not yet computed; obtains the
   * quadrature rule of every row.
   * @param sparseGrid Sparse grid; must outlive the table (whose rows are found through the node
   * slots of the grid).
   */
  explicit QuadWeightTable(const SparseGrid& sparseGrid);

  QuadWeightTable(const QuadWeightTable&) = delete;
  QuadWeightTable& operator=(const QuadWeightTable&) = delete;

  // TODO: Change to return a std::span instead of a double*?
  /**
   * @brief Returns the first of the 1D quadrature weights of (dimension @p dim, level @p lvl),
   * one per node of the level (in the order of the nodes); computes them on the first call.
   * Thread-safe.
   */
  const double* weights(size_t dim, LvlType lvl) const;

  /**
   * @brief Computes all rows not computed yet, the rows with the most nodes first, distributed
   * dynamically over the threads of the innermost enclosing OpenMP parallel region.
   *
   * An orphaned worksharing loop without barrier: every thread of the region must call it (outside
   * a parallel region, the calling thread computes all rows). A thread returns once every row is
   * computed or being computed by another thread; @ref weights then waits for the latter.
   *
   * Used by the quadrature on a @c SparseGrid before its tensor-grid loop.
   *
   * @param exceptions Captures an exception of a row (a quadrature rule or the allocation of the
   *                   row; the row stays uncomputed, a later request computes it again) and skips
   *                   the remaining rows; the caller rethrows it after the parallel region.
   */
  void computeAllRows(tools::parallel::ParallelExceptionCapture& exceptions) const;

  /**
   * @brief Returns the memory of the table in bytes once all rows are computed (the object, its
   * per-row bookkeeping and one double per node of every row). Independent of the rows computed
   * so far, so it may be called concurrently with @ref weights.
   */
  size_t memoryBytes() const noexcept;

 private:
  /// @brief Adds the rows of the (dimension, level) pairs of @p sparseGrid not seen yet and sets
  /// @ref rowOfSlot_.
  void addRows(const SparseGrid& sparseGrid);

  /// @brief Returns the weights of row @p row; computes them on the first call.
  const double* rowWeights(size_t row) const;

  /// @brief Computes the weights of row @p row once (see @ref weights) and returns them.
  const double* computeRow(size_t row) const;

  /// @brief Per dimension: the slot of level 0 in the node slots of the sparse grid.
  std::span<const size_t> firstSlotOfDim_;

  /// @brief Per unit node slot of the sparse grid ((dimension, level) pair): its row.
  std::vector<uint32_t> rowOfSlot_;

  /// @brief Per row: its number of nodes.
  std::vector<GPCntType> rowSizes_;

  /// @brief The rows, sorted by decreasing node count.
  std::vector<uint32_t> rowsBySize_;

  /// @brief Per row: its quadrature rule (non-owning).
  std::vector<const QuadRule*> rules_;

  /// @brief Per row: its weights (empty until computed).
  mutable std::vector<std::vector<double>> rows_;
  /// @brief Per row: the start of its weights once they are computed, else @c nullptr (lets
  /// @ref weights skip @ref onceFlags_ once a row is there).
  mutable std::vector<std::atomic<const double*>> published_;
  /// @brief Per row: guards its computation.
  mutable std::vector<std::once_flag> onceFlags_;
};

}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
