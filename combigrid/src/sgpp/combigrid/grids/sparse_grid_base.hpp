// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file sparse_grid_base.hpp
 * @brief Storage of the tensor grids shared by @c SparseGrid and @c DeltasSparseGrid.
 */
#pragma once

#include <cstddef>
#include <ranges>
#include <sgpp/combigrid/grids/cross_call_operator_data_info.hpp>
#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <sgpp/combigrid/grids/tensor_grid_view.hpp>
#include <sgpp/combigrid/miscellaneous/cross_call_operator_data_cache/cross_call_operator_data_cache.hpp>
#include <sgpp/combigrid/miscellaneous/iterators/tensor_grid_ct_data_iterator.hpp>
#include <sgpp/combigrid/miscellaneous/sparse_grid_nodes/sparse_grid_nodes_handler.hpp>
#include <sgpp/combigrid/miscellaneous/tensor_grid/tensor_grid_combination_technique_data_view.hpp>
#include <sgpp/combigrid/node_storage/node_storage.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <utility>
#include <vector>

namespace sgpp {
namespace combigrid {

/**
 * @brief Storage of the tensor grids of a combination-technique sparse grid (base class of
 * @c SparseGrid and @c DeltasSparseGrid).
 *
 * Besides the tensor grids, the grid stores a copy of the core attributes of the generation
 * instruction it was built from (@ref getCoreAttributes: domain, node families,
 * level-to-grid-point-count functions, boundary level offset), not the instruction itself: after
 * its construction the grid does not depend on the instruction (nor, for an @c MIVecSGGenInstr,
 * on its @c LvlMIVec).
 *
 * The tensor grids are stored as a struct of arrays:
 * - the level multi-indices of all tensor grids, contiguously (@ref getLevels, an @c LvlMIVec
 *   taken over from the generation of the multi-index set);
 * - the combination coefficients in one array (@ref getCoefficients);
 * - the 1D nodes once per (dimension, level), in domain coordinates (@ref getDomainNodes) and on
 *   the unit interval (@ref getUnitNodes), for the levels @f$0, \ldots,@f$ @ref maxLvl of every
 *   dimension: the nodes of tensor grid @f$\vec{\ell}@f$ in dimension @f$k@f$ are those of
 *   @f$(k, \ell_k)@f$, the number of grid points per dimension follows from them. The source
 *   function is evaluated at the domain coordinates; the operators compute their weights
 *   (quadrature weights, basis values, the interpolation cell) on @f$[0,1]^d@f$, from the unit
 *   nodes.
 *
 * The nodes are not copies of the grid's own: they live in shared 1D node lines (@c NodeLine) of
 * a @c NodeStorage (@ref getNodeStorage; by default the global one), which the grid obtains at
 * its construction and holds until its destruction. Grids with the same node family, counts and
 * interval share these lines (also a @c SparseGrid and a @c DeltasSparseGrid at the levels where
 * their node lists coincide, and grids with different boundary level offsets); on the unit
 * interval @f$[0, 1]@f$ the domain nodes are the unit nodes (the same memory). A custom
 * @c NodeStorage must outlive the grids that use it.
 *
 * Tensor grid @c i is accessed as a @c TensorGridCTDataView (level multi-index, coefficient,
 * @c TensorGridView), with its nodes either in domain coordinates or on the unit interval: every
 * accessor names the coordinates it uses, there is no default. By index
 * (@ref getDomainTensorGrid(size_t) const "getDomainTensorGrid(i)",
 * @ref getUnitTensorGrid(size_t) const "getUnitTensorGrid(i)"), by level multi-index, or by
 * iterating one of the two ranges (<tt>for (const auto& tgData : grid.domainTensorGrids())</tt>,
 * @ref unitTensorGrids). Both variants of a tensor grid have the same level multi-index,
 * coefficient and grid-point counts. The views refer to the storage of the grid and point into its
 * node lines: they are valid as long as the grid exists.
 */
class SparseGridBase {
 public:
  using const_iterator = misc::TensorGridCTDataIterator;  ///< Iterator over the tensor grids.
  /// Range of the tensor grids (random access: @c begin, @c end, @c size, @c operator[]).
  using TensorGridRange = std::ranges::subrange<const_iterator>;

  /// @name Getters
  /// @{

  /// @brief Returns the spatial dimensionality.
  size_t nDim() const noexcept { return nDim_; }

  /**
   * @brief Returns the grid-defining core attributes (domain, node families,
   * level-to-grid-point-count functions, boundary level offset): a copy of those of the
   * generation instruction the grid was built from.
   */
  const SGCoreAttributes& getCoreAttributes() const noexcept { return coreAttributes_; }

  /// @brief Returns the number of tensor grids.
  size_t nTG() const noexcept { return coefficients_.size(); }

  /**
   * @brief Returns the @p idx -th tensor grid (with its level multi-index and combination
   * coefficient) with its nodes in domain coordinates, as a view into the grid.
   */
  TensorGridCTDataView getDomainTensorGrid(size_t idx) const noexcept {
    return domainTensorGrids()[static_cast<std::ptrdiff_t>(idx)];
  }

  /**
   * @brief Returns the @p idx -th tensor grid (with its level multi-index and combination
   * coefficient) with its nodes on the unit interval, as a view into the grid.
   */
  TensorGridCTDataView getUnitTensorGrid(size_t idx) const noexcept {
    return unitTensorGrids()[static_cast<std::ptrdiff_t>(idx)];
  }

  /**
   * @brief Returns an iterator into @ref domainTensorGrids to the tensor grid with level
   * multi-index @p mi.
   *
   * @param mi Level multi-index to search for.
   * @return Iterator to the matching tensor grid, or <tt>domainTensorGrids().end()</tt>.
   * @note Linear search (@c O(nTG)); avoid in hot loops.
   */
  const_iterator getDomainTensorGrid(const LvlMIView& mi) const noexcept;

  /**
   * @brief Returns an iterator into @ref unitTensorGrids to the tensor grid with level
   * multi-index @p mi.
   *
   * @param mi Level multi-index to search for.
   * @return Iterator to the matching tensor grid, or <tt>unitTensorGrids().end()</tt>.
   * @note Linear search (@c O(nTG)); avoid in hot loops.
   */
  const_iterator getUnitTensorGrid(const LvlMIView& mi) const noexcept;

  /// @brief Returns the tensor grids with their nodes in domain coordinates, in their order.
  TensorGridRange domainTensorGrids() const noexcept {
    return tensorGrids(nodeHandler_.domainSlots());
  }

  /// @brief Returns the tensor grids with their nodes on the unit interval, in their order.
  TensorGridRange unitTensorGrids() const noexcept { return tensorGrids(nodeHandler_.unitSlots()); }

  /// @brief Returns the level multi-indices of the tensor grids, in the order of the tensor grids.
  const LvlMIVec& getLevels() const noexcept { return levels_; }

  /// @brief Returns the combination coefficients of the tensor grids, in their order.
  std::span<const CTCoeffType> getCoefficients() const noexcept { return coefficients_; }

  /**
   * @brief Returns the 1D nodes of (dimension @p dim, level @p lvl) in domain coordinates (in
   * ascending order; the coordinates at which the operators evaluate the source function).
   * @param dim Dimension in @c [0, nDim()).
   * @param lvl Level in @c [0, maxLvl(dim)].
   * @return View into the node line of the grid, valid as long as the grid exists.
   */
  std::span<const double> getDomainNodes(const size_t dim, const LvlType lvl) const noexcept {
    return nodeHandler_.domainNodes(dim, lvl);
  }

  /**
   * @brief Returns the 1D nodes of (dimension @p dim, level @p lvl) on the unit interval (in
   * ascending order; as the node family of the dimension generates them).
   * @param dim Dimension in @c [0, nDim()).
   * @param lvl Level in @c [0, maxLvl(dim)].
   * @return View into the node line of the grid, valid as long as the grid exists.
   */
  std::span<const double> getUnitNodes(const size_t dim, const LvlType lvl) const noexcept {
    return nodeHandler_.unitNodes(dim, lvl);
  }

  /// @brief Returns the number of 1D nodes of (dimension @p dim, level @p lvl) (the same in both
  /// coordinates).
  GPCntType nNodes(const size_t dim, const LvlType lvl) const noexcept {
    return nodeHandler_.nNodes(dim, lvl);
  }

  /// @brief Returns the maximum level of dimension @p dim over the tensor grids (0 if there are
  /// none): the grid has the nodes of the levels 0, ..., maxLvl(dim).
  LvlType maxLvl(const size_t dim) const noexcept { return nodeHandler_.maxLvl(dim); }

  /// @brief Returns the node storage the grid obtained its node lines from (and queries later
  /// node lines from, e.g. for operator data).
  NodeStorage& getNodeStorage() const noexcept { return nodeHandler_.storage(); }

  /// @brief Returns the nodes of the grid (lines and slots); internal to the operators.
  const misc::SGNodesHandler& getSGNodesHandler() const noexcept { return nodeHandler_; }

  /// @brief Returns the maximum number of grid points of a tensor grid.
  size_t getMaxTGGPCnt() const noexcept { return maxTGGPCnt_; }

  /// @brief Returns the maximum of @f$\sum_k n_k@f$ (the sum of the per-dimension grid-point
  /// counts) over the tensor grids.
  size_t getMaxTGSumOverGPCntsPerDim() const noexcept { return maxTGSumOverGPCntsPerDim_; }

  /**
   * @brief Returns the indices of the tensor grids, largest first; internal to the operators.
   *
   * The operators hand out their per-tensor-grid work to the threads in this order (load
   * balance); every tensor grid writes its result to its own index, so the order does not change
   * the results. Sorted by decreasing size class of the number of grid points (sizes within a
   * factor of 1.125 share a class), in index order within a class; the tensor grids with fewer
   * than 1/4096 of all grid points share the last class
   * (@c constants::sparse_grid_storage::SMALL_TG_POINT_SHARE_DIVISOR); see
   * tools/sparse_grid/tensor_grid_processing_order.hpp. Computed with the grid.
   */
  std::span<const size_t> getTGProcessingOrder() const noexcept { return tgProcessingOrder_; }

  /**
   * @brief Returns the cross-call operator data cache of the grid (see
   * @ref getCrossCallOperatorDataCacheEntries); internal to the operators.
   */
  misc::CrossCallOperatorDataCache& getCrossCallOperatorDataCache() const noexcept {
    return crossCallOperatorDataCache_;
  }

  /// @}

  /// @name Cross-call operator data cache
  /// Query-independent data that operators build for this grid and keep for their later calls.
  /// An operator stores and reuses such data only if its options ask for it
  /// (@c useCrossCallOperatorDataCache; the default depends on the operator, see its
  /// documentation): the indices of @c interpolate and @c interpolateLinear on a
  /// @c DeltasSparseGrid (default: kept), the weight tables of @c quadrature (default: not kept).
  /// Results do not depend on whether the data is reused. The cache belongs to this grid object
  /// (grids are not copyable) and is ignored by @ref operator==. All methods are thread-safe,
  /// also concurrently with operator calls on the grid.
  /// @{

  /**
   * @brief Removes all data from the cross-call operator data cache: frees its memory and makes
   * the next operator call that uses the cache build its data anew.
   *
   * Operator calls running concurrently keep the data they use until they return; data whose
   * build started before the clear is not stored.
   */
  void clearCrossCallOperatorDataCache() const;

  /**
   * @brief Returns the descriptions of the entries of the cross-call operator data cache (which
   * operator stored what, under which reuse conditions, and its memory), in the order of their
   * creation.
   */
  std::vector<CrossCallOperatorDataInfo> getCrossCallOperatorDataCacheEntries() const;

  /// @brief Returns the total memory of the cross-call operator data cache in bytes (the sum over
  /// @ref getCrossCallOperatorDataCacheEntries).
  size_t getCrossCallOperatorDataCacheBytes() const;

  /// @}

  /// @name Operators
  /// @{

  /**
   * @brief Order-insensitive content equality.
   *
   * Two sparse grids are considered equal if they have the same dimension, the same number of
   * tensor grids, and every tensor grid of @c *this (level multi-index, coefficient, counts and
   * domain nodes) is also present in @p other.
   *
   * @param other Sparse grid to compare against.
   * @return @c true if equal.
   * @note This operation is @c O(nTG^2) and should be used carefully.
   */
  bool operator==(const SparseGridBase& other) const;

  /// @}

 protected:
  /// @name Constructors
  /// @{

  /**
   * @brief Constructs the grid of the tensor grids @p mis: copies the core attributes, takes over
   * the level multi-indices and coefficients, obtains the nodes of all their (dimension, level)
   * pairs from @p nodeStorage and computes the cached maxima.
   *
   * @param coreAttributes Grid-defining attributes, e.g. those of a generation instruction
   *                       (copied; their dimensionality is that of the grid).
   * @param mis            Level multi-indices of the tensor grids and their combination
   *                       coefficients (moved in).
   * @param deltaNodes     Whether the nodes of a level are its delta nodes
   *                       (@c DeltasSparseGrid) or its regular nodes (@c SparseGrid).
   * @param nodeStorage    Storage of the node lines; must outlive the grid.
   */
  SparseGridBase(const SGCoreAttributes& coreAttributes,
                 std::pair<LvlMIVec, std::vector<CTCoeffType>> mis, bool deltaNodes,
                 NodeStorage& nodeStorage);

  /// @}

 private:
  /// @brief Returns the tensor grids with the nodes of @p slots (one of the two slot arrays).
  TensorGridRange tensorGrids(const std::span<const std::span<const double>> slots) const noexcept {
    const const_iterator first(levels_.data(), coefficients_.data(), nDim_,
                               nodeHandler_.firstSlotOfDim().data(), slots.data(), &nodeHandler_,
                               0);
    return {first, first + static_cast<std::ptrdiff_t>(nTG())};
  }

  /// @brief Returns the iterator to the tensor grid with level multi-index @p mi in @p range.
  static const_iterator findTensorGrid(TensorGridRange range, const LvlMIView& mi) noexcept;

  /// @brief Computes @ref getMaxTGGPCnt, @ref getMaxTGSumOverGPCntsPerDim and
  /// @ref getTGProcessingOrder.
  void computeMetaValues();

  const size_t nDim_;                      ///< Spatial dimensionality (fixed at construction).
  const SGCoreAttributes coreAttributes_;  ///< See @ref getCoreAttributes.
  LvlMIVec levels_;                        ///< Level multi-indices of the tensor grids.
  std::vector<CTCoeffType> coefficients_;  ///< Combination coefficients of the tensor grids.
  misc::SGNodesHandler nodeHandler_;       ///< Nodes per (dimension, level), unit and domain.

  size_t maxTGGPCnt_ = 0;                  ///< See @ref getMaxTGGPCnt.
  size_t maxTGSumOverGPCntsPerDim_ = 0;    ///< See @ref getMaxTGSumOverGPCntsPerDim.
  std::vector<size_t> tgProcessingOrder_;  ///< See @ref getTGProcessingOrder.

  /// Operator data kept across calls (see @ref getCrossCallOperatorDataCacheEntries). Declared
  /// last: destroyed first, its data may refer to the members above.
  mutable misc::CrossCallOperatorDataCache crossCallOperatorDataCache_;
};

}  // namespace combigrid
}  // namespace sgpp
