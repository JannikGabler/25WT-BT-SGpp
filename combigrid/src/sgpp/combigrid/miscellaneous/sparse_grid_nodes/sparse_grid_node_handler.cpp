// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <sgpp/combigrid/miscellaneous/sparse_grid_nodes/sparse_grid_node_handler.hpp>
#include <sgpp/combigrid/node_cache/node_cache.hpp>
#include <sgpp/combigrid/node_cache/node_line.hpp>
#include <sgpp/combigrid/node_cache/node_line_key.hpp>
#include <sgpp/combigrid/node_cache/node_line_key_hash.hpp>
#include <sgpp/combigrid/tools/sparse_grid_generation/sparse_grid_node_generation.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <unordered_map>
#include <utility>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace misc {

namespace {

using KeyIndex = std::unordered_map<NodeLineKey, uint32_t, NodeLineKeyHash>;

uint32_t keyIdx(const NodeLineKey& key, std::vector<NodeLineKey>& keys, KeyIndex& index) {
  const auto [it, inserted] = index.try_emplace(key, static_cast<uint32_t>(keys.size()));
  if (inserted) keys.push_back(key);
  return it->second;
}

/**
 * Collects the distinct keys of all (dimension, level) pairs (dimension-major, as the slots) and
 * returns them; @p unitKeyOfSlot / @p domainKeyOfSlot receive per slot the index of its key.
 *
 * One key is reused for all pairs and gets a new family only where it changes: copying a family
 * counts references, which all grids with this family share. With a copy per pair, 16 threads
 * constructing grids of 100 dimensions from one instruction took 4 times as long.
 */
std::vector<NodeLineKey> collectKeys(const SGCoreAttributes& coreAttributes,
                                     const std::span<const LvlType> maxLvls, const bool deltaNodes,
                                     std::vector<uint32_t>& unitKeyOfSlot,
                                     std::vector<uint32_t>& domainKeyOfSlot) {
  std::vector<NodeLineKey> keys;
  if (maxLvls.empty()) return keys;

  KeyIndex index;
  NodeLineKey key{coreAttributes.getNodeFamilyForDim(0)};

  for (size_t dim = 0; dim < maxLvls.size(); dim++) {
    for (LvlType lvl = 0; lvl <= maxLvls[dim]; lvl++) {
      tools::sparse_grid_node_generation::setUnitLineKey(coreAttributes, dim, lvl, deltaNodes, key);
      unitKeyOfSlot.push_back(keyIdx(key, keys, index));
      key.interval = coreAttributes.getDomainForDim(dim);  // [0, 1]: the unit key again
      domainKeyOfSlot.push_back(keyIdx(key, keys, index));
    }
  }

  return keys;
}

std::vector<bool> collectBoundaryChoices(const SGCoreAttributes& coreAttributes,
                                         const std::span<const LvlType> maxLvls,
                                         const bool deltaNodes) {
  std::vector<bool> includeBoundary;
  for (size_t dim = 0; dim < maxLvls.size(); dim++) {
    for (LvlType lvl = 0; lvl <= maxLvls[dim]; lvl++) {
      includeBoundary.push_back(tools::sparse_grid_node_generation::includesBoundary(
          coreAttributes, dim, lvl, deltaNodes));
    }
  }
  return includeBoundary;
}

}  // namespace

/// Built aside and moved in: an exception leaves the object unchanged, and the old lines stay held
/// while the cache is queried (kept pairs get the same lines, so their spans stay valid).
void SGNodeHandler::update(const SGCoreAttributes& coreAttributes,
                           const std::span<const LvlType> maxLvls) {
  assert(maxLvls.size() == coreAttributes.nDim());
  if (!std::ranges::equal(maxLvls, maxLvlOfDim_)) {
    SGNodeHandler next(*nodeCache_, deltaNodes_);
    next.build(coreAttributes, maxLvls);
    *this = std::move(next);
  }
}

/// The lines are the distinct keys, in the order of their first slot; the cache generates the
/// missing ones in one batch (in parallel, largest first). The key index of a slot is the index
/// of its line.
void SGNodeHandler::build(const SGCoreAttributes& coreAttributes,
                          const std::span<const LvlType> maxLvls) {
  const std::vector<NodeLineKey> keys =
      collectKeys(coreAttributes, maxLvls, deltaNodes_, unitLineOfSlot_, domainLineOfSlot_);
  const std::vector<bool> includeBoundary =
      collectBoundaryChoices(coreAttributes, maxLvls, deltaNodes_);

  lines_ = nodeCache_->getLines(keys);
  maxLvlOfDim_.assign(maxLvls.begin(), maxLvls.end());
  setSlots(includeBoundary);
}

void SGNodeHandler::setSlots(const std::vector<bool>& includeBoundaryOfSlot) {
  firstSlotOfDim_.resize(maxLvlOfDim_.size());
  const size_t nSlots = computeFirstSlots();
  assert(unitLineOfSlot_.size() == nSlots && domainLineOfSlot_.size() == nSlots);
  assert(includeBoundaryOfSlot.size() == nSlots);

  unitSlots_.reserve(nSlots);
  domainSlots_.reserve(nSlots);
  for (size_t slot = 0; slot < nSlots; slot++) {
    assert(unitLineOfSlot_[slot] < lines_.size() && domainLineOfSlot_[slot] < lines_.size());

    unitSlots_.push_back(lines_[unitLineOfSlot_[slot]].nodes(includeBoundaryOfSlot[slot]));
    domainSlots_.push_back(lines_[domainLineOfSlot_[slot]].nodes(includeBoundaryOfSlot[slot]));

    assert(unitSlots_[slot].size() == domainSlots_[slot].size());
    // The operators rely on ascending nodes (documented by NodeFamilyBase and NodeLine)
    assert(std::ranges::is_sorted(unitSlots_[slot]) && std::ranges::is_sorted(domainSlots_[slot]));
  }
}

size_t SGNodeHandler::computeFirstSlots() {
  size_t nSlots = 0;

  for (size_t dim = 0; dim < maxLvlOfDim_.size(); dim++) {
    firstSlotOfDim_[dim] = nSlots;
    nSlots += static_cast<size_t>(maxLvlOfDim_[dim]) + 1;
  }

  return nSlots;
}

}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
