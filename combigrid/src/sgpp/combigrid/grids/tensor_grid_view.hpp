// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file tensor_grid_view.hpp
 * @brief Read-only view of a tensor grid of a sparse grid: its levels and the node slots of the
 * sparse grid.
 */
#pragma once

#include <cassert>
#include <cstddef>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/grids/tensor_grid.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>

namespace sgpp {
namespace combigrid {

namespace misc {
// Forward declaration
class SGNodeHandler;
}  // namespace misc

/**
 * @brief Read-only, non-owning view of a tensor grid of a @c SparseGrid or @c DeltasSparseGrid.
 *
 * A sparse grid stores no tensor grid objects: a tensor grid is given by its level multi-index
 * @f$\vec{\ell}@f$, and its nodes in dimension @f$k@f$ are the nodes of @f$(k, \ell_k)@f$ of the
 * sparse grid (a slot: a span into one of the node lines the grid holds, shared by all its tensor
 * grids). The view refers to the levels and the slots; it points into the lines of the
 * sparse grid, so it is valid as long as the sparse grid exists, and it is cheap to copy (pass it
 * by value).
 *
 * The nodes are in domain coordinates (@c SparseGridBase::getDomainNodes,
 * @c SparseGridBase::getDomainTensorGrid) or on the unit interval
 * (@c SparseGridBase::getUnitNodes, @c SparseGridBase::getUnitTensorGrid). Grid points are indexed
 * as in @c TensorGrid (linear index, first dimension fastest). @ref toTensorGrid creates a
 * stand-alone @c TensorGrid (e.g. for its grid-point iterators) that shares the node lines of the
 * sparse grid and stays valid after the sparse grid is gone.
 */
class TensorGridView {
 public:
  /**
   * @brief Constructs the view of the tensor grid of level @p lvls.
   * @param lvls           Level multi-index (the storage must outlive the view).
   * @param firstSlotOfDim Per dimension: the slot of level 0 in @p slots (see
   *                       @c misc::SGNodeHandler; must outlive the view).
   * @param slots          Node slots per (dimension, level) (must outlive the view, as the
   *                       nodes they point to): the unit or the domain slots of @p nodes.
   * @param nodes          The nodes of the sparse grid that @p firstSlotOfDim and @p slots
   *                       belong to (must outlive the view); used by @ref toTensorGrid only,
   *                       which throws if it is null.
   */
  TensorGridView(const LvlMIView lvls, const size_t* firstSlotOfDim,
                 const std::span<const double>* slots, const misc::SGNodeHandler* nodes) noexcept
      : lvls_(lvls.data()),
        nDim_(lvls.size()),
        firstSlotOfDim_(firstSlotOfDim),
        slots_(slots),
        nodeHandler_(nodes) {}

  /// @name Getters
  /// @{

  /// @brief Returns the dimensionality of the grid.
  size_t nDim() const noexcept { return nDim_; }

  /// @brief Returns the level multi-index of the tensor grid.
  LvlMIView getLevels() const noexcept { return LvlMIView(lvls_, nDim_); }

  /// @brief Returns the number of grid points in dimension @p dim.
  GPCntType nGPInDim(const size_t dim) const noexcept {
    return static_cast<GPCntType>(slot(dim).size());
  }

  /// @brief Returns the nodes of dimension @p dim (@ref nGPInDim "nGPInDim(dim)" nodes, ascending).
  std::span<const double> nodesInDim(const size_t dim) const noexcept { return slot(dim); }

  /// @brief Returns the total number of grid points (the product of the per-dimension counts; 0
  /// for d = 0, as @c TensorGrid).
  size_t nGP() const noexcept;

  /// @brief Returns the sum of the per-dimension grid-point counts.
  size_t sumOfGPCntsPerDim() const noexcept;

  /**
   * @brief Returns the per-dimension grid-point counts (as @c TensorGrid::getGPCntPerDim).
   * @note Allocates memory; in loops, use @ref nGPInDim.
   */
  GPMI getGPCntPerDim() const;

  /**
   * @brief Returns the node positions concatenated across dimensions (as
   * @c TensorGrid::getNodesPerDim).
   * @note Copies the nodes; in loops, use @ref nodesInDim.
   */
  base::DataVector getNodesPerDim() const;

  /**
   * @brief Writes the grid point at linear index @p idx (first dimension fastest) into @p out.
   * @param idx Linear grid-point index in @c [0, nGP()).
   * @param out Output vector; must have @c size() >= nDim().
   */
  void getGridPoint(size_t idx, base::DataVector& out) const;

  /**
   * @brief Out-of-place variant of @ref getGridPoint(size_t, base::DataVector&) const.
   * @note Allocates memory; avoid in hot loops.
   */
  base::DataVector getGridPoint(size_t idx) const;

  /**
   * @brief Returns a stand-alone copy of the tensor grid: it holds the node lines of the slots
   * (no node copy; its nodes are bitwise and at the same addresses as the view's) and stays valid
   * after the sparse grid is gone.
   * @throws std::logic_error if the view was constructed without the nodes of its grid.
   */
  TensorGrid toTensorGrid() const;

  /// @}

  /// @name Operators
  /// @{

  /**
   * @brief Tests for equality: the same per-dimension counts and (approximately) the same nodes,
   * as @c TensorGrid::operator==.
   */
  bool operator==(const TensorGridView& other) const;

  /// @}

 private:
  /// @brief Returns the node slot of dimension @p dim.
  const std::span<const double>& slot(const size_t dim) const noexcept {
    assert(dim < nDim_);
    return slots_[firstSlotOfDim_[dim] + lvls_[dim]];
  }

  // The slots of the grid are read through raw pointers: a node list is two dependent loads away
  // (the slot of level 0 of the dimension, then the slot itself).
  // Pointers, not spans or references: the view stays small (40 bytes, passed by value) and
  // assignable.
  const LvlType* lvls_;                     ///< Level multi-index (nDim_ entries).
  size_t nDim_;                             ///< Dimensionality.
  const size_t* firstSlotOfDim_;            ///< Per dimension: the slot of level 0.
  const std::span<const double>* slots_;    ///< Per (dimension, level): its nodes.
  const misc::SGNodeHandler* nodeHandler_;  ///< Lines of the slots (cold: @ref toTensorGrid only).
};

}  // namespace combigrid
}  // namespace sgpp
