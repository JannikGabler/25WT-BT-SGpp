// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <bit>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/new_node_counts.hpp>
#include <sgpp/combigrid/miscellaneous/sparse_grid_nodes/sparse_grid_node_handler.hpp>
#include <sgpp/combigrid/tools/collections/vector_bytes.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace misc {
namespace dim_adapt_ref {

void NewNodeCounts::extend(const SGNodeHandler& nodeHandler,
                           const std::span<const LvlType> maxLvls) {
  countsOfDim_.resize(maxLvls.size());

  for (size_t dim = 0; dim < maxLvls.size(); dim++) {
    if (countsOfDim_[dim].size() <= maxLvls[dim]) {
      computeDim(nodeHandler, dim, maxLvls[dim]);
    }
  }
}

size_t NewNodeCounts::memoryBytes() const noexcept {
  size_t bytes = tools::vectorBytes(countsOfDim_);

  for (const std::vector<GPCntType>& counts : countsOfDim_) {
    bytes += tools::vectorBytes(counts);
  }

  return bytes;
}

/**
 * Recomputes the whole dimension (the levels are few and small): the bit patterns of the domain
 * nodes of the levels below are kept sorted, a node of the next level is new if its pattern is not
 * among them. Bit patterns, as the cache's keys: -0.0 and 0.0 are different nodes.
 */
void NewNodeCounts::computeDim(const SGNodeHandler& nodeHandler, const size_t dim,
                               const LvlType maxLvl) {
  assert(maxLvl <= nodeHandler.maxLvl(dim));

  std::vector<GPCntType>& counts = countsOfDim_[dim];
  counts.assign(maxLvl + 1, 0);
  std::vector<uint64_t> seen, level, merged;

  for (LvlType lvl = 0; lvl <= maxLvl; lvl++) {
    level.clear();
    for (const double node : nodeHandler.domainNodes(dim, lvl)) {
      level.push_back(std::bit_cast<uint64_t>(node));
    }
    std::ranges::sort(level);

    for (const uint64_t pattern : level) {
      if (!std::ranges::binary_search(seen, pattern)) counts[lvl]++;
    }

    merged.clear();
    std::ranges::set_union(seen, level, std::back_inserter(merged));
    seen.swap(merged);
  }
}

}  // namespace dim_adapt_ref
}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
