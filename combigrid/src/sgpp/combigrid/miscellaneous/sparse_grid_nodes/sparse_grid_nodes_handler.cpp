// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <sgpp/combigrid/miscellaneous/sparse_grid_nodes/sparse_grid_nodes_handler.hpp>
#include <sgpp/combigrid/node_storage/node_line.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <utility>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace misc {

SGNodesHandler::SGNodesHandler(NodeStorage& storage, std::vector<NodeLine> lines,
                               std::vector<LvlType> maxLvlOfDim,
                               std::vector<uint32_t> unitLineOfSlot,
                               std::vector<uint32_t> domainLineOfSlot,
                               const std::vector<bool>& includeBoundaryOfSlot)
    : storage_(&storage),
      lines_(std::move(lines)),
      maxLvlOfDim_(std::move(maxLvlOfDim)),
      firstSlotOfDim_(maxLvlOfDim_.size()),
      unitLineOfSlot_(std::move(unitLineOfSlot)),
      domainLineOfSlot_(std::move(domainLineOfSlot)) {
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
    // The operators rely on ascending nodes (documented by NodeFamily and NodeLine)
    assert(std::ranges::is_sorted(unitSlots_[slot]) && std::ranges::is_sorted(domainSlots_[slot]));
  }
}

size_t SGNodesHandler::computeFirstSlots() {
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
