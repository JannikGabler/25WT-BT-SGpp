// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_criteria.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_indicator.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_statistics.hpp>
#include <sgpp/combigrid/grids/deltas_sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid_base.hpp>
#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <sgpp/combigrid/grids/tensor_grid_selection.hpp>
#include <sgpp/combigrid/miscellaneous/sparse_grid_nodes/sparse_grid_node_handler.hpp>
#include <sgpp/combigrid/multiindices/ct_coeff_mi_closure.hpp>
#include <sgpp/combigrid/node_cache/node_cache.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/dim_adapt_ref_engine.hpp>
#include <sgpp/combigrid/tools/sparse_grid_generation/deltas_sparse_grid_generation.hpp>
#include <sgpp/combigrid/type_defs.hpp>

using sgpp::combigrid::tools::dim_adapt_ref::DimAdaptRefEngine;

namespace sgpp {
namespace combigrid {

DeltasSparseGrid::DeltasSparseGrid(const SGGenInstr& genInstr, NodeCache& nodeCache)
    : DeltasSparseGrid(static_cast<const SGCoreAttributes&>(genInstr), nodeCache) {
  getClosure() = genInstr.genCTCoeffMIClosure();
  DeltasSparseGrid::updateClosureDependentData();
}

DeltasSparseGrid::DeltasSparseGrid(const SGCoreAttributes& coreAttributes, NodeCache& nodeCache)
    : SparseGridBase(coreAttributes, misc::SGNodeHandler(nodeCache, /*deltaNodes=*/true),
                     TGSelection::All) {}

/// @name Dimension-adaptive refinement
/// @{

/**
 * The indicators compute their values on regular tensor grids: the engine grows the closure with
 * call-local regular nodes of the grid's cache; the update (delta nodes of the grown closure,
 * order, meta values, cache) follows once at the end.
 */
DimAdaptRefStatistics DeltasSparseGrid::refine(DimAdaptRefIndicator& indicator,
                                               const DimAdaptRefCriteria& criteria) {
  misc::SGNodeHandler regularNodes(getNodeCache(), /*deltaNodes=*/false);
  DimAdaptRefEngine engine(getCoreAttributes(), getClosure(), regularNodes, indicator, criteria);
  const DimAdaptRefStatistics stats = engine.run();

  if (stats.addedTensorGrids > 0) {
    updateClosureDependentData();
  }

  return stats;
}

/// @}

/// Checked before the delta nodes are generated: an own generator of a node family need not notice
/// that two sets are not nested.
void DeltasSparseGrid::updateClosureDependentData() {
  tools::deltas_sparse_grid_generation::checkNestedNodes(getCoreAttributes(), getSGNodeHandler(),
                                                         getClosure().maxLvls());
  SparseGridBase::updateClosureDependentData();
}

}  // namespace combigrid
}  // namespace sgpp
