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

#include <sgpp/combigrid/grids/sparse_grid_base.hpp>
#include <sgpp/combigrid/node_storage/node_storage.hpp>
#include <sgpp/combigrid/node_storage/node_storage_getter.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/sparse_grid_generation_instruction.hpp>

namespace sgpp {
namespace combigrid {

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
 * @c SparseGrid stores the tensor grids with a non-zero coefficient (see
 * @c SparseGridBase: their level multi-indices and coefficients, and the 1D
 * nodes once per (dimension, level), on the unit interval and mapped onto
 * the domain of the generation instruction, in shared node lines of a @c NodeStorage) and a copy
 * of the instruction's core
 * attributes (@c SparseGridBase::getCoreAttributes), not the instruction itself.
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
};

}  // namespace combigrid
}  // namespace sgpp
