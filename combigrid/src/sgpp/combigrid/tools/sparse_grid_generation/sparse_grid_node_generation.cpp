// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <sgpp/combigrid/miscellaneous/sparse_grid_nodes/node_slot.hpp>
#include <sgpp/combigrid/miscellaneous/sparse_grid_nodes/sparse_grid_nodes.hpp>
#include <sgpp/combigrid/node_storage/node_line.hpp>
#include <sgpp/combigrid/node_storage/node_line_key.hpp>
#include <sgpp/combigrid/node_storage/node_line_key_hash.hpp>
#include <sgpp/combigrid/node_storage/node_storage.hpp>
#include <sgpp/combigrid/tools/sparse_grid_generation/sparse_grid_node_generation.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <unordered_map>
#include <utility>
#include <vector>

namespace sgpp {
namespace combigrid {
namespace tools {
namespace sparse_grid_node_generation {

namespace {

using KeyIndex = std::unordered_map<NodeLineKey, uint32_t, NodeLineKeyHash>;

/// Maximum level per dimension over @p levels (0 for an empty set).
std::vector<LvlType> compMaxLvls(const LvlMIVec& levelMIs) {
  if (levelMIs.size() == 0) {
    return std::vector<LvlType>(levelMIs.nDim(), 0);
  }
  const LvlMI& maxLvls = *levelMIs.componentWiseMax();
  return std::vector<LvlType>(maxLvls.begin(), maxLvls.end());
}

/// Returns the index of @p key in @p keys; appends it first if it is not there yet.
uint32_t keyIdx(const NodeLineKey& key, std::vector<NodeLineKey>& keys, KeyIndex& index) {
  const auto [it, inserted] = index.try_emplace(key, static_cast<uint32_t>(keys.size()));
  if (inserted) keys.push_back(key);
  return it->second;
}

/**
 * Collects the distinct keys of all (dimension, level) pairs (dimension-major, as the slots) and
 * returns them; @p unitKeyOfSlot / @p domainKeyOfSlot receive per slot the index of its key.
 */
std::vector<NodeLineKey> collectKeys(const SGCoreAttributes& coreAttributes,
                                     const std::vector<LvlType>& maxLvls, const bool deltaNodes,
                                     std::vector<uint32_t>& unitKeyOfSlot,
                                     std::vector<uint32_t>& domainKeyOfSlot) {
  std::vector<NodeLineKey> keys;
  KeyIndex index;

  for (size_t dim = 0; dim < maxLvls.size(); dim++) {
    for (LvlType lvl = 0; lvl <= maxLvls[dim]; lvl++) {
      NodeLineKey key = unitLineKey(coreAttributes, dim, lvl, deltaNodes);
      unitKeyOfSlot.push_back(keyIdx(key, keys, index));
      key.interval = coreAttributes.getDomainForDim(dim);  // [0, 1]: the unit key again
      domainKeyOfSlot.push_back(keyIdx(key, keys, index));
    }
  }

  return keys;
}

/// Returns the slot of @p lines[@p lineIdx] with the boundary choice @p includeBoundary.
misc::NodeSlot makeSlot(const std::vector<NodeLine>& lines, const uint32_t lineIdx,
                        const bool includeBoundary) {
  const std::span<const double> nodes = lines[lineIdx].nodes(includeBoundary);
  return {nodes.data(), static_cast<GPCntType>(nodes.size()), lineIdx};
}

}  // namespace

/**
 * The lines of the grid are its distinct keys, in the order of their first slot; the storage
 * generates the missing ones in one batch (in parallel, largest first). Only the slots point into
 * the lines, so the vector of handles may be moved afterwards.
 */
misc::SGNodes genSGNodes(const SGCoreAttributes& coreAttributes, const LvlMIVec& levelMIs,
                         const bool deltaNodes, NodeStorage& storage) {
  assert(levelMIs.nDim() == coreAttributes.nDim());

  std::vector<LvlType> maxLvls = compMaxLvls(levelMIs);
  std::vector<uint32_t> unitKeyOfSlot, domainKeyOfSlot;
  const std::vector<NodeLineKey> keys =
      collectKeys(coreAttributes, maxLvls, deltaNodes, unitKeyOfSlot, domainKeyOfSlot);
  std::vector<NodeLine> lines = storage.getLines(keys);

  std::vector<misc::NodeSlot> unitSlots, domainSlots;
  unitSlots.reserve(unitKeyOfSlot.size());
  domainSlots.reserve(domainKeyOfSlot.size());
  size_t slot = 0;
  for (size_t dim = 0; dim < maxLvls.size(); dim++) {
    for (LvlType lvl = 0; lvl <= maxLvls[dim]; lvl++, slot++) {
      const bool boundary = includesBoundary(coreAttributes, lvl, deltaNodes);
      unitSlots.push_back(makeSlot(lines, unitKeyOfSlot[slot], boundary));
      domainSlots.push_back(makeSlot(lines, domainKeyOfSlot[slot], boundary));
    }
  }

  return misc::SGNodes(storage, std::move(lines), std::move(maxLvls), std::move(unitSlots),
                       std::move(domainSlots));
}

NodeLineKey unitLineKey(const SGCoreAttributes& coreAttributes, const size_t dim, const LvlType lvl,
                        const bool deltaNodes) {
  const Lvl2GPCntFunc lvl2GPCntFunc = coreAttributes.getLvl2GPCntFuncForDim(dim);
  const GPCntType nInnerNodesOfCoarserSet = (deltaNodes && lvl > 0) ? lvl2GPCntFunc(lvl - 1) : 0;
  return {coreAttributes.getNodeFamilyForDim(dim),
          lvl2GPCntFunc(lvl),
          nInnerNodesOfCoarserSet,
          {0.0, 1.0}};
}

bool includesBoundary(const SGCoreAttributes& coreAttributes, const LvlType lvl,
                      const bool deltaNodes) {
  const LvlType boundaryLvlOffset = coreAttributes.getBoundaryLevelOffset();
  return deltaNodes ? (lvl == boundaryLvlOffset) : (lvl >= boundaryLvlOffset);
}

}  // namespace sparse_grid_node_generation
}  // namespace tools
}  // namespace combigrid
}  // namespace sgpp
