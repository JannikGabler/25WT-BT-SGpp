// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file interpolation_without_boundary_nodes_test.cpp
 * @brief Boost.Test cases for the polynomial exactness of @c interpolate on levels without
 * boundary nodes.
 *
 * The interpolant on n nodes reproduces every polynomial of degree n - 1, whichever nodes they
 * are. The highest degree detects weights that belong to another node set, in particular to the
 * same number of nodes with the other boundary choice.
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/unit_test.hpp>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/functions/growth_functions/doubling_growth.hpp>
#include <sgpp/combigrid/functions/growth_functions/growth_function.hpp>
#include <sgpp/combigrid/functions/source_functions/source_function.hpp>
#include <sgpp/combigrid/functions/source_functions/vector_source_function.hpp>
#include <sgpp/combigrid/grids/deltas_sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/node_families/clenshaw_curtis_nodes.hpp>
#include <sgpp/combigrid/node_families/equidistant_nodes.hpp>
#include <sgpp/combigrid/node_families/first_type_chebyshev_nodes.hpp>
#include <sgpp/combigrid/operators/global_interpolation/deltas_sparse_grid_global_interpolation.hpp>
#include <sgpp/combigrid/operators/global_interpolation/global_interpolation.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/multiindex_vector_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <string>
#include <utility>
#include <vector>

#include "../../functions/growth_functions/growth_test_tools.hpp"

using namespace sgpp::combigrid;
using growth_test_tools::FuncGrowth;
using DataVector = sgpp::base::DataVector;

namespace {

/// Boundary level offset of grids without any boundary nodes.
constexpr LvlType NO_BOUNDARY = std::numeric_limits<LvlType>::max();

/// The product of the Chebyshev polynomials of the given degrees on [0, 1] (values in [-1, 1]).
class ChebyshevProduct {
 public:
  explicit ChebyshevProduct(std::vector<size_t> degrees) : degrees_(std::move(degrees)) {}

  double operator()(const DataVector& x) const {
    double result = 1.0;
    for (size_t k = 0; k < degrees_.size(); k++) {
      const double t = std::clamp(2.0 * x[k] - 1.0, -1.0, 1.0);
      result *= std::cos(static_cast<double>(degrees_[k]) * std::acos(t));
    }
    return result;
  }

 private:
  std::vector<size_t> degrees_;
};

/// Round-off bound for the degrees n - 1: nodes rounded to eps move the values by up to n^2 eps
/// (the slope of the Chebyshev polynomials at the ends).
double toleranceFor(const std::vector<size_t>& degrees) {
  double sum = 0.0;
  for (const size_t degree : degrees) sum += static_cast<double>((degree + 1) * (degree + 1));
  return 1e-14 * sum;
}

/// Checks that @c interpolate (scalar and vector-valued) on @p grid, whose combination is the
/// single tensor grid of the largest multi-index, reproduces the polynomial of the highest degrees.
template <typename Grid>
void checkExactness(const Grid& grid, const std::vector<size_t>& degrees, const std::string& what) {
  const ChebyshevProduct polynomial(degrees);
  const SourceFunc f(polynomial);
  const VectorSourceFunc vf(
      [&](const DataVector& x, const std::span<double> out) {
        out[0] = polynomial(x);
        out[1] = 1.0 - 2.0 * out[0];
      },
      2);

  for (const double t : {0.0, 0.004, 0.3217, 0.5, 0.871, 1.0}) {
    DataVector point(degrees.size());
    for (size_t k = 0; k < point.size(); k++) point[k] = (k % 2 == 0) ? t : 1.0 - 0.9 * t;
    const double exact = polynomial(point), tolerance = toleranceFor(degrees);
    BOOST_TEST_CONTEXT(what << " at " << point.toString()) {
      BOOST_CHECK_SMALL(interpolate(f, point, grid) - exact, tolerance);
      const DataVector values = interpolate(vf, point, grid);
      BOOST_CHECK_SMALL(values[0] - exact, tolerance);
      BOOST_CHECK_SMALL(values[1] - (1.0 - 2.0 * exact), 3.0 * tolerance);
    }
  }
}

std::string boundaryName(const LvlType boundary) {
  return boundary == NO_BOUNDARY ? " without boundary" : " b" + std::to_string(boundary);
}

/// Number of nodes of level @p lvl (with the boundary nodes from level @p boundary on).
size_t nNodes(const GrowthFunction& growth, const LvlType lvl, const LvlType boundary) {
  return growth->nInnerNodes(lvl) + (lvl >= boundary ? 2 : 0);
}

// Growths (strictly increasing or not) that give equal node counts with and without boundary
// nodes if the boundary nodes start at level 2:
// level 1 has 9 inner nodes ...
GPCntType nineInnerNodesOnLevelOne(const LvlType lvl) { return lvl == 0 ? 1 : 10 * lvl - 1; }
// ... level 2 has 7 + 2 nodes
GPCntType sevenInnerNodesOnLevelTwo(const LvlType lvl) { return lvl == 0 ? 1 : 4 * lvl - 1; }
// Level 1: 7 inner nodes, level 2: 5 + 2 nodes
GPCntType fewerInnerNodesOnLevelTwo(const LvlType lvl) { return lvl == 0 ? 1 : 9 - 2 * lvl; }

}  // namespace

BOOST_AUTO_TEST_SUITE(interpolation_without_boundary_nodes)

BOOST_AUTO_TEST_CASE(Clenshaw_Curtis_Levels_Reproduce_Polynomials) {
  // Every level occurs with and without boundary nodes
  for (const LvlType boundary :
       {LvlType{0}, LvlType{1}, LvlType{2}, LvlType{3}, LvlType{5}, NO_BOUNDARY}) {
    for (LvlType lvl = 0; lvl <= 6; lvl++) {
      MIVecSGGenInstr genInstr(LvlMIVec{{lvl}});
      genInstr.setNodeFamily(ClenshawCurtisNodes());
      genInstr.setGrowthFunction(DoublingGrowth());
      genInstr.setBoundaryLevelOffset(boundary);
      const std::vector<size_t> degrees = {nNodes(DoublingGrowth(), lvl, boundary) - 1};
      const std::string what = "L" + std::to_string(lvl) + boundaryName(boundary);
      checkExactness(SparseGrid(genInstr), degrees, "SG " + what);
      checkExactness(DeltasSparseGrid(genInstr), degrees, "DSG " + what);
    }
  }
}

BOOST_AUTO_TEST_CASE(Clenshaw_Curtis_Tensor_Grids_Reproduce_Polynomials) {
  // Offset 3: boundary nodes in the dimension of level 3 only
  for (const LvlType boundary : {LvlType{3}, NO_BOUNDARY}) {
    for (const LvlMI& mi : {LvlMI{2, 3}, LvlMI{3, 2, 1}, LvlMI{2, 0, 2, 3}}) {
      MIVecSGGenInstr genInstr(LvlMIVec(std::vector<LvlMI>{mi}));
      genInstr.setNodeFamily(ClenshawCurtisNodes());
      genInstr.setGrowthFunction(DoublingGrowth());
      genInstr.setBoundaryLevelOffset(boundary);
      std::vector<size_t> degrees;
      for (size_t k = 0; k < mi.size(); k++) {
        degrees.push_back(nNodes(DoublingGrowth(), mi[k], boundary) - 1);
      }
      const std::string what = "d" + std::to_string(mi.size()) + boundaryName(boundary);
      checkExactness(SparseGrid(genInstr), degrees, "SG " + what);
      checkExactness(DeltasSparseGrid(genInstr), degrees, "DSG " + what);
    }
  }
}

BOOST_AUTO_TEST_CASE(Equal_Node_Counts_With_And_Without_Boundary_Nodes) {
  // The same family and number of nodes in both dimensions, boundary nodes in one of them only.
  // The growths are not nested: SparseGrid only
  constexpr LvlType BOUNDARY = 2;
  const std::vector<std::vector<GrowthFunction>> growthPairs = {
      {FuncGrowth(nineInnerNodesOnLevelOne), FuncGrowth(sevenInnerNodesOnLevelTwo)},
      {FuncGrowth(fewerInnerNodesOnLevelTwo), FuncGrowth(fewerInnerNodesOnLevelTwo)}};
  const std::vector<std::pair<std::string, NodeFamily>> families = {
      {"cc", ClenshawCurtisNodes()},
      {"equi", EquidistantNodes()},
      {"cheb1", FirstTypeChebyshevNodes()}};
  for (const auto& [name, family] : families) {
    for (const std::vector<GrowthFunction>& growths : growthPairs) {
      for (const bool swapped : {false, true}) {
        const size_t inner = swapped ? 1 : 0, closed = 1 - inner;
        LvlMI mi(2);
        mi[inner] = BOUNDARY - 1;
        mi[closed] = BOUNDARY;
        MIVecSGGenInstr genInstr(LvlMIVec(std::vector<LvlMI>{mi}));
        genInstr.setNodeFamily(family);
        genInstr.setGrowthFunctionForDim(growths[0], inner);
        genInstr.setGrowthFunctionForDim(growths[1], closed);
        genInstr.setBoundaryLevelOffset(BOUNDARY);
        const size_t n = nNodes(growths[0], mi[inner], BOUNDARY);
        BOOST_REQUIRE_EQUAL(nNodes(growths[1], mi[closed], BOUNDARY), n);
        checkExactness(SparseGrid(genInstr), {n - 1, n - 1},
                       name + " n " + std::to_string(n) + (swapped ? " swapped" : ""));
      }
    }
  }
}

BOOST_AUTO_TEST_SUITE_END()
