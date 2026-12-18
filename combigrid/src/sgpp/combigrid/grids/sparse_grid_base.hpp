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
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_criteria.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_statistics.hpp>
#include <sgpp/combigrid/grids/cross_call_operator_data_info.hpp>
#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <sgpp/combigrid/grids/tensor_grid_selection.hpp>
#include <sgpp/combigrid/grids/tensor_grid_view.hpp>
#include <sgpp/combigrid/miscellaneous/cross_call_operator_data_cache/cross_call_operator_data_cache.hpp>
#include <sgpp/combigrid/miscellaneous/iterators/tensor_grid_ct_data_iterator.hpp>
#include <sgpp/combigrid/miscellaneous/sparse_grid_nodes/sparse_grid_node_handler.hpp>
#include <sgpp/combigrid/miscellaneous/tensor_grid/tensor_grid_combination_technique_data_view.hpp>
#include <sgpp/combigrid/multiindices/ct_coeff_mi_closure.hpp>
#include <sgpp/combigrid/node_storage/node_storage.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <vector>

namespace sgpp {
namespace combigrid {

// Forward declaration
class DimAdaptRefIndicator;

// TODO: Redo documentation
/**
 * @brief Storage of the tensor grids of a combination-technique sparse grid: the common base of
 * @c SparseGrid and @c DeltasSparseGrid.
 *
 * A sparse grid of the combination technique is a list of tensor grids, each given by its level
 * multi-index @f$\vec{\ell}@f$ and its combination coefficient @f$c_{\vec{\ell}}@f$; the operators
 * combine their per-tensor-grid results as @f$\sum_{\vec{\ell}} c_{\vec{\ell}}\, f_{\vec{\ell}}@f$.
 * This class stores the whole downwards closure of the tensor grids with their coefficients (a
 * @c CTCoeffMIClosure, @ref getCTCoeffMIClosure) and the 1D nodes, gives read-only access to them
 * and keeps the data the operators derive from them; a grid type may grow by refinement
 * (@ref refine; both built-in types do). Both grid types store the same multi-indices
 * and differ in the kind of their nodes and in the tensor grids their operators use (the default
 * selection, see <b>Selections</b>): @c SparseGrid combines the tensor grids with a non-zero
 * coefficient on their regular nodes, @c DeltasSparseGrid uses every multi-index of the closure
 * with its delta nodes. The base knows neither the kind of the nodes nor the default selection:
 * each grid type passes both to the base constructor (see <b>Implementing a grid type</b>). The
 * public interface is read-only; grids are neither copyable nor movable.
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
 * those with coefficient 0 (@c CTCoeffMIClosure::sortLargestFirst). Each part is stored and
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
 *   @ref getMaxTGSumOverGPCntsPerDim), recomputed whenever the tensor grids change;
 * - the cross-call operator data cache: data the operators build for this grid and reuse in later
 *   calls (@ref getCrossCallOperatorDataCacheEntries, @ref clearCrossCallOperatorDataCache).
 *
 * <b>Nodes.</b> The nodes of tensor grid @f$\vec{\ell}@f$ in dimension @f$k@f$ depend only on
 * @f$(k, \ell_k)@f$, so the grid keeps them once per (dimension, level) pair, for the levels
 * @f$0, \ldots,@f$ @ref maxLvl "maxLvl(k)" of every dimension and in two coordinates: on the unit
 * interval (@ref getUnitNodes) and mapped onto the domain (@ref getDomainNodes), with the same
 * count (@ref nNodes). The operators evaluate the source function at the domain nodes and compute
 * their weights (quadrature weights, basis values, the interpolation cell) on @f$[0,1]^d@f$ from
 * the unit nodes. The nodes are held by a @c misc::SGNodeHandler (@ref getSGNodeHandler,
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
 * changed. Changing them (a non-const operation of a grid type, e.g. refinement) invalidates
 * all of them except the node spans (@ref getDomainNodes,
 * @ref getUnitNodes) of the (dimension, level) pairs the new tensor grids still have: node lines
 * never move, and the grid keeps holding them. The closure stays the same object. A
 * stand-alone copy (@c TensorGridCTDataView::toTensorGridCTData,
 * @c TensorGridView::toTensorGrid) holds its own handles of the node lines and stays valid after
 * the grid and its node storage are gone.
 *
 * <b>Thread safety.</b> All const member functions may be called concurrently, also while
 * operators run on the grid (the cross-call operator data cache and the closure's lazily built
 * index and coefficients are synchronized). Changing the tensor grids requires exclusive access.
 *
 * <b>Implementing a grid type</b> (derived classes).
 * - Every grid type has a protected constructor from <tt>(const SGCoreAttributes&,
 *   NodeStorage&)</tt> that leaves the grid without tensor grids: it passes a
 *   @c misc::SGNodeHandler of its kind of nodes (regular or delta, from that storage) and its
 *   default selection to the base. Its public constructors delegate to it, put the generated
 *   tensor grids into the closure and update the grid: <tt>getClosure() =
 *   genInstr.genCTCoeffMIClosure();</tt> then its own @ref updateClosureDependentData (qualified).
 * - Every grid type implements @ref refine (pure virtual) with a refinement of its own choice,
 *   which changes the closure like the constructors (next point), or throws if it does not
 *   support refinement.
 * - Every change of the tensor grids (the constructors, refinement) changes the closure through
 *   @ref getClosure and then calls @ref updateClosureDependentData, the one place that brings the
 *   data derived from the closure up to date (nodes, order, meta values, cache). If that throws
 *   (only on node generation or allocation failure), the grid may only be destroyed or updated
 *   again.
 * - A grid type with its own closure-dependent state (e.g. one derived from another grid type)
 *   overrides @ref updateClosureDependentData, calls the parent's and then rebuilds its own
 *   state. Its constructors must call the parent's protected constructor, i.e. pass the core
 *   attributes as <tt>static_cast<const SGCoreAttributes&>(genInstr)</tt>: passing the generation
 *   instruction itself selects the parent's public constructor, which already puts in and
 *   updates the tensor grids, so that would happen twice (correct, but twice the work, without a
 *   warning).
 * - A grid without tensor grids (after that constructor) may only be updated, destroyed or asked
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
    return selection == TGSelection::All ? closure_.size() : closure_.nNonZeroPrefix();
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
    return closure_.getMIs().first(nTG(selection));
  }

  /// @brief Returns the combination coefficients of the tensor grids of the default selection, in
  /// the grid's order.
  std::span<const CTCoeffType> getCoefficients() const noexcept {
    return getCoefficients(defaultSelection_);
  }

  /// @brief Returns the combination coefficients of the tensor grids of @p selection.
  std::span<const CTCoeffType> getCoefficients(const TGSelection selection) const noexcept {
    return closure_.currentCoefficients().first(nTG(selection));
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
  const misc::SGNodeHandler& getSGNodeHandler() const noexcept { return nodeHandler_; }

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

  /// @name Dimension-adaptive refinement
  /// @{

  /**
   * @brief Grows the grid in place where @p indicator ranks the candidates best, until a criterion
   * of @p criteria holds; how the candidates are chosen is up to the grid type (see the
   * implementations, e.g. @c SparseGrid::refine).
   *
   * Every implementation keeps this contract:
   * - A call that adds tensor grids invalidates views, ranges, iterators and tensor-grid indices
   *   of the grid and clears its cross-call operator data cache (as every change of the tensor
   *   grids; the next operator call rebuilds its data); node spans of the (dimension, level) pairs
   *   the grid keeps stay valid. A call that adds nothing leaves the grid unchanged. Not
   *   thread-safe: no operator may run on the grid meanwhile.
   * - Invalid criteria throw before any change (the grid is unchanged).
   * - A grid type that does not support refinement throws before any change (e.g.
   *   @c base::not_implemented_exception).
   * - Calls can be repeated, each starting from the grid as it is.
   * @warning An exception after the call started changing the grid (e.g. of the indicator, the
   * criteria's output norm, the node generation or an allocation) leaves a grid that may only be
   * destroyed: the call works on the grid itself (the indicator may keep the values it computed).
   *
   * Pure virtual: each grid type decides whether and how it refines. Implementations repeat the
   * default argument (C++ binds default arguments statically, by the type of the expression).
   *
   * @param indicator Ranks the candidates (keeps its data across calls; see
   *                  @c DimAdaptRefIndicator).
   * @param criteria  Stopping criteria and parameters of the refinement.
   * @return Statistics of the call.
   * @throws std::invalid_argument for inconsistent criteria (see @c DimAdaptRefCriteria; the grid
   *         is unchanged); the grid type's exception if it does not support refinement (the grid
   *         is unchanged); further exceptions: see the implementations.
   */
  virtual DimAdaptRefStatistics refine(
      DimAdaptRefIndicator& indicator,
      const DimAdaptRefCriteria& criteria = DimAdaptRefCriteria()) = 0;

  /// @}

 protected:
  /// @name Constructors
  /// @{

  /**
   * @brief Constructs a grid without tensor grids (see the class documentation): copies the core
   * attributes; the grid type puts its tensor grids into the closure afterwards (@ref getClosure,
   * then @ref updateClosureDependentData).
   *
   * @param coreAttributes   Grid-defining attributes, e.g. those of a generation instruction
   *                         (copied; their dimensionality is that of the grid).
   * @param nodeHandler      Handler of the grid type's kind of nodes (regular or delta), without
   *                         levels; its node storage must outlive the grid.
   * @param defaultSelection The tensor grids the grid type's operators use (see
   *                         @ref getDefaultTGSelection).
   */
  SparseGridBase(const SGCoreAttributes& coreAttributes, misc::SGNodeHandler nodeHandler,
                 TGSelection defaultSelection);

  /// @}

  /// @name Changing the tensor grids
  /// @{

  /**
   * @brief Returns the closure for an operation that changes it (a constructor putting in the
   * generated tensor grids, refinement growing it in place).
   *
   * Every change ends with @ref updateClosureDependentData; until then the other getters of the
   * grid are outdated. The closure may be left in any order (the update sorts it).
   */
  CTCoeffMIClosure& getClosure() noexcept { return closure_; }

  /**
   * @brief Returns the nodes for an operation that changes the closure and extends the nodes with
   * it (the refinement of a grid with regular nodes: the update afterwards then keeps them).
   * Until the update the rules of @ref getClosure apply.
   */
  misc::SGNodeHandler& getNodeHandler() noexcept { return nodeHandler_; }

  /**
   * @brief Recomputes everything that depends on the closure after a change of it: clears the
   * cross-call operator data cache, updates the nodes to the closure's levels
   * (@c misc::SGNodeHandler::update), sorts the tensor grids into the grid's order (see the
   * class documentation) and recomputes the meta values.
   *
   * A grid type with its own closure-dependent state overrides it and calls the parent's first.
   * Invalidates views (see the class documentation). Not thread-safe: no operator may run on the
   * grid meanwhile.
   *
   * @warning If it throws (node generation, a level-to-grid-point-count function, allocation),
   * the grid may only be destroyed or updated again.
   */
  virtual void updateClosureDependentData();

  /// @}

 private:
  /// @brief Returns the first @p nTG tensor grids with the nodes of @p slots (one of the two slot
  /// arrays).
  TensorGridRange tensorGrids(const std::span<const std::span<const double>> slots,
                              const size_t nTG) const noexcept {
    const const_iterator first(closure_.getMIs().data(), closure_.currentCoefficients().data(),
                               nDim_, nodeHandler_.firstSlotOfDim().data(), slots.data(),
                               &nodeHandler_, 0);
    return {first, first + static_cast<std::ptrdiff_t>(nTG)};
  }

  /// @brief Returns the iterator to the tensor grid with level multi-index @p mi in @p range
  /// (the first @c range.size() tensor grids).
  const_iterator findTensorGrid(TensorGridRange range, const LvlMIView& mi) const;

  /// @brief Sorts the tensor grids into the grid's order and computes @ref getMaxTGGPCnt and
  /// @ref getMaxTGSumOverGPCntsPerDim from the current closure and nodes.
  void computeMetaValues();

  /// @name Fixed at construction
  /// @{
  const size_t nDim_;                      ///< Spatial dimensionality.
  const SGCoreAttributes coreAttributes_;  ///< See @ref getCoreAttributes.
  const TGSelection defaultSelection_;     ///< See @ref getDefaultTGSelection.
  /// @}

  /// @name The tensor grids
  /// The primary state: the multi-indices with their coefficients, sorted into the grid's order
  /// (the length of the non-zero prefix: @c CTCoeffMIClosure::nNonZeroPrefix; the coefficients
  /// are up to date after the update, the getters read them unchecked). Changed only through
  /// @ref getClosure, followed by @ref updateClosureDependentData.
  /// @{
  CTCoeffMIClosure closure_;  ///< See @ref getCTCoeffMIClosure.
  /// @}

  /// @name Derived from the closure
  /// Recomputed only by @ref updateClosureDependentData; outdated between a change of
  /// @ref closure_ and that call.
  /// @{
  misc::SGNodeHandler nodeHandler_;      ///< Nodes per (dimension, level) of the closure.
  size_t maxTGGPCnt_ = 0;                ///< See @ref getMaxTGGPCnt.
  size_t maxTGSumOverGPCntsPerDim_ = 0;  ///< See @ref getMaxTGSumOverGPCntsPerDim.
  /// @}

  /// @name Operator data
  /// Cleared by @ref updateClosureDependentData. Declared last: destroyed first, its data may
  /// refer to the members above.
  /// @{
  /// Operator data kept across calls (see @ref getCrossCallOperatorDataCacheEntries).
  mutable misc::CrossCallOperatorDataCache crossCallOperatorDataCache_;
  /// @}
};

}  // namespace combigrid
}  // namespace sgpp
