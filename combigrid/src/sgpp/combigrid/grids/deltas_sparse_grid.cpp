// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <sgpp/combigrid/grids/deltas_sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid_base.hpp>
#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <sgpp/combigrid/grids/tensor_grid_selection.hpp>
#include <sgpp/combigrid/miscellaneous/sparse_grid_nodes/sparse_grid_nodes_handler.hpp>
#include <sgpp/combigrid/multiindices/ct_coeff_mi_closure.hpp>
#include <sgpp/combigrid/node_storage/node_storage.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/tools/sparse_grid_generation/sparse_grid_node_generation.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <stdexcept>
#include <utility>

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
  DeltasSparseGrid::assignTensorGrids(genInstr.genCTCoeffMIClosure());
}

DeltasSparseGrid::DeltasSparseGrid(const SGCoreAttributes& coreAttributes, NodeStorage& nodeStorage)
    : SparseGridBase(coreAttributes, nodeStorage, TGSelection::All) {
  checkedNested(coreAttributes);
}

void DeltasSparseGrid::assignTensorGrids(CTCoeffMIClosure closure) {
  misc::SGNodesHandler nodeHandler = tools::sparse_grid_node_generation::genSGNodesHandler(
      getCoreAttributes(), closure.maxLvls(), /*deltaNodes=*/true, getNodeStorage());
  setTensorGrids(std::move(closure), std::move(nodeHandler));
}

}  // namespace combigrid
}  // namespace sgpp
