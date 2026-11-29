// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <sgpp/combigrid/grids/deltas_sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid_base.hpp>
#include <sgpp/combigrid/node_storage/node_storage.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <stdexcept>
#include <utility>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace {

/**
 * Checks that the nodes of @p genInstr are nested and returns its full multi-index set (the
 * downwards closure, with zero coefficients) with the coefficients. Checked up front for all
 * dimensions and levels at once: the delta node generation of the node storage would report
 * only the first non-nested pair of node counts it generates.
 */
std::pair<LvlMIVec, std::vector<CTCoeffType>> genNestedFullMIVecWithCoeffs(
    const SGGenInstr& genInstr) {
  if (!genInstr.areNodesOfAllDimsNested()) {
    throw std::invalid_argument(
        "The nodes have to be nested in every dimension w.r.t. the level-to-grid-point-count "
        "function of that dimension.");
  }
  return genInstr.genFullMIVecWithCoeffs();
}

}  // namespace

/// @name Constructors
/// @{

DeltasSparseGrid::DeltasSparseGrid(const SGGenInstr& genInstr, NodeStorage& nodeStorage)
    : SparseGridBase(genInstr, genNestedFullMIVecWithCoeffs(genInstr), true, nodeStorage) {}

/// @}

}  // namespace combigrid
}  // namespace sgpp
