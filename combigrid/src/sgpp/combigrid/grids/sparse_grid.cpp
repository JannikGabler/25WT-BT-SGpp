// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_criteria.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_indicator.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_statistics.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid_base.hpp>
#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <sgpp/combigrid/grids/tensor_grid_selection.hpp>
#include <sgpp/combigrid/miscellaneous/sparse_grid_nodes/sparse_grid_nodes_handler.hpp>
#include <sgpp/combigrid/multiindices/ct_coeff_mi_closure.hpp>
#include <sgpp/combigrid/node_storage/node_storage.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/refinement_engine.hpp>
#include <sgpp/combigrid/tools/sparse_grid_generation/sparse_grid_node_generation.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <utility>

namespace sgpp {
namespace combigrid {

/// @name Constructors
/// @{

SparseGrid::SparseGrid(const SGGenInstr& genInstr, NodeStorage& nodeStorage)
    : SparseGrid(static_cast<const SGCoreAttributes&>(genInstr), nodeStorage) {
  SparseGrid::assignTensorGrids(genInstr.genCTCoeffMIClosure());
}

SparseGrid::SparseGrid(const SGCoreAttributes& coreAttributes, NodeStorage& nodeStorage)
    : SparseGridBase(coreAttributes, nodeStorage, TGSelection::NonZeroCoeff) {}

void SparseGrid::assignTensorGrids(CTCoeffMIClosure closure) {
  misc::SGNodesHandler nodeHandler = genNodes(closure);
  setTensorGrids(std::move(closure), std::move(nodeHandler));
}

misc::SGNodesHandler SparseGrid::genNodes(const CTCoeffMIClosure& closure) const {
  return tools::sparse_grid_node_generation::genSGNodesHandler(
      getCoreAttributes(), closure.maxLvls(), /*deltaNodes=*/false, getNodeStorage());
}

/// @}

/// @name Dimension-adaptive refinement
/// @{

/// The engine grows the grid's closure in place; nodes, order and meta values follow once at the
/// end (a call that adds nothing leaves the grid as it is).
DimAdaptRefStatistics SparseGrid::refine(DimAdaptRefIndicator& indicator,
                                         const DimAdaptRefCriteria& criteria) {
  DimAdaptRefStatistics stats =
      tools::dim_adapt_ref::refine(*this, getClosure(), indicator, criteria);
  if (stats.addedTensorGrids > 0) tensorGridsUpdated(genNodes(getCTCoeffMIClosure()));
  return stats;
}

/// @}

}  // namespace combigrid
}  // namespace sgpp
