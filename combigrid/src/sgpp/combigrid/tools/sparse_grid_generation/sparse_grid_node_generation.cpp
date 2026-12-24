// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <cstddef>
#include <sgpp/combigrid/functions/growth_functions/growth_function.hpp>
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
  NodeLineKey key{coreAttributes.getNodeFamilyForDim(dim)};
  setUnitLineKey(coreAttributes, dim, lvl, deltaNodes, key);
  return key;
}

void setUnitLineKey(const SGCoreAttributes& coreAttributes, const size_t dim, const LvlType lvl,
                    const bool deltaNodes, NodeLineKey& key) {
  const NodeFamily& nodeFamily = coreAttributes.getNodeFamilyForDim(dim);
  const GrowthFunction& growthFunction = coreAttributes.getGrowthFunctionForDim(dim);

  if (!(key.nodeFamily == nodeFamily)) key.nodeFamily = nodeFamily;
  key.nInnerNodes = growthFunction->nInnerNodes(lvl);
  key.nInnerNodesOfCoarserSet = (deltaNodes && lvl > 0) ? growthFunction->nInnerNodes(lvl - 1) : 0;
  key.interval = {0.0, 1.0};
}

bool includesBoundary(const SGCoreAttributes& coreAttributes, const size_t dim, const LvlType lvl,
                      const bool deltaNodes) {
  return coreAttributes.includesBoundary(dim, lvl) &&
         !(deltaNodes && lvl > 0 && coreAttributes.includesBoundary(dim, lvl - 1));
}

NodeSet regularNodeSet(const SGCoreAttributes& coreAttributes, NodeCache& nodeCache,
                       const size_t dim, const LvlType lvl) {
  return NodeSet(coreAttributes.getNodeFamilyForDim(dim),
                 coreAttributes.getGrowthFunctionForDim(dim)->nInnerNodes(lvl),
                 coreAttributes.includesBoundary(dim, lvl), nodeCache);
}

}  // namespace sparse_grid_node_generation
}  // namespace tools
}  // namespace combigrid
}  // namespace sgpp
