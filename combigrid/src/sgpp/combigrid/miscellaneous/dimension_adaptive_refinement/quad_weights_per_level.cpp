// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <cassert>
#include <cstddef>
#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/quad_weights_per_level.hpp>
#include <sgpp/combigrid/miscellaneous/sparse_grid_nodes/sparse_grid_node_handler.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/quadrature_rule.hpp>
#include <sgpp/combigrid/tools/collections/vector_bytes.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace misc {
namespace dim_adapt_ref {

void QuadWeightsPerLevel::extend(const SGCoreAttributes& coreAttributes, const SGNodeHandler& nodes,
                                 const std::span<const LvlType> maxLvls) {
  const LvlType boundaryLvlOffset = coreAttributes.getBoundaryLevelOffset();
  weightsOfDim_.resize(maxLvls.size());

  for (size_t dim = 0; dim < maxLvls.size(); dim++) {
    std::vector<const double*>& perLvl = weightsOfDim_[dim];
    const NodeFamily* const family = coreAttributes.getNodeFamilyForDim(dim);

    for (auto lvl = static_cast<LvlType>(perLvl.size()); lvl <= maxLvls[dim]; lvl++) {
      assert(lvl <= nodes.maxLvl(dim));
      const GPCntType nNodes = nodes.nNodes(dim, lvl);
      perLvl.push_back(listOf(family->getQuadRule(nNodes, lvl >= boundaryLvlOffset), nNodes));
    }
  }
}

void QuadWeightsPerLevel::clear() noexcept {
  weightsOfDim_.clear();
  lists_.clear();
  listOfRule_.clear();
}

/// The hash maps are counted by their entries (approximately).
size_t QuadWeightsPerLevel::memoryBytes() const noexcept {
  size_t bytes = tools::vectorBytes(weightsOfDim_) + tools::vectorBytes(lists_);

  for (const std::vector<const double*>& perLvl : weightsOfDim_)
    bytes += tools::vectorBytes(perLvl);
  for (const std::vector<double>& list : lists_) bytes += tools::vectorBytes(list);
  for (const auto& [rule, lists] : listOfRule_) bytes += lists.size() * 4 * sizeof(size_t);

  return bytes;
}

/// The list is moved into lists_: its buffer (and the pointers to it) stays where it is.
const double* QuadWeightsPerLevel::listOf(const QuadRule* const rule, const GPCntType nNodes) {
  std::unordered_map<GPCntType, size_t>& lists = listOfRule_[rule];

  const auto found = lists.find(nNodes);
  if (found != lists.end()) {
    return lists_[found->second].data();
  }

  std::vector<double> weights(nNodes);
  rule->genWeightsInplace(weights);
  lists_.push_back(std::move(weights));
  lists.emplace(nNodes, lists_.size() - 1);
  return lists_.back().data();
}

}  // namespace dim_adapt_ref
}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
