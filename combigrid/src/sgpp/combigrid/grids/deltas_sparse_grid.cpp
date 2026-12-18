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
#include <sgpp/combigrid/node_storage/node_storage.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/dim_adapt_ref_engine.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <stdexcept>

using sgpp::combigrid::tools::dim_adapt_ref::DimAdaptRefEngine;

namespace sgpp {
namespace combigrid {

namespace {

/**
 * Returns @p coreAttributes after checking that their nodes are nested. Checked up front for all
 * dimensions and levels at once: the delta node generation of the node storage would report
 * only the first non-nested pair of node counts it generates.
 */
void checkedNested(const SGCoreAttributes& coreAttributes) {
  if (!coreAttributes.areNodesOfAllDimsNested()) {
    throw std::invalid_argument(
        "The nodes have to be nested in every dimension w.r.t. the level-to-grid-point-count "
        "function of that dimension.");
  }
}

}  // namespace

DeltasSparseGrid::DeltasSparseGrid(const SGGenInstr& genInstr, NodeStorage& nodeStorage)
    : DeltasSparseGrid(static_cast<const SGCoreAttributes&>(genInstr), nodeStorage) {
  getClosure() = genInstr.genCTCoeffMIClosure();
  DeltasSparseGrid::updateClosureDependentData();
}

DeltasSparseGrid::DeltasSparseGrid(const SGCoreAttributes& coreAttributes, NodeStorage& nodeStorage)
    : SparseGridBase(coreAttributes, misc::SGNodeHandler(nodeStorage, /*deltaNodes=*/true),
                     TGSelection::All) {
  checkedNested(coreAttributes);
}

/// @name Dimension-adaptive refinement
/// @{

/**
 * The indicators compute their values on regular tensor grids: the engine grows the closure with
 * call-local regular nodes of the grid's storage; the update (delta nodes of the grown closure,
 * order, meta values, cache) follows once at the end.
 */
DimAdaptRefStatistics DeltasSparseGrid::refine(DimAdaptRefIndicator& indicator,
                                               const DimAdaptRefCriteria& criteria) {
  misc::SGNodeHandler regularNodes(getNodeStorage(), /*deltaNodes=*/false);
  DimAdaptRefEngine engine(getCoreAttributes(), getClosure(), regularNodes, indicator, criteria);
  const DimAdaptRefStatistics stats = engine.run();

  if (stats.addedTensorGrids > 0) {
    updateClosureDependentData();
  }

  return stats;
}

/// @}

}  // namespace combigrid
}  // namespace sgpp
