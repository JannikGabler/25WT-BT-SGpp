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
#include <sgpp/combigrid/miscellaneous/sparse_grid_nodes/sparse_grid_node_handler.hpp>
#include <sgpp/combigrid/multiindices/ct_coeff_mi_closure.hpp>
#include <sgpp/combigrid/node_storage/node_storage.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/dim_adapt_ref_engine.hpp>
#include <sgpp/combigrid/type_defs.hpp>

using sgpp::combigrid::tools::dim_adapt_ref::DimAdaptRefEngine;

namespace sgpp {
namespace combigrid {

/// @name Constructors
/// @{

SparseGrid::SparseGrid(const SGGenInstr& genInstr, NodeStorage& nodeStorage)
    : SparseGrid(static_cast<const SGCoreAttributes&>(genInstr), nodeStorage) {
  getClosure() = genInstr.genCTCoeffMIClosure();
  SparseGrid::updateClosureDependentData();
}

SparseGrid::SparseGrid(const SGCoreAttributes& coreAttributes, NodeStorage& nodeStorage)
    : SparseGridBase(coreAttributes, misc::SGNodeHandler(nodeStorage, /*deltaNodes=*/false),
                     TGSelection::NonZeroCoeff) {}

/// @}

/// @name Dimension-adaptive refinement
/// @{

/// The engine grows the grid's closure and nodes in place; the update (order, meta values; the
/// nodes are current) follows once at the end (a call that adds nothing leaves the grid as it is).
DimAdaptRefStatistics SparseGrid::refine(DimAdaptRefIndicator& indicator,
                                         const DimAdaptRefCriteria& criteria) {
  DimAdaptRefEngine engine(getCoreAttributes(), getClosure(), getNodeHandler(), indicator,
                           criteria);
  const DimAdaptRefStatistics stats = engine.run();

  if (stats.addedTensorGrids > 0) {
    updateClosureDependentData();
  }

  return stats;
}

/// @}

}  // namespace combigrid
}  // namespace sgpp
