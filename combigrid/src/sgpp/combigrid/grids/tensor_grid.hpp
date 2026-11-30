// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file tensor_grid.hpp
 * @brief Anisotropic tensor-product grid used as a building block of the
 * combination technique.
 */
#pragma once

#include <cassert>
#include <cstddef>
#include <sgpp/base/datatypes/DataMatrix.hpp>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/miscellaneous/iterators/tensor_grid_iterator.hpp>
#include <sgpp/combigrid/node_storage/node_line.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <utility>
#include <vector>

namespace sgpp {
namespace combigrid {

/**
 * @brief Anisotropic Cartesian tensor-product grid in fixed dimension.
 *
 * The grid points are the Cartesian product of per-dimension node lists
 * @f$(x_{k,0} < \dots < x_{k,n_k - 1})@f$; there are @f$\prod_k n_k@f$ of them. Tensor grids of
 * this form are the elementary components of a combination-technique sparse grid.
 *
 * The nodes of dimension @f$k@f$ are those of a @c NodeLine (a shared 1D node line of a
 * @c NodeStorage): all its stored nodes or only its inner nodes (the boundary choice of the
 * dimension). A tensor grid holds a handle of each of its lines, so its nodes stay valid as long
 * as the tensor grid exists, independently of the grid or storage they came from. Copying a
 * tensor grid copies the handles, not the nodes. A sparse grid does not store @c TensorGrid
 * objects (its tensor grids are views of its slots, see @c TensorGridView);
 * @c TensorGridView::toTensorGrid creates a stand-alone @c TensorGrid that shares the lines of
 * the sparse grid. Custom node positions are given by a user-defined @c NodeFamily.
 */
class TensorGrid {
 public:
  /**********
  Constructor
  **********/
  /// @brief Constructs an empty 0-dimensional tensor grid.
  TensorGrid() noexcept;

  /**
   * @brief Constructs a tensor grid from one node line per dimension.
   *
   * @param lines           Per dimension: the node line (moved in; every handle must refer to a
   *                        line).
   * @param includeBoundary Per dimension: @c true for all stored nodes of the line (including
   *                        the boundary nodes), @c false for its inner nodes only (see
   *                        @c NodeLine::nodes).
   * @throws std::invalid_argument if the sizes of @p lines and @p includeBoundary differ or a
   * handle refers to no line.
   */
  TensorGrid(std::vector<NodeLine> lines, const std::vector<bool>& includeBoundary);

  /*****
  Getter
  *****/
  /// @brief Returns the dimensionality of the grid.
  size_t nDim() const noexcept;

  /// @brief Returns the total number of grid points (the product of the per-dimension counts; 0
  /// for d = 0).
  size_t nGP() const noexcept;

  /// @brief Returns the number of grid points in dimension @p dim.
  GPCntType nGPInDim(const size_t dim) const noexcept {
    assert(dim < nGPPerDim_.size());
    return nGPPerDim_[dim];
  }

  /// @brief Returns the nodes of dimension @p dim (@ref nGPInDim "nGPInDim(dim)" nodes,
  /// ascending; valid as long as the tensor grid or a copy of it exists).
  std::span<const double> nodesInDim(const size_t dim) const noexcept {
    assert(dim < nGPPerDim_.size());
    return {nodesOfDim_[dim], nGPPerDim_[dim]};
  }

  /// @brief Returns the per-dimension grid-point counts.
  const GPMI& getGPCntPerDim() const noexcept;

  /**
   * @brief Returns the node positions concatenated across dimensions: the first
   * @c nGPInDim(0) entries are the nodes of dimension @c 0, the next @c nGPInDim(1) those of
   * dimension @c 1, and so on.
   * @note Copies the nodes; in loops, use @ref nodesInDim.
   */
  base::DataVector getNodesPerDim() const;

  /// @brief Returns the node lines, one per dimension.
  std::span<const NodeLine> getLines() const noexcept;

  /// @brief Returns whether the nodes of dimension @p dim include the boundary nodes of its line.
  bool includesBoundaryInDim(size_t dim) const noexcept;

  /**
   * @brief Writes the grid point at linear index @p idx into @p out.
   *
   * Linear indexing follows the row-major (first-dim-fastest) convention
   * used throughout the combigrid module.
   *
   * @param idx Linear grid-point index in @c [0, nGP()).
   * @param out Output vector; must have @c size() >= nDim().
   */
  void getGridPoint(size_t idx, base::DataVector& out) const;

  /**
   * @brief Out-of-place variant of @ref getGridPoint(size_t, base::DataVector&) const.
   * @param idx Linear grid-point index.
   * @return Newly allocated vector with the grid-point coordinates.
   * @note Allocates memory; avoid in hot loops.
   */
  base::DataVector getGridPoint(size_t idx) const;

  /**
   * @brief Writes the grid point identified by the multi-index @p mi into @p out.
   * @param mi  Per-dimension grid-point indices.
   * @param out Output vector; must have @c size() >= nDim().
   */
  void getGridPoint(const GPMI& mi, base::DataVector& out) const;

  /**
   * @brief Out-of-place variant of @ref getGridPoint(const GPMI&, base::DataVector&) const.
   * @param mi Per-dimension grid-point indices.
   * @return Newly allocated vector with the grid-point coordinates.
   * @note Allocates memory; avoid in hot loops.
   */
  base::DataVector getGridPoint(const GPMI& mi) const;

  /**
   * @brief Writes both the grid point at linear index @p idx and its
   * multi-index representation.
   *
   * @param idx   Linear grid-point index.
   * @param outGP Output vector for coordinates (size @c >=nDim()).
   * @param outMI Output multi-index for per-dimension indices (size @c >=nDim()).
   */
  void getGridPointAndMI(size_t idx, base::DataVector& outGP, GPMI& outMI) const;

  /**
   * @brief Out-of-place variant of
   * @ref getGridPointAndMI(size_t, base::DataVector&, GPMI&) const.
   * @param idx Linear grid-point index.
   * @return Pair of (coordinates, multi-index).
   * @note Allocates memory; avoid in hot loops.
   */
  std::pair<base::DataVector, GPMI> getGridPointAndMI(size_t idx) const;

  /**
   * @brief Writes all grid points into @p out, one per row.
   *
   * Row @c i of @p out contains the coordinates of the @c i -th grid point
   * (linear indexing).
   *
   * @param out Output matrix; must have @c >=nGP() rows and @c >=nDim() columns.
   */
  void getGridPoints(base::DataMatrix& out) const;

  /**
   * @brief Out-of-place variant of @ref getGridPoints(base::DataMatrix&) const.
   * @return Newly allocated matrix with all grid points.
   * @note Allocates memory; avoid in hot loops.
   */
  base::DataMatrix getGridPoints() const;

#ifndef SWIG
  /*******
  Iterator
  *******/

  /**
   * @brief Returns a range of the grid points whose elements may be modified.
   *
   * Every element is a working copy whose entries the loop body may overwrite, e.g. to
   * transform the coordinates in place:
   * @code
   * // GPMI& mi, base::DataVector& gp
   * for (auto& [mi, gp] : tensorGrid.gridPointsMutable()) { ... }
   * @endcode
   * The tensor grid itself is not modified, which is why this is available
   * for const tensor grids. Since the iterator has to assume that every entry
   * was altered, advancing rewrites all of them instead of only the changed
   * ones; prefer @ref gridPointsImmutable for read-only access.
   *
   * The loop body must not change the number of entries of @c mi or @c gp
   * (see @c misc::TensorGridMutableIterator).
   */
  misc::TensorGridMutableRange gridPointsMutable() const noexcept {
    return misc::TensorGridMutableRange(nGPPerDim_, nodesOfDim_.data(), nGP_);
  }

  /**
   * @brief Returns a range of the grid points (read-only elements), in the order of the linear
   * grid-point index:
   * @code
   * for (const auto& [mi, gp] : tensorGrid.gridPointsImmutable()) { ... }
   * @endcode
   * Advancing updates only the entries that change (see @c misc::TensorGridConstIterator).
   */
  misc::TensorGridImmutableRange gridPointsImmutable() const noexcept {
    return misc::TensorGridImmutableRange(nGPPerDim_, nodesOfDim_.data(), nGP_);
  }
#endif

  /// @name Operators
  /// @{

  /**
   * @brief Tests for grid equality.
   *
   * Two tensor grids are equal if they have the same per-dimension counts
   * and (approximately) the same node positions (independently of the lines they come from).
   * @param other Tensor grid to compare against.
   * @return @c true if the grids are equal.
   */
  bool operator==(const TensorGrid& other) const;

  /// @}

  /// @name Utilities
  /// @{

  /**
   * @brief Locates the per-dimension neighbors that bracket the query point.
   *
   * For each dimension the function finds the largest grid node @f$\le@f$
   * the query value and the smallest node @f$\ge@f$ it. The resulting
   * pairs can be used directly by piecewise-linear interpolation.
   *
   * Special cases:
   * - The query coordinate equals a grid node: both pair entries are set
   *   to that node.
   * - The query coordinate falls below all grid nodes: the lower neighbor
   *   is set to @c 0.0 and the upper neighbor is the smallest grid node.
   * - The query coordinate exceeds all grid nodes: the lower neighbor is
   *   the largest grid node and the upper neighbor is set to @c 1.0
   *   (sentinel signaling boundary extrapolation).
   *
   * @param point Query point; must have @c >=nDim() entries.
   * @param out   Output vector of @c (lower, upper) pairs (size @c >=nDim()).
   */
  void getNeighborsForLinInterpolation(const base::DataVector& point,
                                       std::vector<std::pair<double, double>>& out) const;

  /**
   * @brief Out-of-place variant of
   * @ref getNeighborsForLinInterpolation(const base::DataVector&,
   * std::vector<std::pair<double,double>>&) const.
   * @param point Query point.
   * @return Newly allocated vector of @c (lower, upper) pairs.
   */
  std::vector<std::pair<double, double>> getNeighborsForLinInterpolation(
      const base::DataVector& point) const;

  /// @}

 private:
  /// @name Attributes
  /// @{

  // TODO: Maybe combine nGPPerDim_ and nodesOfDim_ into one by changing its type to
  // std::vector<std::span<const double>> (?)

  // Not const, so that the implicitly-declared copy assignment operator is not deleted.
  size_t nGP_;                             ///< Total number of grid points.
  GPMI nGPPerDim_;                         ///< Per-dimension grid-point counts.
  std::vector<NodeLine> lines_;            ///< Per dimension: the line of its nodes.
  std::vector<const double*> nodesOfDim_;  ///< Per dimension: its first node (in lines_).

  /// @}
};

}  // namespace combigrid
}  // namespace sgpp
