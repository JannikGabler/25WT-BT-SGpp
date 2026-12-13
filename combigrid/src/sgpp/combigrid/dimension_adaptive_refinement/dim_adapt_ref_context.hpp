// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file dim_adapt_ref_context.hpp
 * @brief Read-only view of the state of a dimension-adaptive refinement call, as an indicator
 * sees it.
 */
#pragma once

#include <cstddef>
#include <cstdint>
#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <sgpp/combigrid/grids/tensor_grid_view.hpp>
#include <sgpp/combigrid/miscellaneous/sparse_grid_nodes/sparse_grid_node_handler.hpp>
#include <sgpp/combigrid/multiindices/ct_coeff_mi_closure.hpp>
#include <sgpp/combigrid/node_storage/node_storage.hpp>
#include <span>

namespace sgpp {
namespace combigrid {

/**
 * @brief The multi-index set of a refinement call, its state and the nodes of its tensor grids,
 * as the indicator sees them (passed to every @c DimAdaptRefIndicator hook; built by the engine).
 *
 * - @ref closure is the downwards-closed set the call works on: every multi-index of the grid's
 *   closure plus the candidates added so far, numbered @c 0 ... <tt>closure.size() - 1</tt> (the
 *   call's own numbering: it differs from the grid's tensor-grid indices and between calls; keep
 *   per-multi-index data across calls keyed by content, e.g. in a
 *   @c misc::dim_adapt_ref::MIRecordMap). Its lookups (@c find, @c forwardNeighbour,
 *   @c backwardNeighbour), coefficients and hashes are the indicator's.
 * - Every multi-index has a tensor grid (@ref getDomainTensorGrid), also those with coefficient 0
 *   and candidates the grid does not have yet; its nodes are the grid's regular nodes (as a
 *   @c SparseGrid has them), from the grid's node storage.
 * - Valid during the hook it is passed to (the engine adds multi-indices afterwards, which moves
 *   the views). Everything may be read concurrently (e.g. by the threads of a parallel batch).
 *
 * @code
 * const LvlMIView mi = context.closure.getMI(idx);
 * if (context.active[idx] != 0 && context.nGP[idx] < 1000) { ... }
 * const TensorGridView tg = context.getDomainTensorGrid(idx);
 * @endcode
 */
struct DimAdaptRefContext {
  /// Core attributes of the grid (domain, node families, counts, boundary offset).
  const SGCoreAttributes& coreAttributes;
  /// The multi-index set with its coefficients.
  const CTCoeffMIClosure& closure;
  /// Regular nodes of every (dimension, level) of the set.
  const misc::SGNodeHandler& nodeHandler;
  /// Per multi-index: 1 if it is active (a candidate for refinement), else 0.
  std::span<const uint8_t> active;
  /// Per multi-index: the number of grid points of its tensor grid (the largest @c size_t if the
  /// product overflows).
  std::span<const size_t> nGP;

  /// @brief Returns the tensor grid of multi-index @p idx with its nodes in domain coordinates
  /// (the points at which the operators evaluate the source function).
  TensorGridView getDomainTensorGrid(const size_t idx) const noexcept {
    return TensorGridView(closure.getMI(idx), nodeHandler.firstSlotOfDim().data(),
                          nodeHandler.domainSlots().data(), &nodeHandler);
  }

  /// @brief Returns the tensor grid of multi-index @p idx with its nodes on the unit interval
  /// (for weights, as the operators compute them).
  TensorGridView getUnitTensorGrid(const size_t idx) const noexcept {
    return TensorGridView(closure.getMI(idx), nodeHandler.firstSlotOfDim().data(),
                          nodeHandler.unitSlots().data(), &nodeHandler);
  }

  /// @brief Returns the node storage of the grid.
  NodeStorage& getNodeStorage() const noexcept { return nodeHandler.storage(); }
};

}  // namespace combigrid
}  // namespace sgpp
