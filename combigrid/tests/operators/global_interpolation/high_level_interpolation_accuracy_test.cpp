// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file high_level_interpolation_accuracy_test.cpp
 * @brief Boost.Test cases for the accuracy of @c interpolate with many nodes per level: the
 * closed-form weights of the Chebyshev nodes keep the interpolant of a smooth function accurate
 * to round-off at high levels, also at the ends of the domain and without boundary nodes (where the
 * interpolant extrapolates from the inner nodes).
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/unit_test.hpp>

#include <algorithm>
#include <cmath>
#include <limits>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/functions/level_to_grid_point_count_functions/level_to_grid_point_count_functions.hpp>
#include <sgpp/combigrid/functions/source_functions/source_function.hpp>
#include <sgpp/combigrid/grids/deltas_sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/node_families/getter/clenshaw_curtis_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/getter/first_type_chebyshev_nodes_getter.hpp>
#include <sgpp/combigrid/operators/global_interpolation/deltas_sparse_grid_global_interpolation.hpp>
#include <sgpp/combigrid/operators/global_interpolation/global_interpolation.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/type_defs.hpp>

using namespace sgpp::combigrid;
using DataVector = sgpp::base::DataVector;

namespace {

/// Resolved to round-off from level 4 on.
double smooth(const DataVector& x) { return std::exp(0.7 * x[0]); }

/// The largest error of @c interpolate on @p grid at the ends, near the ends and inside.
template <typename Grid>
double maxError(const Grid& grid) {
  const SourceFunc f(smooth);
  double error = 0.0;
  for (const double x : {0.0, 1.0, 1e-9, 1.0 - 1e-9, 0.0004, 0.3217, 0.77}) {
    const DataVector point{x};
    error = std::max(error, std::abs(interpolate(f, point, grid) - smooth(point)));
  }
  return error;
}

CompleteSGGenInstr makeGenInstr(NodeFamily* const family, const LvlType lvl,
                                const LvlType boundaryLvlOffset) {
  CompleteSGGenInstr genInstr(lvl, 1);
  genInstr.setNodeFamily(family);
  genInstr.setLvl2GPCntFunc(doublingLvl2GPCntFunction);
  genInstr.setBoundaryLevelOffset(boundaryLvlOffset);
  return genInstr;
}

constexpr LvlType NO_BOUNDARY = std::numeric_limits<LvlType>::max();

}  // namespace

BOOST_AUTO_TEST_SUITE(high_level_interpolation_accuracy)

BOOST_AUTO_TEST_CASE(Clenshaw_Curtis_Nodes_Without_Boundary_Nodes) {
  // Up to 32767 inner nodes (level 14); the generic O(n^2) weights gave errors of 2e-8 there
  for (LvlType lvl = 12; lvl <= 14; lvl++) {
    const CompleteSGGenInstr genInstr = makeGenInstr(getClenshawCurtisNodes(), lvl, NO_BOUNDARY);
    BOOST_TEST_CONTEXT("level " << lvl) {
      BOOST_CHECK_SMALL(maxError(SparseGrid(genInstr)), 1e-12);
      // The deltas sparse grid adds the weighted values in delta order: at the ends (extrapolation:
      // basis values of alternating sign, sum of their magnitudes about n), the delta nodes of a
      // level have the same sign, and the plain sum loses about n eps
      BOOST_CHECK_SMALL(maxError(DeltasSparseGrid(genInstr)), 1e-9);
    }
  }
}

BOOST_AUTO_TEST_CASE(First_Type_Chebyshev_Nodes) {
  // With and without the boundary nodes (with them, the generic weights gave 1e-10 at level 13)
  for (const LvlType offset : {LvlType{0}, NO_BOUNDARY}) {
    for (LvlType lvl = 12; lvl <= 13; lvl++) {
      const CompleteSGGenInstr genInstr = makeGenInstr(getFirstTypeChebyshevNodes(), lvl, offset);
      BOOST_TEST_CONTEXT("level " << lvl << " offset " << offset) {
        BOOST_CHECK_SMALL(maxError(SparseGrid(genInstr)), 1e-12);
      }
    }
  }
}

BOOST_AUTO_TEST_SUITE_END()
