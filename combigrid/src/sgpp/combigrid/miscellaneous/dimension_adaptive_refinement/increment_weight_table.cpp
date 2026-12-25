// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/increment_weight_table.hpp>
#include <sgpp/combigrid/miscellaneous/sparse_grid_nodes/sparse_grid_node_handler.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/interpolation_method.hpp>
#include <sgpp/combigrid/tools/collections/vector_bytes.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/increment_weights.hpp>
#include <sgpp/combigrid/tools/operators/global_interpolation/global_interpolation_tools.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <utility>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace misc {
namespace dim_adapt_ref {

IncrementWeightTable::IncrementWeightTable()
    : methodWeights_(&tools::global_interpolation::genWeightsOfFamily) {}

void IncrementWeightTable::extend(const SGCoreAttributes& coreAttributes,
                                  const SGNodeHandler& nodeHandler,
                                  const std::span<const base::DataVector> unitPoints) {
  methodWeights_.extend(coreAttributes, nodeHandler);
  methodWeights_.computeAllRowsSerially();
  nPoints_ = unitPoints.size();
  weightsOfDim_.resize(nodeHandler.nDim());
  allOnesOfDim_.resize(nodeHandler.nDim());

  for (size_t dim = 0; dim < nodeHandler.nDim(); dim++) {
    if (weightsOfDim_[dim].size() <= nodeHandler.maxLvl(dim)) {
      addLevels(coreAttributes, nodeHandler, unitPoints, dim);
    }
  }
}

// The storage is not initialized: its pages are touched by the threads that compute the weights.
void IncrementWeightTable::addLevels(const SGCoreAttributes& coreAttributes,
                                     const SGNodeHandler& nodeHandler,
                                     const std::span<const base::DataVector> unitPoints,
                                     const size_t dim) {
  const InterpolationMethod method =
      coreAttributes.getNodeFamilies()[dim]->getInterpolationMethod();

  for (auto lvl = static_cast<LvlType>(weightsOfDim_[dim].size()); lvl <= nodeHandler.maxLvl(dim);
       lvl++) {
    const std::span<const double> nodes = nodeHandler.unitNodes(dim, lvl);
    std::span<const double> coarseNodes, coarseMethodWeights;
    if (lvl > 0) {
      coarseNodes = nodeHandler.unitNodes(dim, lvl - 1);
      coarseMethodWeights = methodWeights_.weights(dim, lvl - 1);
    }

    const size_t size = nodes.size() * nPoints_;
    const auto weights = std::make_shared_for_overwrite<double[]>(size);
    tools::dim_adapt_ref::incrementWeights(*method, nodes, methodWeights_.weights(dim, lvl),
                                           coarseNodes, coarseMethodWeights, dim, unitPoints,
                                           weights.get());

    const bool allOnes =
        std::all_of(weights.get(), weights.get() + size, [](const double w) { return w == 1.0; });
    allOnesOfDim_[dim].resize(lvl);  // Drops the flag of a level whose weights could not be stored
    allOnesOfDim_[dim].push_back(allOnes ? 1 : 0);
    weightsOfDim_[dim].push_back(weights);
    nWeights_ += size;
  }
}

void IncrementWeightTable::clear() noexcept {
  methodWeights_.clear();
  nPoints_ = 0;
  nWeights_ = 0;
  weightsOfDim_.clear();
  allOnesOfDim_.clear();
}

size_t IncrementWeightTable::memoryBytes() const noexcept {
  using tools::vectorBytes;

  size_t bytes = methodWeights_.memoryBytes() + vectorBytes(weightsOfDim_) +
                 vectorBytes(allOnesOfDim_) + nWeights_ * sizeof(double);
  for (const auto& levels : weightsOfDim_) bytes += vectorBytes(levels);
  for (const auto& allOnes : allOnesOfDim_) bytes += vectorBytes(allOnes);
  return bytes;
}

}  // namespace dim_adapt_ref
}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
