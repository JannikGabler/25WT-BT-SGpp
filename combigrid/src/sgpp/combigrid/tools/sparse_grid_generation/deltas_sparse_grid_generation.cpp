// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <cstddef>
#include <sgpp/combigrid/functions/growth_functions/growth_function.hpp>
#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <sgpp/combigrid/miscellaneous/sparse_grid_nodes/sparse_grid_node_handler.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/tools/sparse_grid_generation/deltas_sparse_grid_generation.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <stdexcept>
#include <string>

namespace sgpp {
namespace combigrid {

namespace tools {
namespace deltas_sparse_grid_generation {

namespace {

// Checks that the inner nodes of level @p lvl are inner nodes of level @p lvl + 1.
void checkNestedLvls(const SGCoreAttributes& coreAttributes, const size_t dim, const LvlType lvl) {
  const GrowthFunction& growth = coreAttributes.getGrowthFunctionForDim(dim);
  const GPCntType nInner = growth->nInnerNodes(lvl);
  const GPCntType nInnerFiner = growth->nInnerNodes(lvl + 1);
  if (coreAttributes.getNodeFamilyForDim(dim)->positionsInFinerSet(nInner, nInnerFiner)) return;

  throw std::invalid_argument(
      "A DeltasSparseGrid needs nested nodes, but in dimension " + std::to_string(dim) +
      " the inner nodes of level " + std::to_string(lvl) + " (count " + std::to_string(nInner) +
      ") are not all inner nodes of level " + std::to_string(lvl + 1) + " (count " +
      std::to_string(nInnerFiner) +
      (nInner > nInnerFiner ? "; the growth function decreases" : "") +
      "). Use another combination of node family and growth function, or a SparseGrid.");
}

}  // namespace

// Consecutive dimensions often have the same nodes: each pair of levels is checked once for them.
void checkNestedNodes(const SGCoreAttributes& coreAttributes,
                      const misc::SGNodeHandler& checkedNodes,
                      const std::span<const LvlType> maxLvls) {
  LvlType checkedLvl = 0;  // The levels 0, ..., checkedLvl of the dimension are nested

  for (size_t dim = 0; dim < maxLvls.size(); dim++) {
    const LvlType heldLvl = checkedNodes.nDim() > 0 ? checkedNodes.maxLvl(dim) : 0;
    const bool asPreviousDim = dim > 0 && haveSameNodes(coreAttributes, dim - 1, dim);
    checkedLvl = asPreviousDim ? std::max(checkedLvl, heldLvl) : heldLvl;

    for (; checkedLvl < maxLvls[dim]; checkedLvl++) {
      checkNestedLvls(coreAttributes, dim, checkedLvl);
    }
  }
}

bool haveSameNodes(const SGCoreAttributes& coreAttributes, const size_t dim1, const size_t dim2) {
  return coreAttributes.getNodeFamilyForDim(dim1) == coreAttributes.getNodeFamilyForDim(dim2) &&
         coreAttributes.getGrowthFunctionForDim(dim1) ==
             coreAttributes.getGrowthFunctionForDim(dim2);
}

}  // namespace deltas_sparse_grid_generation
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
