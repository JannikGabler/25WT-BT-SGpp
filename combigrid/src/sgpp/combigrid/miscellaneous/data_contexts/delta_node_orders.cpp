// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <optional>
#include <sgpp/combigrid/functions/growth_functions/growth_function.hpp>
#include <sgpp/combigrid/grids/deltas_sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/delta_node_orders.hpp>
#include <sgpp/combigrid/tools/collections/vector_bytes.hpp>
#include <sgpp/combigrid/tools/sparse_grid_generation/deltas_sparse_grid_generation.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <utility>
#include <vector>

using sgpp::combigrid::tools::deltas_sparse_grid_generation::haveSameNodes;

namespace sgpp {
namespace combigrid {

namespace misc {

namespace {

// Per regular node of level @p lvl - 1 (>= 0) its index in the regular nodes of level @p lvl,
// ascending.
std::vector<GPCntType> positionsInNextLvl(const SGCoreAttributes& coreAttributes, const size_t dim,
                                          const LvlType lvl) {
  const GrowthFunction& growth = coreAttributes.getGrowthFunctionForDim(dim);
  const GPCntType nInnerNodes = growth->nInnerNodes(lvl);
  std::optional<std::vector<GPCntType>> positions =
      coreAttributes.getNodeFamilyForDim(dim)->positionsInFinerSet(growth->nInnerNodes(lvl - 1),
                                                                   nInnerNodes);
  assert(positions && "Checked by the grid.");

  if (coreAttributes.includesBoundary(dim, lvl)) {
    for (GPCntType& position : *positions) position++;  // 0 comes first
    if (coreAttributes.includesBoundary(dim, lvl - 1)) {
      positions->insert(positions->begin(), 0);
      positions->push_back(nInnerNodes + 1);
    }
  }
  return std::move(*positions);
}

/**
 * Writes the delta order of a level to @p out, from the order of the previous level and the
 * @p positions of the nodes of the previous level. The new nodes are the gaps between the
 * positions. This covers the boundary nodes: new at the first level with them, they are the first
 * and the last gap.
 */
void genOrder(const std::span<const GPCntType> previousOrder,
              const std::span<const GPCntType> positions, const std::span<GPCntType> out) {
  assert(positions.size() == previousOrder.size() && positions.size() <= out.size());

  size_t writeIdx = 0;
  for (const GPCntType nodeIdx : previousOrder) {
    out[writeIdx++] = positions[nodeIdx];
  }

  GPCntType nextNodeIdx = 0;
  const auto addNewNodesBefore = [&](const GPCntType end) {
    while (nextNodeIdx < end) out[writeIdx++] = nextNodeIdx++;
  };
  for (const GPCntType position : positions) {
    addNewNodesBefore(position);
    nextNodeIdx = position + 1;
  }
  addNewNodesBefore(static_cast<GPCntType>(out.size()));
  assert(writeIdx == out.size());
}

}  // namespace

DeltaNodeOrders::DeltaNodeOrders(const DeltasSparseGrid& deltasSparseGrid) {
  const SGCoreAttributes& coreAttributes = deltasSparseGrid.getCoreAttributes();
  const size_t nDim = deltasSparseGrid.nDim();
  firstOrderOfDim_.reserve(nDim);

  for (size_t dim = 0; dim < nDim; dim = firstOrderOfDim_.size()) {
    size_t end = dim;  // Of the dimensions with the nodes of dim
    LvlType maxLvl = 0;
    while (end < nDim && (end == dim || haveSameNodes(coreAttributes, dim, end))) {
      maxLvl = std::max(maxLvl, deltasSparseGrid.maxLvl(end++));
    }
    firstOrderOfDim_.resize(end, orders_.nEntries(1));
    addOrders(coreAttributes, dim, maxLvl);
  }
}

size_t DeltaNodeOrders::heapBytes() const noexcept {
  return orders_.heapBytes() + tools::vectorBytes(firstOrderOfDim_);
}

void DeltaNodeOrders::addOrders(const SGCoreAttributes& coreAttributes, const size_t dim,
                                const LvlType maxLvl) {
  size_t nNodesOfAllLvls = orders_.size();
  for (LvlType lvl = 0; lvl <= maxLvl; lvl++) nNodesOfAllLvls += coreAttributes.nNodes(dim, lvl);
  orders_.reserve(nNodesOfAllLvls);

  size_t nNodesOfPreviousLvl = 0;
  for (LvlType lvl = 0; lvl <= maxLvl; lvl++) {
    const size_t nNodes = coreAttributes.nNodes(dim, lvl);
    orders_.appendSubVec(1, nNodes);

    std::vector<GPCntType> positions;
    if (lvl > 0) positions = positionsInNextLvl(coreAttributes, dim, lvl);
    const std::span<GPCntType> tail = orders_.flat().last(nNodesOfPreviousLvl + nNodes);
    genOrder(tail.first(nNodesOfPreviousLvl), positions, tail.last(nNodes));
    nNodesOfPreviousLvl = nNodes;
  }
}

}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
