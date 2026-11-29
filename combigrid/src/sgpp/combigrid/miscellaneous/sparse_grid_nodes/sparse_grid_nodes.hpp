// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file sparse_grid_nodes.hpp
 * @brief The 1D nodes of a sparse grid: the node lines it holds and, per (dimension, level), a
 * slot into them, on the unit interval and on the domain.
 */
#pragma once

#include <cassert>
#include <cstddef>
#include <sgpp/combigrid/miscellaneous/sparse_grid_nodes/node_slot.hpp>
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
 * @ref maxLvl "maxLvl(k)", and every (dimension, level) a @c NodeSlot on the unit interval and one
 * on the domain: views into the node lines of the grid (@ref lines), which it obtains from a
 * @c NodeStorage. The lines are shared with every other user of the same lines (other grids,
 * other dimensions of the same grid); on the unit interval @f$[0, 1]@f$ the domain slots point
 * into the unit lines.
 *
 * The slots point into lines held by the same object, so they are valid as long as it exists
 * (also after a move: the nodes of a line never move). The storage must outlive the object only
 * for later queries through @ref storage.
 */
class SGNodes {
 public:
  /**
   * @brief Constructs the nodes from the lines and the slots (see
   * @c tools::sparse_grid_node_generation::genSGNodes).
   *
   * @param storage     Storage the lines come from (kept as a pointer).
   * @param lines       The distinct lines the slots point into.
   * @param maxLvlOfDim Per dimension: the maximum level.
   * @param unitSlots   Per (dimension, level), dimension-major: the unit nodes.
   * @param domainSlots The same on the domain.
   */
  SGNodes(NodeStorage& storage, std::vector<NodeLine> lines, std::vector<LvlType> maxLvlOfDim,
          std::vector<NodeSlot> unitSlots, std::vector<NodeSlot> domainSlots);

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

  /// @brief Returns the unit slot of (dimension @p dim, level @p lvl).
  const NodeSlot& unitSlot(const size_t dim, const LvlType lvl) const noexcept {
    return unitSlots_[slotIdx(dim, lvl)];
  }

  /// @brief Returns the domain slot of (dimension @p dim, level @p lvl).
  const NodeSlot& domainSlot(const size_t dim, const LvlType lvl) const noexcept {
    return domainSlots_[slotIdx(dim, lvl)];
  }

  /// @brief Returns the number of nodes of (dimension @p dim, level @p lvl).
  GPCntType nNodes(const size_t dim, const LvlType lvl) const noexcept {
    return unitSlot(dim, lvl).nNodes;
  }

  /// @brief Returns per dimension the index of the slot of level 0 (@ref nDim entries).
  const size_t* firstSlotOfDim() const noexcept { return firstSlotOfDim_.data(); }

  /// @brief Returns the unit slots (@ref nSlots entries).
  const NodeSlot* unitSlots() const noexcept { return unitSlots_.data(); }

  /// @brief Returns the domain slots (@ref nSlots entries).
  const NodeSlot* domainSlots() const noexcept { return domainSlots_.data(); }

  /// @brief Returns the distinct lines the slots point into (@c NodeSlot::line indexes them).
  std::span<const NodeLine> lines() const noexcept { return lines_; }

  /// @brief Returns the storage the lines come from.
  NodeStorage& storage() const noexcept { return *storage_; }

 private:
  NodeStorage* storage_;                ///< See @ref storage (never null; a pointer keeps the
                                        ///< object movable).
  std::vector<NodeLine> lines_;         ///< See @ref lines.
  std::vector<LvlType> maxLvlOfDim_;    ///< Per dimension: maximum level.
  std::vector<size_t> firstSlotOfDim_;  ///< Per dimension: slot of level 0.
  std::vector<NodeSlot> unitSlots_;     ///< Per (dimension, level): the unit nodes.
  std::vector<NodeSlot> domainSlots_;   ///< Per (dimension, level): the domain nodes.
};

}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
