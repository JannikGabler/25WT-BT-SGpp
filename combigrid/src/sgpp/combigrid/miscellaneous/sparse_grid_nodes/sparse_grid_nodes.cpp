// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <cassert>
#include <cstddef>
#include <sgpp/combigrid/miscellaneous/sparse_grid_nodes/node_slot.hpp>
#include <sgpp/combigrid/miscellaneous/sparse_grid_nodes/sparse_grid_nodes.hpp>
#include <sgpp/combigrid/node_storage/node_line.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <utility>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace misc {

SGNodes::SGNodes(NodeStorage& storage, std::vector<NodeLine> lines,
                 std::vector<LvlType> maxLvlOfDim, std::vector<NodeSlot> unitSlots,
                 std::vector<NodeSlot> domainSlots)
    : storage_(&storage),
      lines_(std::move(lines)),
      maxLvlOfDim_(std::move(maxLvlOfDim)),
      firstSlotOfDim_(maxLvlOfDim_.size()),
      unitSlots_(std::move(unitSlots)),
      domainSlots_(std::move(domainSlots)) {
  size_t nSlots = 0;

  for (size_t dim = 0; dim < maxLvlOfDim_.size(); dim++) {
    firstSlotOfDim_[dim] = nSlots;
    nSlots += static_cast<size_t>(maxLvlOfDim_[dim]) + 1;
  }

  assert(unitSlots_.size() == nSlots && domainSlots_.size() == nSlots);
  for (size_t slot = 0; slot < nSlots; slot++) {
    assert(unitSlots_[slot].line < lines_.size() && domainSlots_[slot].line < lines_.size());
    assert(unitSlots_[slot].nNodes == domainSlots_[slot].nNodes);
  }
}

}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
