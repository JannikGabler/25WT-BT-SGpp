// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/quad_weights_per_level.hpp>
#include <sgpp/combigrid/miscellaneous/sparse_grid_nodes/sparse_grid_node_handler.hpp>
#include <sgpp/combigrid/node_families/node_set.hpp>
#include <sgpp/combigrid/tools/collections/vector_bytes.hpp>
#include <sgpp/combigrid/tools/operators/quadrature/quadrature_tools.hpp>
#include <sgpp/combigrid/tools/sparse_grid_generation/sparse_grid_node_generation.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <utility>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace misc {
namespace dim_adapt_ref {

void QuadWeightsPerLevel::extend(const SGCoreAttributes& coreAttributes,
                                 const SGNodeHandler& nodeHandler,
                                 const std::span<const LvlType> maxLvls) {
  weightsOfDim_.resize(maxLvls.size());

  for (size_t dim = 0; dim < maxLvls.size(); dim++) {
    std::vector<const double*>& perLvl = weightsOfDim_[dim];

    for (auto lvl = static_cast<LvlType>(perLvl.size()); lvl <= maxLvls[dim]; lvl++) {
      assert(lvl <= nodeHandler.maxLvl(dim));

      perLvl.push_back(listOf(tools::sparse_grid_node_generation::regularNodeSet(
          coreAttributes, nodeHandler.nodeCache(), dim, lvl)));
    }
  }
}

void QuadWeightsPerLevel::clear() noexcept {
  weightsOfDim_.clear();
  lists_.clear();
  setOfList_.clear();
}

size_t QuadWeightsPerLevel::memoryBytes() const noexcept {
  size_t bytes = tools::vectorBytes(weightsOfDim_) + tools::vectorBytes(lists_);

  for (const std::vector<const double*>& perLvl : weightsOfDim_)
    bytes += tools::vectorBytes(perLvl);
  for (const std::vector<double>& list : lists_) bytes += tools::vectorBytes(list);
  bytes += tools::vectorBytes(setOfList_);

  return bytes;
}

/// The list is moved into lists_: its buffer (and the pointers to it) stays where it is.
const double* QuadWeightsPerLevel::listOf(const NodeSet& set) {
  const auto found = std::ranges::find(setOfList_, set);
  if (found != setOfList_.end()) {
    return lists_[static_cast<size_t>(found - setOfList_.begin())].data();
  }

  std::vector<double> weights(set.size());
  tools::quadrature::genWeightsOfFamily(set, weights);
  lists_.push_back(std::move(weights));
  setOfList_.push_back(set);
  return lists_.back().data();
}

}  // namespace dim_adapt_ref
}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
