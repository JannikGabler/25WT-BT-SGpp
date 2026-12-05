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

#include <sgpp/combigrid/grids/sparse_grid_base.hpp>
#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <sgpp/combigrid/node_storage/node_storage.hpp>
#include <sgpp/combigrid/node_storage/node_storage_getter.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <utility>
#include <vector>

namespace sgpp {
namespace combigrid {

/**
 * @brief Sparse grid stored as the disjoint union of its delta tensor grids, for nested nodes.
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
 * combined; unlike @c SparseGrid, such tensor grids are kept) and the delta tensor grid. The
 * nodes of every (dimension, level) are its delta nodes, on the unit interval and on the domain
 * (delta node lines of a @c NodeStorage); for nested nodes, the lists of a dimension together are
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
   *                       dimension.
   * @param nodeStorage    Storage of the node lines (see @c SparseGridBase::getNodeStorage);
   *                       must outlive the grid.
   * @throws std::invalid_argument if the nodes are not nested in some dimension (see
   * @c SGCoreAttributes::areNodesOfAllDimsNested).
   */
  DeltasSparseGrid(const SGGenInstr& genInstruction,
                   NodeStorage& nodeStorage = getGlobalNodeStorage());

  /// @}

 protected:
  /**
   * @brief Constructs a deltas sparse grid without tensor grids.
   * @param coreAttributes Grid-defining attributes (copied); the nodes must be nested in every
   *                       dimension.
   * @param nodeStorage    Storage of the node lines; must outlive the grid.
   * @throws std::invalid_argument if the nodes are not nested in some dimension.
   */
  DeltasSparseGrid(const SGCoreAttributes& coreAttributes, NodeStorage& nodeStorage);

  /**
   * @brief Replaces the tensor grids by @p mis with their delta nodes (see
   * @c SparseGridBase::assignTensorGrids).
   * @param mis Level multi-indices and coefficients: the whole downwards closure of the combined
   *            multi-indices, with coefficient 0 for those that are not combined (not checked).
   */
  void assignTensorGrids(std::pair<LvlMIVec, std::vector<CTCoeffType>> mis) override;
};

}  // namespace combigrid
}  // namespace sgpp
