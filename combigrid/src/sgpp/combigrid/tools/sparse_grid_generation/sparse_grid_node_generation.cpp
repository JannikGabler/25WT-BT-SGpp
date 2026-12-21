// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <cstddef>
#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <sgpp/combigrid/node_cache/node_cache.hpp>
#include <sgpp/combigrid/node_cache/node_line_key.hpp>
#include <sgpp/combigrid/node_families/node_set.hpp>
#include <sgpp/combigrid/tools/sparse_grid_generation/sparse_grid_node_generation.hpp>
#include <sgpp/combigrid/type_defs.hpp>

namespace sgpp {
namespace combigrid {
namespace tools {
namespace sparse_grid_node_generation {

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

NodeSet regularNodeSet(const SGCoreAttributes& coreAttributes, NodeCache& nodeCache,
                       const size_t dim, const LvlType lvl) {
  return NodeSet(*coreAttributes.getNodeFamilyForDim(dim),
                 coreAttributes.getLvl2GPCntFuncForDim(dim)(lvl),
                 includesBoundary(coreAttributes, lvl, /*deltaNodes=*/false), nodeCache);
}

}  // namespace sparse_grid_node_generation
}  // namespace tools
}  // namespace combigrid
}  // namespace sgpp
