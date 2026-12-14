// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file sparse_grid.hpp
 * @brief Combination-technique sparse grid: a collection of tensor grids
 * with associated combination coefficients.
 */
#pragma once

#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_criteria.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_statistics.hpp>
#include <sgpp/combigrid/grids/sparse_grid_base.hpp>
#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <sgpp/combigrid/node_storage/node_storage.hpp>
#include <sgpp/combigrid/node_storage/node_storage_getter.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/type_defs.hpp>

namespace sgpp {
namespace combigrid {

// Forward declaration
class DimAdaptRefIndicator;

/**
 * @brief Sparse grid expressed as a weighted sum of tensor grids
 * (combination technique).
 *
 * The combination technique approximates a function on a sparse grid as
 * @f[
 *   f(\vec{x}) \;\approx\; \sum_{\vec{\ell} \in I} c_{\vec{\ell}}\,
 *                          f_{\vec{\ell}}(\vec{x}),
 * @f]
 * where each @f$f_{\vec{\ell}}@f$ is the (anisotropic) tensor-product
 * approximation on the level @f$\vec{\ell}@f$ tensor grid and
 * @f$c_{\vec{\ell}}@f$ is the integer combination coefficient. A
 * @c SparseGrid combines the tensor grids with a non-zero coefficient (its default selection,
 * @c TGSelection::NonZeroCoeff). It stores the downwards closure of their level multi-indices with
 * the coefficients (also those with coefficient 0, after the others; see @c SparseGridBase), the
 * 1D nodes once per (dimension, level), on the unit interval and mapped onto the domain of the
 * generation instruction, in shared node lines of a @c NodeStorage, and a copy of the
 * instruction's core attributes (@c SparseGridBase::getCoreAttributes), not the instruction
 * itself.
 */
class SparseGrid : public SparseGridBase {
 public:
  /// @name Constructors
  /// @{

  /**
   * @brief Constructs a sparse grid by evaluating a generation instruction.
   *
   * The generation instruction provides the level multi-indices and
   * combination coefficients of the tensor grids that participate in the
   * combination, plus the per-dimension node families.
   *
   * @param genInstruction Generation instruction that fully describes the
   * sparse grid; only used during the construction (the grid copies its core attributes).
   * @param nodeStorage    Storage of the node lines (see @c SparseGridBase::getNodeStorage);
   * must outlive the grid.
   */
  SparseGrid(const SGGenInstr& genInstruction, NodeStorage& nodeStorage = getGlobalNodeStorage());

  /// @}

  /// @name Dimension-adaptive refinement
  /// @{

  /**
   * @brief Grows the grid where @p indicator ranks the candidates best (dimension-adaptive
   * refinement, Gerstner-Griebel with bulk marking) until a criterion of @p criteria holds.
   *
   * - A call that adds tensor grids invalidates views, ranges, iterators and tensor-grid indices
   *   of the grid and clears its cross-call operator data cache (as every change of the tensor
   *   grids, see @c SparseGridBase); node spans of the (dimension, level) pairs the grid keeps
   *   stay valid. A call that adds nothing leaves the grid unchanged. Not thread-safe: no
   *   operator may run on the grid meanwhile.
   * - Invalid criteria throw before any change (the grid is unchanged).
   * - Reproducibility: with an explicit @c maxBulk and no time limit, the result depends only on
   *   the grid, the criteria and the indicator's values (not on the number of threads).
   * @warning If the indicator, the criteria's output norm or the node generation throws (or an
   * allocation fails), the grid may only be destroyed: the call works on the grid itself (the
   * indicator may keep the values it computed).
   *
   * The refinement works on the grid's downwards closure (@c SparseGridBase::getCTCoeffMIClosure),
   * in place: its maximal multi-indices are the active ones (candidates), the others old. Each
   * round refines the best active multi-indices (bulk marking, see @c DimAdaptRefCriteria): they
   * become old, and their admissible forward neighbours (all backward neighbours old) are added
   * as new active ones, which the indicator evaluates. At the end the grid holds the grown closure
   * with its combination coefficients in the canonical order; the result equals a grid built from
   * the same set (e.g. with @c MIVecSGGenInstr). Calls can be repeated (each starts from the grid
   * as it is, with its own budgets), also with another indicator.
   *
   * @code
   * SparseGrid grid(CompleteSGGenInstr(0, nDim));  // root only, or any existing grid
   * DimAdaptRefCriteria criteria;
   * criteria.maxEvaluations = 100000;
   * const DimAdaptRefStatistics stats = grid.refine(indicator, criteria);
   * @endcode
   *
   * Built-in indicators for quadrature: @c DimAdaptRefQuadGainIndicator (quadrature increment, with
   * error contributions), the cost indicators @c DimAdaptRefNewPointsIndicator and
   * @c DimAdaptRefTGPointCountIndicator (1 / cost: cheapest first), and
   * @c DimAdaptRefCompositeProductIndicator (product of two ranking values, e.g. gain per cost).
   * Vector-valued functions: the gain indicator ranks by a norm over the outputs, the tolerance
   * compares norms (@c VectorNorm).
   *
   * @param indicator Ranks the candidates (keeps its data across calls; see
   *                  @c DimAdaptRefIndicator).
   * @param criteria  Stopping criteria and bulk parameters.
   * @return Statistics of the call.
   * @throws std::invalid_argument for inconsistent criteria (see @c DimAdaptRefCriteria; the grid
   *         is unchanged);
   *         @c std::runtime_error if the indicator or the output norm returns a negative or NaN
   *         value; whatever the indicator, the output norm or the node generation throw.
   */
  DimAdaptRefStatistics refine(DimAdaptRefIndicator& indicator,
                               const DimAdaptRefCriteria& criteria = DimAdaptRefCriteria());

  /// @}

 protected:
  /**
   * @brief Constructs a sparse grid without tensor grids (regular nodes; see
   * @c SparseGridBase, <b>Implementing a grid type</b>).
   * @param coreAttributes Grid-defining attributes (copied).
   * @param nodeStorage    Storage of the node lines; must outlive the grid.
   */
  SparseGrid(const SGCoreAttributes& coreAttributes, NodeStorage& nodeStorage);
};

}  // namespace combigrid
}  // namespace sgpp
