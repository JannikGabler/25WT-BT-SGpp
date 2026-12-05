// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file sparse_grid_nodes_handler.hpp
 * @brief The 1D nodes of a sparse grid: the node lines it holds and, per (dimension, level), a
 * slot into them, on the unit interval and on the domain.
 */
#pragma once

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <sgpp/combigrid/node_storage/node_line.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <vector>

namespace sgpp {
namespace combigrid {

// Forward declaration
class NodeStorage;

namespace misc {

/**
 * @brief The 1D nodes of a @c SparseGrid or @c DeltasSparseGrid (internal storage of
 * @c SparseGridBase).
 *
 * The nodes of a tensor grid of level @f$\vec{\ell}@f$ in dimension @f$k@f$ depend only on
 * @f$k@f$ and @f$\ell_k@f$. Every dimension has the levels @f$0, \ldots,@f$
 * @ref maxLvl "maxLvl(k)", and every (dimension, level) a slot on the unit interval and one on the
 * domain: a span of nodes (ascending) into one of the node lines of the grid (@ref lines), with
 * the boundary choice of the level applied (the whole line or its inner nodes). The slots are
 * stored dimension-major: the slot of (k, l) is @ref slotIdx "slotIdx(k, l)" =
 * @c firstSlotOfDim()[k] + l, in @ref unitSlots and @ref domainSlots alike; @ref unitLineIdx /
 * @ref domainLineIdx give the line a slot points into.
 *
 * The lines are obtained from a @c NodeStorage and shared with every other user of the same lines
 * (other grids, other dimensions of the same grid); on the unit interval @f$[0, 1]@f$ the domain
 * slots point into the unit lines. The slots point into lines held by the same object, so they
 * are valid as long as it exists (also after a move: the nodes of a line never move). The storage
 * must outlive the object only for later queries through @ref storage.
 */
class SGNodesHandler {
 public:
  /**
   * @brief Constructs an empty handler (no dimensions, no slots) on @p storage, e.g. for a grid
   * whose tensor grids are assigned after the construction of its members.
   * @param storage Storage later lines come from (kept as a pointer).
   */
  explicit SGNodesHandler(NodeStorage& storage) noexcept : storage_(&storage) {}

  /**
   * @brief Constructs the nodes from the lines and, per slot, the lines and the boundary choice
   * (see @c tools::sparse_grid_node_generation::genSGNodesHandler).
   *
   * @param storage               Storage the lines come from (kept as a pointer).
   * @param lines                 The distinct lines of the slots (each sorted ascending).
   * @param maxLvlOfDim           Per dimension: the maximum level.
   * @param unitLineOfSlot        Per slot (dimension-major): index of its unit line in @p lines.
   * @param domainLineOfSlot      The same for the domain line.
   * @param includeBoundaryOfSlot Per slot: whether it holds the boundary nodes of its lines.
   */
  SGNodesHandler(NodeStorage& storage, std::vector<NodeLine> lines,
                 std::vector<LvlType> maxLvlOfDim, std::vector<uint32_t> unitLineOfSlot,
                 std::vector<uint32_t> domainLineOfSlot,
                 const std::vector<bool>& includeBoundaryOfSlot);

  /// @brief Returns the number of dimensions.
  size_t nDim() const noexcept { return maxLvlOfDim_.size(); }

  /// @brief Returns the maximum level of dimension @p dim.
  LvlType maxLvl(const size_t dim) const noexcept {
    assert(dim < nDim());
    return maxLvlOfDim_[dim];
  }

  /// @brief Returns the index of the slot of (dimension @p dim, level @p lvl).
  size_t slotIdx(const size_t dim, const LvlType lvl) const noexcept {
    assert(dim < nDim() && lvl <= maxLvlOfDim_[dim]);
    return firstSlotOfDim_[dim] + lvl;
  }

  /// @brief Returns the number of slots (per coordinate kind).
  size_t nSlots() const noexcept { return unitSlots_.size(); }

  /// @brief Returns the unit nodes of (dimension @p dim, level @p lvl).
  std::span<const double> unitNodes(const size_t dim, const LvlType lvl) const noexcept {
    return unitSlots_[slotIdx(dim, lvl)];
  }

  /// @brief Returns the domain nodes of (dimension @p dim, level @p lvl).
  std::span<const double> domainNodes(const size_t dim, const LvlType lvl) const noexcept {
    return domainSlots_[slotIdx(dim, lvl)];
  }

  /// @brief Returns the number of nodes of (dimension @p dim, level @p lvl).
  GPCntType nNodes(const size_t dim, const LvlType lvl) const noexcept {
    return static_cast<GPCntType>(unitNodes(dim, lvl).size());
  }

  /// @brief Returns the index in @ref lines of the line of the unit slot of (@p dim, @p lvl).
  uint32_t unitLineIdx(const size_t dim, const LvlType lvl) const noexcept {
    return unitLineOfSlot_[slotIdx(dim, lvl)];
  }

  /// @brief Returns the index in @ref lines of the line of the domain slot of (@p dim, @p lvl).
  uint32_t domainLineIdx(const size_t dim, const LvlType lvl) const noexcept {
    return domainLineOfSlot_[slotIdx(dim, lvl)];
  }

  /// @brief Returns per dimension the index of the slot of level 0 (@ref nDim entries).
  std::span<const size_t> firstSlotOfDim() const noexcept { return firstSlotOfDim_; }

  /// @brief Returns the unit slots (@ref nSlots entries, dimension-major).
  std::span<const std::span<const double>> unitSlots() const noexcept { return unitSlots_; }

  /// @brief Returns the domain slots (@ref nSlots entries, dimension-major).
  std::span<const std::span<const double>> domainSlots() const noexcept { return domainSlots_; }

  /// @brief Returns the distinct lines the slots point into.
  std::span<const NodeLine> lines() const noexcept { return lines_; }

  /// @brief Returns the storage the lines come from.
  NodeStorage& storage() const noexcept { return *storage_; }

 private:
  /// @brief Sets @ref firstSlotOfDim_ and returns the number of slots.
  size_t computeFirstSlots();

  NodeStorage* storage_;                    ///< See @ref storage (never null; a pointer keeps the
                                            ///< object movable).
  std::vector<NodeLine> lines_;             ///< See @ref lines.
  std::vector<LvlType> maxLvlOfDim_;        ///< Per dimension: maximum level.
  std::vector<size_t> firstSlotOfDim_;      ///< Per dimension: slot of level 0.
  std::vector<uint32_t> unitLineOfSlot_;    ///< Per slot: its unit line (index into lines_).
  std::vector<uint32_t> domainLineOfSlot_;  ///< Per slot: its domain line (index into lines_).
  std::vector<std::span<const double>> unitSlots_;    ///< Per slot: the unit nodes.
  std::vector<std::span<const double>> domainSlots_;  ///< Per slot: the domain nodes.
};

}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
