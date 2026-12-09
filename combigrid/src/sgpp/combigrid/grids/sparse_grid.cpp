// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <cassert>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_criteria.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_indicator.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_statistics.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid_base.hpp>
#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <sgpp/combigrid/miscellaneous/sparse_grid_nodes/sparse_grid_nodes_handler.hpp>
#include <sgpp/combigrid/node_storage/node_storage.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/refinement_engine.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/refinement_result.hpp>
#include <sgpp/combigrid/tools/sparse_grid_generation/sparse_grid_node_generation.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <utility>
#include <vector>

namespace sgpp {
namespace combigrid {

/// @name Constructors
/// @{

SparseGrid::SparseGrid(const SGGenInstr& genInstr, NodeStorage& nodeStorage)
    : SparseGrid(static_cast<const SGCoreAttributes&>(genInstr), nodeStorage) {
  SparseGrid::assignTensorGrids(genInstr.genReducedMIVecWithCoeffs());
}

SparseGrid::SparseGrid(const SGCoreAttributes& coreAttributes, NodeStorage& nodeStorage)
    : SparseGridBase(coreAttributes, nodeStorage) {}

void SparseGrid::assignTensorGrids(std::pair<LvlMIVec, std::vector<CTCoeffType>> mis) {
  assert(std::ranges::find(mis.second, CTCoeffType{0}) == mis.second.end());
  misc::SGNodesHandler nodeHandler = tools::sparse_grid_node_generation::genSGNodesHandler(
      getCoreAttributes(), mis.first, /*deltaNodes=*/false, getNodeStorage());
  setTensorGrids(std::move(mis), std::move(nodeHandler));
}

/// @}

/// @name Dimension-adaptive refinement
/// @{

DimAdaptRefStatistics SparseGrid::refine(DimAdaptRefIndicator& indicator,
                                         const DimAdaptRefCriteria& criteria) {
  tools::dim_adapt_ref::RefinementResult result =
      tools::dim_adapt_ref::refine(*this, indicator, criteria);
  // virtual: the grid type's own assignment; a SparseGrid stores the non-zero coefficients
  assignTensorGrids(result.closure.tensorGrids(/*nonZeroOnly=*/true));
  return std::move(result.statistics);
}

/// @}

}  // namespace combigrid
}  // namespace sgpp
