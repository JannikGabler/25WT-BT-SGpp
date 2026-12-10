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
#include <sgpp/combigrid/grids/tensor_grid_selection.hpp>
#include <sgpp/combigrid/grids/tensor_grid_view.hpp>
#include <sgpp/combigrid/miscellaneous/cross_call_operator_data_cache/cross_call_operator_data_cache.hpp>
#include <sgpp/combigrid/miscellaneous/iterators/tensor_grid_ct_data_iterator.hpp>
#include <sgpp/combigrid/miscellaneous/sparse_grid_nodes/sparse_grid_nodes_handler.hpp>
#include <sgpp/combigrid/miscellaneous/tensor_grid/tensor_grid_combination_technique_data_view.hpp>
#include <sgpp/combigrid/multiindices/ct_coeff_mi_closure.hpp>
#include <sgpp/combigrid/node_storage/node_storage.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <utility>
#include <vector>

namespace sgpp {
namespace combigrid {

/**
 * @brief Storage of the tensor grids of a combination-technique sparse grid: the common base of
 * @c SparseGrid and @c DeltasSparseGrid.
 *
 * A sparse grid of the combination technique is a list of tensor grids, each given by its level
 * multi-index @f$\vec{\ell}@f$ and its combination coefficient @f$c_{\vec{\ell}}@f$; the operators
 * combine their per-tensor-grid results as @f$\sum_{\vec{\ell}} c_{\vec{\ell}}\, f_{\vec{\ell}}@f$.
 * This class stores the whole downwards closure of the tensor grids with their coefficients (a
 * @c CTCoeffMIClosure, @ref getCTCoeffMIClosure) and the 1D nodes, gives read-only access to them
 * and keeps the data the operators derive from them. Both grid types store the same multi-indices
 * and differ in the kind of their nodes and in the tensor grids their operators use (the default
 * selection, see <b>Selections</b>): @c SparseGrid combines the tensor grids with a non-zero
 * coefficient on their regular nodes, @c DeltasSparseGrid uses every multi-index of the closure
 * with its delta nodes. The base knows neither the kind of the nodes nor the default selection:
 * each grid type decides both (@ref assignTensorGrids and the constructor, see <b>Implementing a
 * grid type</b>). The public interface is read-only; grids are neither copyable nor movable.
 *
 * <b>Selections.</b> The accessors that cover several tensor grids (@ref nTG, the ranges
 * @ref domainTensorGrids / @ref unitTensorGrids, @ref getTensorGridMIs, @ref getCoefficients,
 * the lookups by multi-index) come in two forms: without a selection they cover the grid type's
 * default (@ref getDefaultTGSelection: those its operators use), with a @c TGSelection they cover
 * the tensor grids with a non-zero coefficient (@c TGSelection::NonZeroCoeff) or the whole closure
 * (@c TGSelection::All). The tensor grids with a non-zero coefficient come first, so an index
 * means the same tensor grid in both selections; the accessors by index take any index below
 * <tt>nTG(TGSelection::All)</tt>.
 *
 * @code
 * const SparseGrid grid(genInstr);
 * for (const auto& tgData : grid.domainTensorGrids()) { ... }  // the combined tensor grids
 * const LvlMIVecView all = grid.getTensorGridMIs(TGSelection::All);  // + those with c = 0
 * @endcode
 *
 * <b>Order of the tensor grids.</b> The tensor grids with a non-zero coefficient come first, then
 * those with coefficient 0 (@c CTCoeffMIClosure::sortTensorGrids). Each part is stored and
 * processed largest first: first those with at least 1/4096 of the part's grid points, by
 * decreasing number of grid points (@c
 * constants::sparse_grid_storage::SMALL_TG_POINT_SHARE_DIVISOR). Then the others in increasing
 * order of @f$|\vec{\ell}|_1@f$ and, within a sum, lexicographically (dimension 0 most
 * significant). Ties are in the same order. The order depends only on the multi-indices, their
 * coefficients and the node counts, not on how the grid was built (complete, from a multi-index
 * vector, refined) or on the order the multi-indices were passed in: grids of the same tensor grids
 * store them in the same sequence. Indices are not stable across changes (e.g. refinement).
 *
 * <b>Contents.</b> The grid stores, as a struct of arrays:
 * - a copy of the core attributes of the generation instruction it was built from
 *   (@ref getCoreAttributes: domain, node families, level-to-grid-point-count functions, boundary
 *   level offset), not the instruction itself: after its construction the grid depends neither on
 *   the instruction nor, for an @c MIVecSGGenInstr, on its @c LvlMIVec;
 * - the downwards closure of the tensor grids (@ref getCTCoeffMIClosure): the level multi-indices
 *   of all tensor grids, contiguously, in the order above (@ref getTensorGridMIs), their
 *   combination coefficients in the same order (@ref getCoefficients), and a hash index of the
 *   multi-indices, built at the first lookup by multi-index (or refinement);
 * - the 1D nodes of every (dimension, level) pair (see <b>Nodes</b>);
 * - values the operators derive from the tensor grids (@ref getMaxTGGPCnt,
 *   @ref getMaxTGSumOverGPCntsPerDim), computed whenever the tensor grids are assigned;
 * - the cross-call operator data cache: data the operators build for this grid and reuse in later
 *   calls (@ref getCrossCallOperatorDataCacheEntries, @ref clearCrossCallOperatorDataCache).
 *
 * <b>Nodes.</b> The nodes of tensor grid @f$\vec{\ell}@f$ in dimension @f$k@f$ depend only on
 * @f$(k, \ell_k)@f$, so the grid keeps them once per (dimension, level) pair, for the levels
 * @f$0, \ldots,@f$ @ref maxLvl "maxLvl(k)" of every dimension and in two coordinates: on the unit
 * interval (@ref getUnitNodes) and mapped onto the domain (@ref getDomainNodes), with the same
 * count (@ref nNodes). The operators evaluate the source function at the domain nodes and compute
 * their weights (quadrature weights, basis values, the interpolation cell) on @f$[0,1]^d@f$ from
 * the unit nodes. The nodes are held by a @c misc::SGNodesHandler (@ref getSGNodesHandler,
 * internal to the operators): per (dimension, level) and coordinate kind a slot, i.e. a span into
 * a shared 1D node line (@c NodeLine) with the boundary nodes of the level included or not
 * (boundary level offset). The lines come from a @c NodeStorage (@ref getNodeStorage; by default
 * the global one, a custom one must outlive the grid); the handler holds the lines of its slots
 * as long as the grid uses them. A line is shared by all slots with the same node family, node
 * count and interval: across the dimensions of the grid and across grids (also grids with other
 * boundary level offsets, and a @c SparseGrid and a @c DeltasSparseGrid at the levels where their
 * node lists coincide); on @f$[0, 1]@f$ the domain nodes are the unit nodes (the same memory).
 *
 * <b>Access to the tensor grids.</b> Tensor grid @c i is accessed as a @c TensorGridCTDataView:
 * its level multi-index, its coefficient and a @c TensorGridView of its grid points (in dimension
 * @f$k@f$ the nodes of @f$(k, \ell_k)@f$). Every accessor names the coordinates of the nodes, there
 * is no default: by index (@ref getDomainTensorGrid(size_t) const "getDomainTensorGrid(i)",
 * @ref getUnitTensorGrid(size_t) const "getUnitTensorGrid(i)"), by level multi-index (a hash
 * lookup in the closure), or by iterating one of the two random-access ranges
 * (<tt>for (const auto& tgData : grid.domainTensorGrids())</tt>, @ref unitTensorGrids). Both
 * variants of a tensor grid have the same level multi-index, coefficient and grid-point counts.
 *
 * <b>Validity of views.</b> The tensor grid views, ranges and iterators, the spans returned by the
 * getters (also @ref getTensorGridMIs) and the closure (@ref getCTCoeffMIClosure) point into the
 * grid and its node lines: they are valid as long as the grid exists and its tensor grids are not
 * replaced. Replacing them (a non-const operation of a grid type: @ref assignTensorGrids,
 * refinement) invalidates all of them except the node spans (@ref getDomainNodes,
 * @ref getUnitNodes) of the (dimension, level) pairs the new tensor grids still have: node lines
 * never move, and the grid keeps holding them. The closure stays the same object. A
 * stand-alone copy (@c TensorGridCTDataView::toTensorGridCTData,
 * @c TensorGridView::toTensorGrid) holds its own handles of the node lines and stays valid after
 * the grid and its node storage are gone.
 *
 * <b>Thread safety.</b> All const member functions may be called concurrently, also while
 * operators run on the grid (the cross-call operator data cache and the closure's lazily built
 * index are synchronized). Replacing the tensor grids requires exclusive access.
 *
 * <b>Implementing a grid type</b> (derived classes).
 * - @ref assignTensorGrids is the only place where a grid type replaces its tensor grids: it
 *   checks the invariants of its type, builds the nodes of its kind for the closure from the
 *   grid's node storage (@c tools::sparse_grid_node_generation::genSGNodesHandler) and hands both
 *   to @ref setTensorGrids, which takes them over (sorted into the order above, so the closure may
 *   be in any order), recomputes the derived values and clears the cross-call operator data
 *   cache. An exception thrown before @ref setTensorGrids leaves the grid unchanged; one thrown
 *   later (only on allocation failure) leaves a grid that may only be destroyed or assigned again.
 *   An operation that grows the closure in place (refinement, through
 *   @ref getClosure) hands the new nodes to @ref tensorGridsUpdated instead.
 * - Every grid type has a protected constructor from <tt>(const SGCoreAttributes&,
 *   NodeStorage&)</tt> that leaves the grid without tensor grids and passes its default selection
 *   to the base. Its public constructors delegate to it and then call its own
 *   @ref assignTensorGrids (qualified).
 * - A grid type derived from another one overrides @ref assignTensorGrids, calls the parent's and
 *   then rebuilds its own state (if that throws, the grid may only be destroyed or assigned
 *   again). Its constructors must call the parent's protected constructor, i.e. pass the core
 *   attributes as <tt>static_cast<const SGCoreAttributes&>(genInstr)</tt>: passing the generation
 *   instruction itself selects the parent's public constructor, which already assigns the tensor
 *   grids, so they would be assigned twice (correct, but twice the work, without a warning).
 * - A grid without tensor grids (after that constructor) may only be assigned, destroyed or asked
 *   for @ref nDim, @ref nTG (0), @ref getCoreAttributes and @ref getNodeStorage.
 * - Meta values (@ref getMaxTGGPCnt, ...) cover the default selection; the nodes cover the whole
 *   closure (with the regular combination technique its per-dimension maxima are those of the
 *   tensor grids with a non-zero coefficient; a strategy with zero coefficients on maximal
 *   multi-indices would need them for the refinement).
 */
class SparseGridBase {
 public:
  using const_iterator = misc::TensorGridCTDataIterator;  ///< Iterator over the tensor grids.
  /// Range of the tensor grids (random access: @c begin, @c end, @c size, @c operator[]).
  using TensorGridRange = std::ranges::subrange<const_iterator>;

  virtual ~SparseGridBase() = default;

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

  /**
   * @brief Returns the tensor grids the accessors without a selection cover: those the operators
   * of the grid type use (@c SparseGrid: @c TGSelection::NonZeroCoeff, @c DeltasSparseGrid:
   * @c TGSelection::All).
   */
  TGSelection getDefaultTGSelection() const noexcept { return defaultSelection_; }

  /// @brief Returns the number of tensor grids of the default selection.
  size_t nTG() const noexcept { return nTG(defaultSelection_); }

  /// @brief Returns the number of tensor grids of @p selection.
  size_t nTG(const TGSelection selection) const noexcept {
    return selection == TGSelection::All ? closure_.size() : nNonZero_;
  }

  /**
   * @brief Returns the @p idx -th tensor grid (with its level multi-index and combination
   * coefficient) with its nodes in domain coordinates, as a view into the grid.
   * @param idx Index below <tt>nTG(TGSelection::All)</tt> (the same tensor grid in every
   *            selection that contains it).
   */
  TensorGridCTDataView getDomainTensorGrid(size_t idx) const noexcept {
    return domainTensorGrids(TGSelection::All)[static_cast<std::ptrdiff_t>(idx)];
  }

  /**
   * @brief Returns the @p idx -th tensor grid (with its level multi-index and combination
   * coefficient) with its nodes on the unit interval, as a view into the grid.
   * @param idx Index below <tt>nTG(TGSelection::All)</tt>.
   */
  TensorGridCTDataView getUnitTensorGrid(size_t idx) const noexcept {
    return unitTensorGrids(TGSelection::All)[static_cast<std::ptrdiff_t>(idx)];
  }

  /**
   * @brief Returns an iterator into <tt>domainTensorGrids(selection)</tt> to the tensor grid with
   * level multi-index @p mi.
   *
   * @param mi        Level multi-index to search for.
   * @param selection Tensor grids to search (default: @ref getDefaultTGSelection).
   * @return Iterator to the matching tensor grid, or <tt>domainTensorGrids(selection).end()</tt>
   *         (also for a multi-index of the closure outside @p selection).
   * @note A hash lookup in the closure; the first lookup of a grid builds the closure's index.
   */
  const_iterator getDomainTensorGrid(const LvlMIView& mi) const {
    return getDomainTensorGrid(mi, defaultSelection_);
  }

  /// @copydoc getDomainTensorGrid(const LvlMIView&) const
  const_iterator getDomainTensorGrid(const LvlMIView& mi, TGSelection selection) const;

  /**
   * @brief Returns an iterator into <tt>unitTensorGrids(selection)</tt> to the tensor grid with
   * level multi-index @p mi (see @ref getDomainTensorGrid(const LvlMIView&) const).
   */
  const_iterator getUnitTensorGrid(const LvlMIView& mi) const {
    return getUnitTensorGrid(mi, defaultSelection_);
  }

  /// @copydoc getUnitTensorGrid(const LvlMIView&) const
  const_iterator getUnitTensorGrid(const LvlMIView& mi, TGSelection selection) const;

  /// @brief Returns the tensor grids of the default selection with their nodes in domain
  /// coordinates, in the grid's order (see the class documentation).
  TensorGridRange domainTensorGrids() const noexcept {
    return domainTensorGrids(defaultSelection_);
  }

  /// @brief Returns the tensor grids of @p selection with their nodes in domain coordinates.
  TensorGridRange domainTensorGrids(const TGSelection selection) const noexcept {
    return tensorGrids(nodeHandler_.domainSlots(), nTG(selection));
  }

  /// @brief Returns the tensor grids of the default selection with their nodes on the unit
  /// interval, in the grid's order (see the class documentation).
  TensorGridRange unitTensorGrids() const noexcept { return unitTensorGrids(defaultSelection_); }

  /// @brief Returns the tensor grids of @p selection with their nodes on the unit interval.
  TensorGridRange unitTensorGrids(const TGSelection selection) const noexcept {
    return tensorGrids(nodeHandler_.unitSlots(), nTG(selection));
  }

  /// @brief Returns the level multi-indices of the tensor grids of the default selection, in the
  /// grid's order (see the class documentation).
  LvlMIVecView getTensorGridMIs() const noexcept { return getTensorGridMIs(defaultSelection_); }

  /// @brief Returns the level multi-indices of the tensor grids of @p selection.
  LvlMIVecView getTensorGridMIs(const TGSelection selection) const noexcept {
    return closure_.levels().getView().first(nTG(selection));
  }

  /// @brief Returns the combination coefficients of the tensor grids of the default selection, in
  /// the grid's order.
  std::span<const CTCoeffType> getCoefficients() const noexcept {
    return getCoefficients(defaultSelection_);
  }

  /// @brief Returns the combination coefficients of the tensor grids of @p selection.
  std::span<const CTCoeffType> getCoefficients(const TGSelection selection) const noexcept {
    return coefficients_.first(nTG(selection));
  }

  /**
   * @brief Returns the downwards closure of the tensor grids with all coefficients (the grid's
   * storage, in the grid's order): for lookups of neighbours and multi-indices of any coefficient.
   */
  const CTCoeffMIClosure& getCTCoeffMIClosure() const noexcept { return closure_; }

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

  /// @brief Returns the maximum number of grid points of a tensor grid (of the default
  /// selection).
  size_t getMaxTGGPCnt() const noexcept { return maxTGGPCnt_; }

  /// @brief Returns the maximum of @f$\sum_k n_k@f$ (the sum of the per-dimension grid-point
  /// counts) over the tensor grids (of the default selection).
  size_t getMaxTGSumOverGPCntsPerDim() const noexcept { return maxTGSumOverGPCntsPerDim_; }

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
   * @brief Content equality: the same downwards closure with the same coefficients
   * (@c CTCoeffMIClosure::operator==), the same number of tensor grids of the default selection
   * and the same domain nodes.
   *
   * Grids of the same tensor grids store them in the same order (see the class documentation),
   * so the closures are compared as sequences; the nodes per (dimension, level).
   *
   * @param other Sparse grid to compare against.
   * @return @c true if equal.
   * @note Cost: @c O(nTG(TGSelection::All) * nDim), plus the nodes of grids that do not share
   * their node lines.
   */
  bool operator==(const SparseGridBase& other) const;

  /// @}

 protected:
  /// @name Constructors
  /// @{

  /**
   * @brief Constructs a grid without tensor grids (see the class documentation): copies the core
   * attributes; the grid type assigns its tensor grids afterwards (@ref assignTensorGrids).
   *
   * @param coreAttributes   Grid-defining attributes, e.g. those of a generation instruction
   *                         (copied; their dimensionality is that of the grid).
   * @param nodeStorage      Storage of the node lines; must outlive the grid.
   * @param defaultSelection The tensor grids the grid type's operators use (see
   *                         @ref getDefaultTGSelection).
   */
  SparseGridBase(const SGCoreAttributes& coreAttributes, NodeStorage& nodeStorage,
                 TGSelection defaultSelection);

  /// @}

  /// @name Tensor grid assignment
  /// @{

  /**
   * @brief Replaces the tensor grids by those of @p closure (implemented by each grid type, see
   * the class documentation): checks the invariants of the grid type, builds the nodes of all
   * (dimension, level) pairs of @p closure from the grid's node storage and passes everything to
   * @ref setTensorGrids, which sorts the tensor grids into the grid's order; a grid type with own
   * state rebuilds it afterwards (in the sorted order).
   *
   * Invalidates views (see the class documentation). Not thread-safe: no operator may run on the
   * grid meanwhile. If an exception is thrown (only on allocation failure), the grid may end up in
   * an inconsistent state. Only destroy or re-assign.
   *
   * @param closure Downwards closure of the tensor grids (dimensionality @ref nDim, in any order)
   *                with their combination coefficients (moved in).
   */
  virtual void assignTensorGrids(CTCoeffMIClosure closure) = 0;

  // TODO: Rename to something like assignTensorGridsInternal (?)
  /**
   * @brief Takes over @p closure with its nodes @p nodeHandler (then as @ref tensorGridsUpdated).
   * The common part of every @ref assignTensorGrids; independent of the kind of the nodes.
   *
   * If an exception is thrown (only on allocation failure), the grid may end up in an inconsistent
   * state. Only destroy or re-assign.
   *
   * @param closure     Downwards closure with coefficients (dimensionality @ref nDim, in any
   *                    order; moved in).
   * @param nodeHandler Nodes of every (dimension, level) pair of @p closure, from the grid's node
   *                    storage (moved in).
   */
  void setTensorGrids(CTCoeffMIClosure closure, misc::SGNodesHandler nodeHandler);

  /**
   * @brief Returns the closure for an operation that changes it in place (refinement); the
   * operation then hands the nodes of the changed closure to @ref tensorGridsUpdated. Until then
   * the other getters of the grid are outdated.
   */
  CTCoeffMIClosure& getClosure() noexcept { return closure_; }

  /**
   * @brief Takes over the nodes @p nodeHandler of the current closure: clears the cross-call
   * operator data cache, sorts the tensor grids into the grid's order (see the class
   * documentation; the nodes do not depend on it) and recomputes the cached maxima.
   *
   * If an exception is thrown (only on allocation failure), the grid may end up in an inconsistent
   * state. Only destroy or re-assign.
   *
   * @param nodeHandler Nodes of every (dimension, level) pair of the closure, from the grid's node
   *                    storage (moved in).
   */
  void tensorGridsUpdated(misc::SGNodesHandler nodeHandler);

  /// @}

 private:
  /// @brief Returns the first @p nTG tensor grids with the nodes of @p slots (one of the two slot
  /// arrays).
  TensorGridRange tensorGrids(const std::span<const std::span<const double>> slots,
                              const size_t nTG) const noexcept {
    const const_iterator first(closure_.levels().data(), coefficients_.data(), nDim_,
                               nodeHandler_.firstSlotOfDim().data(), slots.data(), &nodeHandler_,
                               0);
    return {first, first + static_cast<std::ptrdiff_t>(nTG)};
  }

  /// @brief Returns the iterator to the tensor grid with level multi-index @p mi in @p range
  /// (the first @c range.size() tensor grids).
  const_iterator findTensorGrid(TensorGridRange range, const LvlMIView& mi) const;

  /// @brief Sorts the tensor grids into the grid's order and computes @ref getMaxTGGPCnt and
  /// @ref getMaxTGSumOverGPCntsPerDim from the current closure and nodes.
  void computeMetaValues();

  const size_t nDim_;                          ///< Spatial dimensionality (fixed at construction).
  const SGCoreAttributes coreAttributes_;      ///< See @ref getCoreAttributes.
  const TGSelection defaultSelection_;         ///< See @ref getDefaultTGSelection.
  CTCoeffMIClosure closure_;                   ///< The tensor grids (see @ref getCTCoeffMIClosure).
  std::span<const CTCoeffType> coefficients_;  ///< All coefficients (of @ref closure_).
  size_t nNonZero_ = 0;                        ///< Tensor grids with a non-zero coefficient.
  misc::SGNodesHandler nodeHandler_;           ///< Nodes per (dimension, level), unit and domain.

  size_t maxTGGPCnt_ = 0;                ///< See @ref getMaxTGGPCnt.
  size_t maxTGSumOverGPCntsPerDim_ = 0;  ///< See @ref getMaxTGSumOverGPCntsPerDim.

  /// Operator data kept across calls (see @ref getCrossCallOperatorDataCacheEntries). Declared
  /// last: destroyed first, its data may refer to the members above.
  mutable misc::CrossCallOperatorDataCache crossCallOperatorDataCache_;
};

}  // namespace combigrid
}  // namespace sgpp
