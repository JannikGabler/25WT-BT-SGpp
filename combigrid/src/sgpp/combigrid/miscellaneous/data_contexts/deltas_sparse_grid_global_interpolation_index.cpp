// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <numeric>
#include <sgpp/combigrid/grids/deltas_sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <sgpp/combigrid/grids/tensor_grid_selection.hpp>
#include <sgpp/combigrid/miscellaneous/ct_coefficient_trie/ct_coefficient_trie.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/deltas_sparse_grid_global_interpolation_index.hpp>
#include <sgpp/combigrid/node_cache/node_cache.hpp>
#include <sgpp/combigrid/node_cache/node_line.hpp>
#include <sgpp/combigrid/node_cache/node_line_key.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/tools/collections/vector_bytes.hpp>
#include <sgpp/combigrid/tools/operators/global_interpolation/global_interpolation_tools.hpp>
#include <sgpp/combigrid/tools/sparse_grid_generation/deltas_sparse_grid_generation.hpp>
#include <sgpp/combigrid/tools/sparse_grid_generation/sparse_grid_node_generation.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace misc {

DSGGlobalInterpIndex::DSGGlobalInterpIndex(const DeltasSparseGrid& deltasSparseGrid,
                                           const DimOverrides<InterpolationMethod>& method)
    : nodes_(deltasSparseGrid.getSGNodeHandler()),
      methodOfDim_(method.valuesOr(
          tools::global_interpolation::methodsOfFamilies(deltasSparseGrid.getCoreAttributes()))),
      methodWeights_(deltasSparseGrid,
                     NodeWeightFuncs(&tools::global_interpolation::genWeightsOfFamily, method,
                                     deltasSparseGrid.nDim())),
      coeffTrie_(deltasSparseGrid.getTensorGridMIs(TGSelection::NonZeroCoeff),
                 deltasSparseGrid.getCoefficients(TGSelection::NonZeroCoeff)) {
  rowLines_ = getRegularLines(deltasSparseGrid);
  weightLayout_.reserveSubVecs(1, nDim());
  for (size_t dim = 0; dim < nDim(); dim++) {
    addRowsOfDim(deltasSparseGrid, dim);
  }

  rowsBySize_.resize(nRows());
  std::iota(rowsBySize_.begin(), rowsBySize_.end(), size_t{0});
  std::ranges::stable_sort(rowsBySize_, [&](const size_t a, const size_t b) {
    return rowNodes_[a].size() > rowNodes_[b].size();
  });
}

size_t DSGGlobalInterpIndex::memoryBytes() const noexcept {
  using tools::vectorBytes;
  return sizeof(*this) + coeffTrie_.heapBytes() + vectorBytes(rowDim_) + vectorBytes(rowsBySize_) +
         vectorBytes(rowLines_) + vectorBytes(rowNodes_) + vectorBytes(methodOfDim_) +
         methodWeights_.memoryBytes() + vectorBytes(deltaOrder_) + vectorBytes(weightStart_) +
         weightLayout_.heapBytes();
}

/**
 * The regular unit lines are shared with every sparse grid of the same node family and with the
 * other dimensions of the same family (the batch returns duplicate keys as the same line). The
 * index keeps the handles: the nodes of a line never move, so the rows view them directly.
 */
std::vector<NodeLine> DSGGlobalInterpIndex::getRegularLines(
    const DeltasSparseGrid& deltasSparseGrid) const {
  std::vector<NodeLineKey> keys;
  keys.reserve(nRows());
  for (size_t dim = 0; dim < nDim(); dim++) {
    for (LvlType lvl = 0; lvl <= maxLvl(dim); lvl++) {
      keys.push_back(tools::sparse_grid_node_generation::unitLineKey(
          deltasSparseGrid.getCoreAttributes(), dim, lvl, false));
    }
  }
  return deltasSparseGrid.getNodeCache().getLines(keys);
}

void DSGGlobalInterpIndex::addRowsOfDim(const DeltasSparseGrid& deltasSparseGrid,
                                        const size_t dim) {
  const SGCoreAttributes& coreAttributes = deltasSparseGrid.getCoreAttributes();
  const Lvl2GPCntFunc lvl2GPCntFunc = coreAttributes.getLvl2GPCntFuncForDim(dim);
  const NodeIdxLvlMapFunc nodeIdxLvlMapFunc =
      coreAttributes.getNodeFamilyForDim(dim)->getNodeIdxMapFromDeltaTGLvlToRegularLvl(
          lvl2GPCntFunc);

  weightLayout_.appendSubVec(1);  // weights[dim]

  for (LvlType lvl = 0; lvl <= maxLvl(dim); lvl++) {
    // The nodes of the tensor grids of level lvl in the SparseGrid operator
    const bool withBoundary = coreAttributes.includesBoundary(dim, lvl);
    const auto nNodes = static_cast<GPCntType>(coreAttributes.nNodes(dim, lvl));
    const std::span<const double> nodes = rowLines_[row(dim, lvl)].nodes(withBoundary);
    assert(nodes.size() == nNodes);

    rowNodes_.push_back(nodes);
    rowDim_.push_back(dim);
    weightStart_.push_back(deltaOrder_.size());

    for (LvlType deltaLvl = 0; deltaLvl <= lvl; deltaLvl++) {
      const bool deltaWithBoundary = tools::sparse_grid_node_generation::includesBoundary(
          coreAttributes, dim, deltaLvl, /*deltaNodes=*/true);
      const GPCntType nDeltaNodes =
          tools::getDeltaNodeCnt(deltaLvl, lvl2GPCntFunc, deltaWithBoundary);

      for (GPCntType deltaNodeIdx = 0; deltaNodeIdx < nDeltaNodes; deltaNodeIdx++) {
        deltaOrder_.push_back(tools::deltas_sparse_grid_generation::mapDeltaNodeIdxToRegular(
            nDeltaNodes, nNodes, deltaLvl, lvl, deltaNodeIdx, nodeIdxLvlMapFunc, deltaWithBoundary,
            withBoundary));
        assert(deltaOrder_.back() < nNodes);
      }
    }

    assert(deltaOrder_.size() - weightStart_.back() == nNodes);
    weightLayout_.appendSubVec(2, nNodes);  // weights[dim][lvl]
    maxRowSize_ = std::max<size_t>(maxRowSize_, nNodes);
  }
}

}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
