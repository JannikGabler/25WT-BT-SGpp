// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file increment_weight_table.hpp
 * @brief The 1D weights of the hierarchical increments of the global interpolation at fixed
 * points, per (dimension, level), kept across refinement calls.
 */
#pragma once

#include <cstddef>
#include <cstdint>
#include <memory>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/node_weight_table.hpp>
#include <sgpp/combigrid/miscellaneous/sparse_grid_nodes/sparse_grid_node_handler.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace misc {
namespace dim_adapt_ref {

/**
 * @brief Per (dimension k, level l) and node j: the weights @f$d_{k,l,j}(x_k)@f$ at P fixed points
 * x, with which the increment of the interpolant of f is one weighted sum over the grid points of
 * the tensor grid @f$\vec{\ell}@f$:
 * @f$\Delta_{\vec{\ell}} f(x) = \sum_{\vec{j}} f(p_{\vec{j}}) \prod_k d_{k,\ell_k,j_k}(x_k)@f$.
 *
 * With the 1D interpolation @f$U_l@f$ on the nodes of level l (@f$U_{-1} = 0@f$), its basis values
 * @f$L_{l,j}@f$ and the nodes @f$t_{l,i}@f$, the weights are those of @f$(U_l - U_{l-1}) U_l@f$:
 * @f$d_{l,j}(x) = L_{l,j}(x) - \sum_i L_{l-1,i}(x) L_{l,j}(t_{l-1,i})@f$.
 *
 * - Nested levels: every node of level l - 1 is one of level l, so a node loses the basis value it
 *   has on level l - 1, and the sum above is exactly the alternating sum of the tensor-grid
 *   interpolants over the backward box of @f$\vec{\ell}@f$.
 * - Other levels: the increment of the interpolant on @f$\vec{\ell}@f$ instead of f (it needs no
 *   function values of coarser tensor grids).
 *
 * The weights of a pair lie node after node (P values each), as the row loop of
 * @c tools::dim_adapt_ref::maxIncrements reads them: 8 P bytes per node.
 *
 * @ref extend and @ref clear must be called serially; the other functions may be called
 * concurrently.
 */
class IncrementWeightTable {
 public:
  /// @brief Creates a table without levels and points.
  IncrementWeightTable();

  /**
   * @brief Adds the weights of the levels of @p nodeHandler the table does not have yet; long
   * node lines are processed in parallel.
   *
   * Cost of a level with n nodes: O(P n) for nested levels, else O(P n^2).
   *
   * @param coreAttributes Node families and boundary choices; the same in all calls (else
   *                       @ref clear before).
   * @param nodeHandler    Regular nodes of the grid.
   * @param unitPoints     The P points in normalized @f$[0,1]^d@f$ coordinates; the same in all
   *                       calls (else @ref clear before).
   * @throws whatever an interpolation method throws (the levels added before stay valid).
   */
  void extend(const SGCoreAttributes& coreAttributes, const SGNodeHandler& nodeHandler,
              std::span<const base::DataVector> unitPoints);

  /// @brief Returns the number of points P.
  size_t nPoints() const noexcept { return nPoints_; }

  /// @brief Returns the weights of (dimension @p dim, level @p lvl): P values per node.
  const double* weights(const size_t dim, const LvlType lvl) const noexcept {
    return weightsOfDim_[dim][lvl].get();
  }

  /// @brief Whether all weights of (dimension @p dim, level @p lvl) are 1 (level 0 with one node).
  bool allOnes(const size_t dim, const LvlType lvl) const noexcept {
    return allOnesOfDim_[dim][lvl] != 0;
  }

  /// @brief Drops all levels.
  void clear() noexcept;

  /// @brief Returns the memory held in bytes.
  size_t memoryBytes() const noexcept;

 private:
  /// @brief Adds the levels of dimension @p dim the table does not have yet.
  void addLevels(const SGCoreAttributes& coreAttributes, const SGNodeHandler& nodeHandler,
                 std::span<const base::DataVector> unitPoints, size_t dim);

  /// Interpolation weights (e.g. barycentric) of the methods of the node families.
  NodeWeightTable methodWeights_;
  /// Number of points P.
  size_t nPoints_ = 0;
  /// Number of weights of all levels.
  size_t nWeights_ = 0;
  /// Per dimension, per level: the weights, node after node, P values each (written once; a copy of
  /// the table shares them).
  std::vector<std::vector<std::shared_ptr<const double[]>>> weightsOfDim_;
  /// Per dimension, per level: whether all its weights are 1.
  std::vector<std::vector<uint8_t>> allOnesOfDim_;
};

}  // namespace dim_adapt_ref
}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
