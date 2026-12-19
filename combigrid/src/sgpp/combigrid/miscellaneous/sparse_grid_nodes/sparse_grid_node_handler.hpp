// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file sparse_grid_node_handler.hpp
 * @brief The 1D nodes of a sparse grid: the node lines it holds and, per (dimension, level), a
 * slot into them, on the unit interval and on the domain.
 */
#pragma once

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <sgpp/combigrid/node_cache/node_line.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <vector>

namespace sgpp {
namespace combigrid {

// Forward declarations
class NodeCache;
class SGCoreAttributes;

namespace misc {

/**
 * @brief The 1D nodes of a @c SparseGrid or @c DeltasSparseGrid (internal storage of
 * @c SparseGridBase) or of the regular nodes of a refinement call, of one kind (regular or delta
 * nodes) from one @c NodeCache, kept up to date with @ref update.
 *
 * - Constructed without levels; @ref update gives it the levels @f$0, \ldots,@f$ @c maxLvls[k] of
 *   every dimension @f$k@f$ (e.g. the maxima of a downwards closure) and keeps them until the
 *   next update that changes them. Pass the same core attributes to every update.
 * - The lines are obtained from the @c NodeCache and shared with every other user of the same
 *   lines (other grids, other dimensions of the same grid); on the unit interval @f$[0, 1]@f$ the
 *   domain slots point into the unit lines. Nodes never move: the spans of the (dimension, level)
 *   pairs an update keeps stay valid, also after a move of the object. The cache must outlive
 *   the object.
 *
 * The nodes of a tensor grid of level @f$\vec{\ell}@f$ in dimension @f$k@f$ depend only on
 * @f$k@f$ and @f$\ell_k@f$. Every (dimension, level) has a slot on the unit interval and one on
 * the domain: a span of nodes (ascending) into one of the held lines (@ref lines), with the
 * boundary choice of the level applied (the whole line or its inner nodes). The slots are stored
 * dimension-major: the slot of (k, l) is @ref slotIdx "slotIdx(k, l)" = @c firstSlotOfDim()[k] +
 * l, in @ref unitSlots and @ref domainSlots alike; @ref unitLineIdx / @ref domainLineIdx give the
 * line a slot points into.
 */
class SGNodeHandler {
 public:
  /**
   * @brief Constructs a handler without levels (no dimensions, no slots).
   * @param nodeCache  Cache the lines come from (kept as a pointer; must outlive the object).
   * @param deltaNodes Whether the slots hold the delta nodes of their levels
   *                   (@c DeltasSparseGrid) or the regular nodes (@c SparseGrid).
   */
  SGNodeHandler(NodeCache& nodeCache, bool deltaNodes) noexcept
      : nodeCache_(&nodeCache), deltaNodes_(deltaNodes) {}

  /**
   * @brief Holds exactly the levels 0, ..., @p maxLvls[k] of every dimension @c k afterwards.
   *
   * No-op if these are the levels it holds. Otherwise the slots are rebuilt: per (dimension,
   * level) the unit line @c tools::sparse_grid_node_generation::unitLineKey, its boundary nodes
   * included iff @c tools::sparse_grid_node_generation::includesBoundary; the domain line is the
   * same key on the domain interval of the dimension (on [0, 1]: the unit line itself). All
   * distinct keys are queried from the cache in one batch; lines it holds already are the same
   * lines again, lines no longer needed are released.
   *
   * @param coreAttributes Core attributes (nodes, counts, domain, boundary level offset; the same
   *                       in every call).
   * @param maxLvls        Per dimension the maximum level (@c coreAttributes.nDim() entries).
   * @throws whatever the node generation or a level-to-grid-point-count function throws; the
   *         object is unchanged then.
   */
  void update(const SGCoreAttributes& coreAttributes, std::span<const LvlType> maxLvls);

  /// @brief Returns whether the slots hold delta nodes (see the constructor).
  bool deltaNodes() const noexcept { return deltaNodes_; }

  /// @brief Returns the number of dimensions (0 before the first @ref update).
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

  /// @brief Returns the cache the lines come from.
  NodeCache& nodeCache() const noexcept { return *nodeCache_; }

 private:
  /// @brief Builds the slots of the levels 0, ..., @p maxLvls[k] into this (empty) object.
  void build(const SGCoreAttributes& coreAttributes, std::span<const LvlType> maxLvls);

  /// @brief Sets the slots from @ref lines_ and the per-slot line indices and boundary choices.
  void setSlots(const std::vector<bool>& includeBoundaryOfSlot);

  /// @brief Sets @ref firstSlotOfDim_ and returns the number of slots.
  size_t computeFirstSlots();

  NodeCache* nodeCache_;                    ///< See @ref nodeCache (never null; a pointer keeps the
                                            ///< object movable).
  bool deltaNodes_;                         ///< See @ref deltaNodes.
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
