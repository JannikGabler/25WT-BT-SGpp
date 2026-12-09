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
#include <limits>
#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <sgpp/combigrid/grids/tensor_grid_view.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/mi_set.hpp>
#include <sgpp/combigrid/miscellaneous/sparse_grid_nodes/sparse_grid_nodes_handler.hpp>
#include <sgpp/combigrid/node_storage/node_storage.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <vector>

namespace sgpp {
namespace combigrid {

/**
 * @brief The multi-index set of a refinement call and the nodes of its tensor grids, as the
 * indicator sees them (passed to every @c DimAdaptRefIndicator hook; constructed by the engine).
 *
 * The set is the downwards-closed set the call works on: every multi-index of the grid's closure
 * plus the candidates added so far, numbered @c 0 ... @ref nMI() - 1 (the numbering is the call's
 * own: it differs from the grid's tensor-grid indices and between calls; keep per-multi-index
 * data across calls keyed by content, e.g. in a @c misc::dim_adapt_ref::MIRecordMap).
 *
 * - Every multi-index of the set has a tensor grid (@ref getDomainTensorGrid), also those with
 *   coefficient 0 and candidates the grid does not have yet; its nodes are the grid's regular
 *   nodes (as a @c SparseGrid has them), from the grid's node storage.
 * - Views (levels, tensor grids) are valid until the engine continues after the hook returns
 *   (adding multi-indices may move them).
 * - All member functions are const and may be called concurrently (e.g. from the threads of a
 *   parallel batch computation).
 */
class DimAdaptRefContext {
 public:
  /// Returned by the lookups if the multi-index is absent.
  static constexpr size_t NOT_FOUND = std::numeric_limits<size_t>::max();

  /**
   * @brief Constructs the view (by the refinement engine; all arguments must outlive it).
   * @param coreAttributes Core attributes of the grid.
   * @param set            The multi-index set with its coefficients.
   * @param active         Per multi-index: whether it is active (candidate for refinement).
   * @param nodes          Nodes of every (dimension, level) of the set (regular nodes).
   * @param pointCounts    Per multi-index: the number of grid points of its tensor grid.
   */
  DimAdaptRefContext(const SGCoreAttributes& coreAttributes, const misc::dim_adapt_ref::MISet& set,
                     const std::vector<uint8_t>& active, const misc::SGNodesHandler& nodes,
                     const std::vector<size_t>& pointCounts) noexcept
      : coreAttributes_(coreAttributes),
        set_(set),
        active_(active),
        nodeHandler_(nodes),
        pointCounts_(pointCounts) {}

  /// @name The grid
  /// @{

  /// @brief Returns the dimensionality.
  size_t nDim() const noexcept { return set_.nDim(); }

  /// @brief Returns the core attributes of the grid (domain, node families, counts, offset).
  const SGCoreAttributes& getCoreAttributes() const noexcept { return coreAttributes_; }

  /// @brief Returns the node storage of the grid.
  NodeStorage& getNodeStorage() const noexcept { return nodeHandler_.storage(); }

  /// @}

  /// @name The multi-index set
  /// @{

  /// @brief Returns the number of multi-indices of the set.
  size_t nMI() const noexcept { return set_.size(); }

  /// @brief Returns multi-index @p idx (dense view).
  LvlMIView getLevels(size_t idx) const noexcept { return set_.levels(toIdx(idx)); }

  /// @brief Returns the current combination coefficient of multi-index @p idx.
  CTCoeffType getCoefficient(size_t idx) const noexcept { return set_.coefficient(toIdx(idx)); }

  /// @brief Returns whether multi-index @p idx is active (a candidate for refinement).
  bool isActive(size_t idx) const noexcept { return active_[idx] != 0; }

  /// @brief Returns the number of grid points of the tensor grid of multi-index @p idx.
  size_t nGP(size_t idx) const noexcept { return pointCounts_[idx]; }

  /// @brief Returns the index of @p mi, or @ref NOT_FOUND.
  size_t find(LvlMIView mi) const noexcept;

  /// @brief Returns the index of multi-index @p idx minus the unit vector of @p dim, or
  /// @ref NOT_FOUND (also at level 0). O(nnz).
  size_t backwardNeighbour(size_t idx, size_t dim) const noexcept;

  /// @brief Returns the index of multi-index @p idx plus the unit vector of @p dim, or
  /// @ref NOT_FOUND. O(nnz).
  size_t forwardNeighbour(size_t idx, size_t dim) const noexcept;

  /// @}

  /// @name Tensor grids
  /// @{

  /// @brief Returns the tensor grid of multi-index @p idx with its nodes in domain coordinates
  /// (the points at which the operators evaluate the source function).
  TensorGridView getDomainTensorGrid(size_t idx) const noexcept {
    return TensorGridView(getLevels(idx), nodeHandler_.firstSlotOfDim().data(),
                          nodeHandler_.domainSlots().data(), &nodeHandler_);
  }

  /// @brief Returns the tensor grid of multi-index @p idx with its nodes on the unit interval
  /// (for weights, as the operators compute them).
  TensorGridView getUnitTensorGrid(size_t idx) const noexcept {
    return TensorGridView(getLevels(idx), nodeHandler_.firstSlotOfDim().data(),
                          nodeHandler_.unitSlots().data(), &nodeHandler_);
  }

  /// @}

  /// @name Internal access (for helpers such as @c misc::dim_adapt_ref::MIRecordMap)
  /// @{

  /// @brief Returns the set (sparse keys, hashes, dense levels, coefficients).
  const misc::dim_adapt_ref::MISet& getMISet() const noexcept { return set_; }

  /// @brief Returns the nodes of the set's (dimension, level) pairs.
  const misc::SGNodesHandler& getSGNodesHandler() const noexcept { return nodeHandler_; }

  /// @}

 private:
  static uint32_t toIdx(const size_t idx) noexcept { return static_cast<uint32_t>(idx); }

  const SGCoreAttributes& coreAttributes_;   ///< Of the grid.
  const misc::dim_adapt_ref::MISet& set_;    ///< The multi-index set.
  const std::vector<uint8_t>& active_;       ///< Per multi-index: active.
  const misc::SGNodesHandler& nodeHandler_;  ///< Nodes of the set (with headroom).
  const std::vector<size_t>& pointCounts_;   ///< Per multi-index: grid points.
};

}  // namespace combigrid
}  // namespace sgpp
