// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file grid_outlives_generation_instruction_test.cpp
 * @brief Boost.Test cases verifying that a @c SparseGrid / @c DeltasSparseGrid does not depend on
 * its generation instruction after construction: the grid outlives an @c MIVecSGGenInstr and the
 * @c LvlMIVec it references (both destroyed right after the construction), keeps the
 * instruction's grid-defining attributes and gives the same operator results as a grid whose
 * instruction is still alive.
 *
 * Instruction and multi-index vector live on the heap, so that a later access to them is a
 * use-after-free that AddressSanitizer reports.
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/tools/context.hpp>
#include <boost/test/unit_test.hpp>

#include <memory>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/functions/level_to_grid_point_count_functions/level_to_grid_point_count_functions.hpp>
#include <sgpp/combigrid/functions/source_functions/source_function.hpp>
#include <sgpp/combigrid/grids/deltas_sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/multiindices/multiindex_vector.hpp>
#include <sgpp/combigrid/node_families/getter/clenshaw_curtis_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/getter/equidistant_nodes_getter.hpp>
#include <sgpp/combigrid/operators/global_interpolation/deltas_sparse_grid_global_interpolation.hpp>
#include <sgpp/combigrid/operators/global_interpolation/global_interpolation.hpp>
#include <sgpp/combigrid/operators/linear_interpolation/deltas_sparse_grid_linear_interpolation.hpp>
#include <sgpp/combigrid/operators/linear_interpolation/linear_interpolation.hpp>
#include <sgpp/combigrid/operators/quadrature/deltas_sparse_grid_quadrature.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/multiindex_vector_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <vector>

using namespace sgpp::combigrid;
using sgpp::base::DataVector;

namespace {

/// Downwards-closed only after the closure: exercises the instruction's closure computation.
const std::vector<LvlMI> INPUT_MIS{{3, 0}, {1, 2}, {0, 3}};
const HyperCubeArea TEST_DOMAIN{{-1.0, 2.0}, {0.5, 1.5}};

/// Sets the grid-defining attributes of the instructions of this file (nested nodes).
void configure(MIVecSGGenInstr& genInstr) {
  genInstr.setNodeFamilies({getClenshawCurtisNodes(), getEquidistantNodes()});
  genInstr.setLvl2GPCntFunc(doublingLvl2GPCntFunction);
  genInstr.setBoundaryLevelOffset(1);
  genInstr.setDomain(TEST_DOMAIN);
}

/**
 * Builds a grid of type @p Grid from a heap-allocated @c MIVecSGGenInstr and @c LvlMIVec and
 * destroys both (the vector first) before returning the grid.
 */
template <typename Grid>
std::unique_ptr<const Grid> buildFromTemporaryInstr() {
  auto miVec = std::make_unique<LvlMIVec>(INPUT_MIS);
  auto genInstr = std::make_unique<MIVecSGGenInstr>(*miVec);
  configure(*genInstr);

  auto grid = std::make_unique<const Grid>(*genInstr);
  miVec.reset();
  genInstr.reset();
  return grid;
}

double integrand(const DataVector& x) { return 1.0 + x[0] * x[0] * x[1] - 0.5 * x[1]; }

/// Compares attributes, tensor grids and operator results of @p grid with @p reference.
template <typename Grid>
void checkSameAsReference(const Grid& grid, const Grid& reference) {
  const auto& attributes = grid.getCoreAttributes();
  const auto& expected = reference.getCoreAttributes();
  BOOST_CHECK_EQUAL(attributes.nDim(), expected.nDim());
  BOOST_CHECK_EQUAL(attributes.getBoundaryLevelOffset(), expected.getBoundaryLevelOffset());
  BOOST_CHECK(attributes.getDomain() == TEST_DOMAIN);
  BOOST_CHECK(attributes.getNodeFamilies() == expected.getNodeFamilies());
  BOOST_CHECK(attributes.getLvl2GPCntFuncs() == expected.getLvl2GPCntFuncs());

  BOOST_CHECK_EQUAL(grid.nTG(), reference.nTG());
  BOOST_CHECK(grid == reference);  // levels, coefficients and domain nodes

  const SourceFunc sourceFunc(integrand);
  const DataVector point{0.3, 0.9};
  const double tol = 1e-13;
  BOOST_CHECK_CLOSE_FRACTION(quadrature(sourceFunc, grid), quadrature(sourceFunc, reference), tol);
  BOOST_CHECK_CLOSE_FRACTION(interpolate(sourceFunc, point, grid),
                             interpolate(sourceFunc, point, reference), tol);
  BOOST_CHECK_CLOSE_FRACTION(interpolateLinear(sourceFunc, point, grid),
                             interpolateLinear(sourceFunc, point, reference), tol);
}

/// Grid of type @p Grid from an instruction (and vector) that stay alive during the checks.
template <typename Grid>
void checkGridOutlivesInstr() {
  const std::unique_ptr<const Grid> grid = buildFromTemporaryInstr<Grid>();

  const LvlMIVec miVec(INPUT_MIS);
  MIVecSGGenInstr genInstr(miVec);
  configure(genInstr);
  const Grid reference(genInstr);

  checkSameAsReference(*grid, reference);
}

}  // namespace

BOOST_AUTO_TEST_SUITE(Grid_outlives_generation_instruction)

BOOST_AUTO_TEST_CASE(Sparse_Grid_Outlives_MIVec_Gen_Instr_And_Its_MIVec) {
  checkGridOutlivesInstr<SparseGrid>();
}

BOOST_AUTO_TEST_CASE(Deltas_Sparse_Grid_Outlives_MIVec_Gen_Instr_And_Its_MIVec) {
  checkGridOutlivesInstr<DeltasSparseGrid>();
}

BOOST_AUTO_TEST_SUITE_END()
