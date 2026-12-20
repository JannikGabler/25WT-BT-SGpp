// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <cstddef>
#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/interpolation_method_table.hpp>
#include <sgpp/combigrid/miscellaneous/sparse_grid_nodes/sparse_grid_node_handler.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/tools/sparse_grid_generation/sparse_grid_node_generation.hpp>
#include <sgpp/combigrid/type_defs.hpp>

using sgpp::combigrid::tools::sparse_grid_node_generation::includesBoundary;

namespace sgpp {
namespace combigrid {

namespace misc {

/**
 * Most grids use the same nodes in all dimensions: a dimension with the node family and the growth
 * of the previous one copies its methods instead of obtaining them again.
 */
InterpMethodTable::InterpMethodTable(const SGCoreAttributes& coreAttributes,
                                     const SGNodeHandler& nodes)
    : firstSlotOfDim_(nodes.firstSlotOfDim()) {
  methodOfSlot_.reserve(nodes.nSlots());

  for (size_t dim = 0; dim < nodes.nDim(); dim++) {
    const NodeFamily* const nodeFamily = coreAttributes.getNodeFamilyForDim(dim);
    const Lvl2GPCntFunc lvl2GPCntFunc = coreAttributes.getLvl2GPCntFuncForDim(dim);
    const bool asPreviousDim = dim > 0 &&
                               nodeFamily == coreAttributes.getNodeFamilyForDim(dim - 1) &&
                               lvl2GPCntFunc == coreAttributes.getLvl2GPCntFuncForDim(dim - 1);

    for (LvlType lvl = 0; lvl <= nodes.maxLvl(dim); lvl++) {
      if (asPreviousDim && lvl <= nodes.maxLvl(dim - 1)) {
        methodOfSlot_.push_back(methodOfSlot_[nodes.slotIdx(dim - 1, lvl)]);
      } else {
        const bool includeBoundary = includesBoundary(coreAttributes, lvl, /*deltaNodes=*/false);
        methodOfSlot_.push_back(nodeFamily->getInterpolationMethod(
            lvl2GPCntFunc(lvl) + (includeBoundary ? 2 : 0), includeBoundary));
      }
    }
  }
}

}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
