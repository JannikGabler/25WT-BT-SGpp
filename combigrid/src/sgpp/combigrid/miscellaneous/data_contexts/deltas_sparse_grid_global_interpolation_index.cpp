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
#include <sgpp/combigrid/miscellaneous/ct_coefficient_trie/ct_coefficient_trie.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/deltas_sparse_grid_global_interpolation_index.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/node_storage/node_line.hpp>
#include <sgpp/combigrid/node_storage/node_line_key.hpp>
#include <sgpp/combigrid/node_storage/node_storage.hpp>
#include <sgpp/combigrid/tools/collections/vector_bytes.hpp>
#include <sgpp/combigrid/tools/sparse_grid_generation/deltas_sparse_grid_generation.hpp>
#include <sgpp/combigrid/tools/sparse_grid_generation/sparse_grid_node_generation.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace misc {

DSGGlobalInterpIndex::DSGGlobalInterpIndex(const DeltasSparseGrid& deltasSparseGrid)
    : coeffTrie_(deltasSparseGrid.getLevels().getView(), deltasSparseGrid.getCoefficients()) {
  setRowOffsets(deltasSparseGrid);

  const std::vector<NodeLine> lines = getRegularLines(deltasSparseGrid);
  weightLayout_.reserveSubVecs(1, nDim());
  for (size_t dim = 0; dim < nDim(); dim++) {
    addRowsOfDim(deltasSparseGrid, dim, lines);
  }

  rowsBySize_.resize(nRows());
  std::iota(rowsBySize_.begin(), rowsBySize_.end(), size_t{0});
  std::ranges::stable_sort(rowsBySize_, [&](const size_t a, const size_t b) {
    return rowNodes[a].size() > rowNodes[b].size();
  });

  std::vector<size_t> nGP(deltasSparseGrid.nTG());
  for (size_t tgIdx = 0; tgIdx < nGP.size(); tgIdx++) {
    nGP[tgIdx] = deltasSparseGrid.getDomainTensorGrid(tgIdx).tensorGrid.nGP();
    nGridPoints_ += nGP[tgIdx];
  }

  tgsBySize_.resize(deltasSparseGrid.nTG());
  std::iota(tgsBySize_.begin(), tgsBySize_.end(), size_t{0});
  std::ranges::stable_sort(tgsBySize_,
                           [&](const size_t a, const size_t b) { return nGP[a] > nGP[b]; });
}

size_t DSGGlobalInterpIndex::memoryBytes() const noexcept {
  using tools::vectorBytes;
  size_t bytes = sizeof(*this) + coeffTrie_.heapBytes() + vectorBytes(rowOffset_) +
                 vectorBytes(rowDim_) + vectorBytes(rowsBySize_) + vectorBytes(tgsBySize_) +
                 vectorBytes(rowNodes) + vectorBytes(rowMethods) + vectorBytes(deltaOrder_) +
                 vectorBytes(weightStart_) + weightLayout_.heapBytes();
  for (const std::vector<double>& nodes : rowNodes) bytes += vectorBytes(nodes);
  return bytes;
}

void DSGGlobalInterpIndex::setRowOffsets(const DeltasSparseGrid& deltasSparseGrid) {
  // The maximum level per dimension is the one of the grid's nodes
  rowOffset_.assign(1, 0);
  for (size_t dim = 0; dim < deltasSparseGrid.nDim(); dim++) {
    rowOffset_.push_back(rowOffset_.back() + deltasSparseGrid.maxLvl(dim) + 1);
  }
}

/**
 * The regular unit lines are shared with every sparse grid of the same node family and with the
 * other dimensions of the same family (the batch returns duplicate keys as the same line).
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
  return deltasSparseGrid.getNodeStorage().getLines(keys);
}

void DSGGlobalInterpIndex::addRowsOfDim(const DeltasSparseGrid& deltasSparseGrid, const size_t dim,
                                        const std::vector<NodeLine>& lines) {
  const SGCoreAttributes& coreAttributes = deltasSparseGrid.getCoreAttributes();
  const LvlType boundaryLvlOffset = coreAttributes.getBoundaryLevelOffset();
  const NodeFamily* const nodeFamily = coreAttributes.getNodeFamilyForDim(dim);
  const Lvl2GPCntFunc lvl2GPCntFunc = coreAttributes.getLvl2GPCntFuncForDim(dim);
  const NodeIdxLvlMapFunc nodeIdxLvlMapFunc =
      nodeFamily->getNodeIdxMapFromDeltaTGLvlToRegularLvl(lvl2GPCntFunc);

  weightLayout_.appendSubVec(1);  // weights[dim]

  for (LvlType lvl = 0; lvl <= maxLvl(dim); lvl++) {
    // The nodes and the method of the tensor grids of level lvl in the SparseGrid operator
    const bool withBoundary = (lvl >= boundaryLvlOffset);
    const GPCntType nNodes = lvl2GPCntFunc(lvl) + (withBoundary ? 2 : 0);
    const std::span<const double> nodes = lines[row(dim, lvl)].nodes(withBoundary);
    assert(nodes.size() == nNodes);

    rowNodes.emplace_back(nodes.begin(), nodes.end());
    rowDim_.push_back(dim);
    rowMethods.push_back(nodeFamily->getInterpolationMethod(nNodes));
    weightStart_.push_back(deltaOrder_.size());

    for (LvlType deltaLvl = 0; deltaLvl <= lvl; deltaLvl++) {
      const GPCntType nDeltaNodes =
          tools::getDeltaNodeCnt(deltaLvl, lvl2GPCntFunc, deltaLvl == boundaryLvlOffset);

      for (GPCntType deltaNodeIdx = 0; deltaNodeIdx < nDeltaNodes; deltaNodeIdx++) {
        deltaOrder_.push_back(tools::deltas_sparse_grid_generation::mapDeltaNodeIdxToRegular(
            nDeltaNodes, nNodes, deltaLvl, lvl, deltaNodeIdx, nodeIdxLvlMapFunc,
            boundaryLvlOffset));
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
