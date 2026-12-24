// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file deltas_sparse_grid.hpp
 * @brief Deltas sparse grid: the grid points of a combination-technique sparse grid, partitioned
 * into delta tensor grids, for operators that evaluate every grid point once.
 */
#pragma once

#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_criteria.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_statistics.hpp>
#include <sgpp/combigrid/grids/sparse_grid_base.hpp>
#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <sgpp/combigrid/multiindices/ct_coeff_mi_closure.hpp>
#include <sgpp/combigrid/node_cache/node_cache.hpp>
#include <sgpp/combigrid/node_cache/node_cache_getter.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/type_defs.hpp>

namespace sgpp {
namespace combigrid {

// Forward declaration
class DimAdaptRefIndicator;

/**
 * @brief Sparse grid stored as the disjoint union of its delta tensor grids, for nested nodes.
 *
 * Every combination of node family and growth function works whose nodes are nested: in every
 * dimension, the nodes of each level up to the maximum level of the grid have to be nodes of the
 * next one (decided by @c NodeFamilyBase::positionsInFinerSet). Equidistant and Clenshaw-Curtis
 * nodes with n inner nodes are nested in those with n' iff n + 1 divides n' + 1, first-type
 * Chebyshev nodes iff n' / n is an odd integer. Levels may add no nodes. The check covers the
 * levels the grid has: the constructor or a refinement throws at the first level that is not
 * nested.
 *
 * Describes the same combination @f$\sum_{\vec{\ell} \in I} c_{\vec{\ell}}\,
 * f_{\vec{\ell}}@f$ as the @c SparseGrid of the same generation instruction, but stores for every
 * level multi-index @f$\vec{\ell}@f$ of the downwards closure of @f$I@f$ only the grid points that
 * are new at @f$\vec{\ell}@f$: the tensor product of the 1D delta nodes (the nodes of level
 * @f$\ell_k@f$ that are not nodes of level @f$\ell_k - 1@f$; the boundary nodes belong to the
 * boundary level offset). With nested nodes every grid point of the sparse grid lies in exactly
 * one delta tensor grid, so the operators on a @c DeltasSparseGrid (@c quadrature, @c interpolate,
 * @c interpolateLinear) evaluate the source function once per grid point (resp. once per distinct
 * corner) instead of once per tensor grid it belongs to. Their results equal those of the
 * @c SparseGrid operators up to round-off.
 *
 * Each tensor grid (a @c TensorGridCTDataView, see @c SparseGridBase) has the level multi-index,
 * the CT coefficient of that multi-index (0 for multi-indices of the closure that are not
 * combined; unlike for a @c SparseGrid, they are part of the default selection,
 * @c TGSelection::All: the operators use them) and the delta tensor grid. The
 * nodes of every (dimension, level) are its delta nodes, on the unit interval and on the domain
 * (delta node lines of a @c NodeCache); for nested nodes, the lists of a dimension together are
 * the nodes of its finest level, each stored once. The grid copies the core attributes of the
 * generation instruction
 * (@c SparseGridBase::getCoreAttributes), not the instruction itself: it does not depend on the
 * instruction (nor on the @c LvlMIVec of an @c MIVecSGGenInstr) after its construction.
 */
class DeltasSparseGrid : public SparseGridBase {
 public:
  /// @name Constructors
  /// @{

  /**
   * @brief Constructs the deltas sparse grid of a generation instruction.
   *
   * @param genInstruction Generation instruction, only used during the construction (the grid
   *                       copies its core attributes); its nodes must be nested in every
   *                       dimension (see the class documentation).
   * @param nodeCache    Cache of the node lines (see @c SparseGridBase::getNodeCache);
   *                       must outlive the grid.
   * @throws std::invalid_argument if the nodes of two consecutive levels are not nested (names the
   *         dimension, the levels and their numbers of inner nodes).
   */
  DeltasSparseGrid(const SGGenInstr& genInstruction, NodeCache& nodeCache = getGlobalNodeCache());

  /// @}

  /// @name Dimension-adaptive refinement
  /// @{

  /**
   * @brief Grows the grid by the dimension-adaptive refinement of @c SparseGrid::refine (same
   * algorithm, criteria, indicators, reproducibility and exceptions; general contract:
   * @c SparseGridBase::refine): the grid grows the same multi-index set with the same statistics
   * as a @c SparseGrid of the same start, indicator and criteria.
   *
   * The refinement decides the multi-index set only; the indicators compute their values on the
   * regular tensor grids of the candidates (e.g. the quadrature increment from tensor-grid
   * quadratures, with the kernel of the @c SparseGrid quadrature), not on delta tensor grids: the
   * call uses regular nodes of the grid's node cache, the grid gets the delta nodes of the grown
   * closure at the end. @c maxEvaluations and @c DimAdaptRefStatistics::requestedPoints
   * therefore count the regular points of the new tensor grids; the distinct points the grid
   * evaluates afterwards are fewer. With a cached source function (@c CachedSourceFunc) each
   * distinct point is evaluated once during the refinement, as by the deltas operators.
   *
   * @param indicator Ranks the candidates (see @c SparseGrid::refine).
   * @param criteria  Stopping criteria and bulk parameters.
   * @return Statistics of the call.
   * @throws std::invalid_argument if the refinement reaches a level whose nodes are not nested
   *         (then the grid may only be destroyed or assigned again), and those of
   *         @c SparseGrid::refine.
   */
  DimAdaptRefStatistics refine(
      DimAdaptRefIndicator& indicator,
      const DimAdaptRefCriteria& criteria = DimAdaptRefCriteria()) override;

  /// @}

 protected:
  /**
   * @brief Constructs a deltas sparse grid without tensor grids (delta nodes; see
   * @c SparseGridBase, <b>Implementing a grid type</b>).
   * @param coreAttributes Grid-defining attributes (copied); @ref updateClosureDependentData checks
   *                       whether the nodes are nested.
   * @param nodeCache    Cache of the node lines; must outlive the grid.
   */
  DeltasSparseGrid(const SGCoreAttributes& coreAttributes, NodeCache& nodeCache);

  /**
   * @brief Checks that the levels added since the last call are nested, then as
   * @c SparseGridBase::updateClosureDependentData.
   * @throws std::invalid_argument if they are not (see the constructor), and what the parent
   * throws.
   */
  void updateClosureDependentData() override;
};

}  // namespace combigrid
}  // namespace sgpp
