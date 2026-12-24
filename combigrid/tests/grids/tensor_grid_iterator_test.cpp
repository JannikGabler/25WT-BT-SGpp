// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file tensor_grid_iterator_test.cpp
 * @brief Boost.Test cases for iterating the grid points of a @c TensorGrid
 * (@c TensorGrid::gridPointsImmutable()) and the iterator interface.
 */

#define BOOST_TEST_DYN_LINK

#include <algorithm>
#include <boost/test/tools/context.hpp>
#include <boost/test/tools/old/interface.hpp>
#include <boost/test/unit_test.hpp>
#include <cstddef>
#include <iterator>
#include <ranges>
#include <sgpp/base/datatypes/DataMatrix.hpp>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/base/tools/RandomNumberGenerator.hpp>
#include <sgpp/combigrid/functions/growth_functions/doubling_growth.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/grids/tensor_grid.hpp>
#include <sgpp/combigrid/miscellaneous/iterators/tensor_grid_iterator.hpp>
#include <sgpp/combigrid/miscellaneous/tensor_grid/tensor_grid_combination_technique_data.hpp>
#include <sgpp/combigrid/node_cache/node_cache.hpp>
#include <sgpp/combigrid/node_cache/node_cache_getter.hpp>
#include <sgpp/combigrid/node_cache/node_line_key.hpp>
#include <sgpp/combigrid/node_families/clenshaw_curtis_nodes.hpp>
#include <sgpp/combigrid/node_families/equidistant_nodes.hpp>
#include <sgpp/combigrid/node_families/first_type_chebyshev_nodes.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <string>
#include <utility>
#include <vector>

using sgpp::combigrid::misc::TensorGridImmutableRange;
using sgpp::combigrid::misc::TensorGridIteratorElement;
using namespace sgpp::combigrid;
using sgpp::base::DataVector;

namespace {

sgpp::base::RandomNumberGenerator& randGen = sgpp::base::RandomNumberGenerator::getInstance();

/**
 * Tensor grid with the given per-dimension counts and random node positions: per dimension a line
 * of a random node family on a random interval, its inner nodes or (randomly, where the count
 * allows it) all its nodes including the boundary.
 */
TensorGrid randomTensorGrid(const GPMI& nGPPerDim) {
  const std::vector<NodeFamily> families = {EquidistantNodes(), ClenshawCurtisNodes(),
                                            FirstTypeChebyshevNodes()};
  std::vector<NodeLineKey> keys;
  std::vector<bool> includeBoundary;
  for (const GPCntType nGP : nGPPerDim) {
    const bool boundary = nGP >= 2 && randGen.getUniformIndexRN(2) == 1;
    const double lower = randGen.getUniformRN(-3.0, 1.0);
    keys.push_back(NodeLineKey{families[randGen.getUniformIndexRN(families.size())],
                               boundary ? nGP - 2 : nGP,
                               0,
                               {lower, lower + randGen.getUniformRN(0.5, 4.0)}});
    includeBoundary.push_back(boundary);
  }
  return TensorGrid(getGlobalNodeCache().getLines(keys), includeBoundary);
}

/// Random tensor grid with 1 to @p maxDim dimensions and 1 to @p maxCnt nodes per dimension.
TensorGrid randomTensorGrid(const size_t maxDim, const size_t maxCnt) {
  GPMI nGPPerDim(1 + randGen.getUniformIndexRN(maxDim));
  for (GPCntType& nGP : nGPPerDim) {
    nGP = static_cast<GPCntType>(1 + randGen.getUniformIndexRN(maxCnt));
  }
  return randomTensorGrid(nGPPerDim);
}

std::string describe(const TensorGrid& tg) {
  std::string result = "Grid-point counts:";
  for (const GPCntType nGP : tg.getGPCntPerDim()) {
    result += " " + std::to_string(nGP);
  }
  return result;
}

/// Checks one yielded element against the linear-index access of the tensor grid. The
/// coordinates are compared exactly: the iterators copy the node positions.
void checkPoint(const TensorGrid& tg, const size_t idx,
                const misc::TensorGridIteratorElement& point) {
  BOOST_REQUIRE_LT(idx, tg.nGP());
  BOOST_REQUIRE_EQUAL(point.mi.size(), tg.nDim());
  BOOST_REQUIRE_EQUAL(point.gp.size(), tg.nDim());

  DataVector expectedGP(tg.nDim());
  GPMI expectedMI(tg.nDim());
  tg.getGridPointAndMI(idx, expectedGP, expectedMI);

  BOOST_CHECK(point.mi == expectedMI);
  BOOST_CHECK_EQUAL(point.mi.toLinearIndex(tg.getGPCntPerDim()), idx);
  for (size_t dim = 0; dim < tg.nDim(); dim++) {
    BOOST_CHECK_EQUAL(point.gp[dim], expectedGP[dim]);
  }
}

/// Iterates @p tg read-only and checks every element and the number of elements.
void checkConstIteration(const TensorGrid& tg) {
  BOOST_TEST_CONTEXT(describe(tg)) {
    size_t idx = 0;
    for (const TensorGridIteratorElement& point : tg.gridPointsImmutable()) {
      checkPoint(tg, idx, point);
      idx++;
    }
    BOOST_CHECK_EQUAL(idx, tg.nGP());
  }
}

/// Tensor grids that exercise the carry logic of the iterators.
std::vector<TensorGrid> edgeCaseGrids() {
  const std::vector<GPMI> counts = {{1},
                                    {5},
                                    {1, 1},
                                    {1, 1, 1},
                                    {4, 1},
                                    {1, 4},
                                    {1, 3, 1, 2, 1},
                                    {2, 1, 1, 3},
                                    {1, 1, 1, 6},
                                    {3, 3, 3, 3},
                                    {2, 2, 2, 2, 2, 2, 2},
                                    {1, 1, 7, 1, 3, 1, 1, 5, 1, 3}};
  std::vector<TensorGrid> grids;
  for (const GPMI& nGPPerDim : counts) {
    grids.push_back(randomTensorGrid(nGPPerDim));
  }
  return grids;
}

/// Tensor grids without grid points.
std::vector<TensorGrid> emptyGrids() {
  std::vector<TensorGrid> grids;
  grids.push_back(TensorGrid());
  grids.push_back(randomTensorGrid(GPMI{0}));
  grids.push_back(randomTensorGrid(GPMI{0, 3}));
  grids.push_back(randomTensorGrid(GPMI{3, 0, 2}));
  grids.push_back(randomTensorGrid(GPMI{2, 4, 0}));
  return grids;
}

}  // namespace

BOOST_AUTO_TEST_SUITE(TensorGrid_const_iteration)

BOOST_AUTO_TEST_CASE(Handwritten_2D_Grid) {
  // Dimension 0: the boundary nodes of [0.25, 0.75] (no inner node); dimension 1: 0, 1 and 2
  // (one equidistant inner node with the boundary of [0, 2])
  const TensorGrid tg(
      getGlobalNodeCache().getLines(std::vector<NodeLineKey>{
          {EquidistantNodes(), 0, 0, {0.25, 0.75}}, {EquidistantNodes(), 1, 0, {0.0, 2.0}}}),
      {true, true});
  const std::vector<std::vector<GPCntType>> expectedMI = {{0, 0}, {1, 0}, {0, 1},
                                                          {1, 1}, {0, 2}, {1, 2}};
  const std::vector<std::vector<double>> expectedGP = {{0.25, 0.0}, {0.75, 0.0}, {0.25, 1.0},
                                                       {0.75, 1.0}, {0.25, 2.0}, {0.75, 2.0}};

  size_t idx = 0;
  for (const TensorGridIteratorElement& point : tg.gridPointsImmutable()) {
    BOOST_REQUIRE_LT(idx, expectedMI.size());
    BOOST_CHECK(point.mi == expectedMI[idx]);
    BOOST_CHECK(static_cast<const std::vector<double>&>(point.gp) == expectedGP[idx]);
    idx++;
  }
  BOOST_CHECK_EQUAL(idx, expectedMI.size());
}

BOOST_AUTO_TEST_CASE(Random_Grids) {
  randGen.setSeed();
  BOOST_TEST_CONTEXT("Seed: " + std::to_string(randGen.getSeed())) {
    for (size_t rep = 0; rep < 30; rep++) {
      checkConstIteration(randomTensorGrid(5, 6));
    }
  }
}

BOOST_AUTO_TEST_CASE(Edge_Case_Grids) {
  randGen.setSeed();
  BOOST_TEST_CONTEXT("Seed: " + std::to_string(randGen.getSeed())) {
    for (const TensorGrid& tg : edgeCaseGrids()) {
      checkConstIteration(tg);
    }
  }
}

BOOST_AUTO_TEST_CASE(Empty_Grids) {
  for (const TensorGrid& tg : emptyGrids()) {
    BOOST_TEST_CONTEXT(describe(tg)) {
      BOOST_CHECK(tg.gridPointsImmutable().begin() == tg.gridPointsImmutable().end());
      // BOOST_CHECK(tg.gridPointsImmutable().cbegin() == tg.gridPointsImmutable().cend());
      BOOST_CHECK(tg.gridPointsImmutable().begin() == std::default_sentinel);
      checkConstIteration(tg);
    }
  }
}

BOOST_AUTO_TEST_CASE(Tensor_Grids_Of_A_Sparse_Grid) {
  CompleteSGGenInstr genInstr(4, 3);
  genInstr.setNodeFamily(ClenshawCurtisNodes());
  genInstr.setGrowthFunction(DoublingGrowth());
  genInstr.setBoundaryLevelOffset(1);
  const SparseGrid sg(genInstr);
  BOOST_REQUIRE_GT(sg.nTG(), 0u);

  for (const auto& tgData : sg.domainTensorGrids()) {
    const TensorGrid tg = tgData.tensorGrid.toTensorGrid();
    BOOST_TEST_CONTEXT(describe(tg)) {
      const sgpp::base::DataMatrix expected = tg.getGridPoints();

      size_t idx = 0;
      for (const TensorGridIteratorElement& point : tg.gridPointsImmutable()) {
        BOOST_REQUIRE_LT(idx, expected.getNrows());
        for (size_t dim = 0; dim < tg.nDim(); dim++) {
          BOOST_CHECK_EQUAL(point.gp[dim], expected(idx, dim));
        }
        idx++;
      }
      BOOST_CHECK_EQUAL(idx, tg.nGP());
    }
  }
}

// The element must stay in the same storage during the whole loop: no allocation per step.
BOOST_AUTO_TEST_CASE(Storage_Is_Reused) {
  randGen.setSeed();
  BOOST_TEST_CONTEXT("Seed: " + std::to_string(randGen.getSeed())) {
    const TensorGrid tg = randomTensorGrid(GPMI{3, 1, 4, 2});

    const TensorGridIteratorElement* firstPoint = nullptr;
    const GPCntType* firstMIData = nullptr;
    const double* firstGPData = nullptr;
    for (const TensorGridIteratorElement& point : tg.gridPointsImmutable()) {
      if (firstPoint == nullptr) {
        firstPoint = &point;
        firstMIData = point.mi.data();
        firstGPData = point.gp.data();
      }
      BOOST_CHECK_EQUAL(&point, firstPoint);
      BOOST_CHECK_EQUAL(point.mi.data(), firstMIData);
      BOOST_CHECK_EQUAL(point.gp.data(), firstGPData);
    }
  }
}

BOOST_AUTO_TEST_CASE(Nested_Loops_Are_Independent) {
  randGen.setSeed();
  BOOST_TEST_CONTEXT("Seed: " + std::to_string(randGen.getSeed())) {
    const TensorGrid tg = randomTensorGrid(GPMI{3, 2, 2});

    size_t outerIdx = 0;
    for (const TensorGridIteratorElement& outer : tg.gridPointsImmutable()) {
      size_t innerIdx = 0;
      for (const TensorGridIteratorElement& inner : tg.gridPointsImmutable()) {
        checkPoint(tg, innerIdx, inner);
        checkPoint(tg, outerIdx, outer);
        innerIdx++;
      }
      BOOST_CHECK_EQUAL(innerIdx, tg.nGP());
      outerIdx++;
    }
    BOOST_CHECK_EQUAL(outerIdx, tg.nGP());
  }
}

BOOST_AUTO_TEST_CASE(Structured_Bindings) {
  randGen.setSeed();
  BOOST_TEST_CONTEXT("Seed: " + std::to_string(randGen.getSeed())) {
    const TensorGrid constGrid = randomTensorGrid(4, 5);
    TensorGrid nonConstGrid = randomTensorGrid(4, 5);

    size_t idx = 0;
    for (const auto& [mi, gp] : constGrid.gridPointsImmutable()) {
      static_assert(std::is_same<decltype(mi), const GPMI>::value, "mi must be a const GPMI");
      static_assert(std::is_same<decltype(gp), const DataVector>::value,
                    "gp must be a const base::DataVector");
      checkPoint(constGrid, idx, TensorGridIteratorElement{mi, gp});
      idx++;
    }
    BOOST_CHECK_EQUAL(idx, constGrid.nGP());

    // Iterating a tensor grid directly is read-only even if the grid is not const and the
    // element is bound with auto&.
    idx = 0;
    for (auto& [mi, gp] : nonConstGrid.gridPointsImmutable()) {
      static_assert(std::is_same<decltype(mi), const GPMI>::value, "mi must be a const GPMI");
      static_assert(std::is_same<decltype(gp), const DataVector>::value,
                    "gp must be a const base::DataVector");
      checkPoint(nonConstGrid, idx, TensorGridIteratorElement{mi, gp});
      idx++;
    }
    BOOST_CHECK_EQUAL(idx, nonConstGrid.nGP());
  }
}

BOOST_AUTO_TEST_SUITE_END()

BOOST_AUTO_TEST_SUITE(TensorGrid_iterator_interface)

static_assert(std::ranges::input_range<TensorGridImmutableRange>);
static_assert(std::same_as<std::ranges::range_reference_t<TensorGridImmutableRange>,
                           const TensorGridIteratorElement&>);
static_assert(
    std::same_as<std::ranges::sentinel_t<TensorGridImmutableRange>, std::default_sentinel_t>);
static_assert(!std::ranges::borrowed_range<TensorGrid>);

BOOST_AUTO_TEST_CASE(Explicit_Iterator_Loop) {
  randGen.setSeed();
  BOOST_TEST_CONTEXT("Seed: " + std::to_string(randGen.getSeed())) {
    const TensorGrid tg = randomTensorGrid(4, 5);

    size_t idx = 0;
    for (auto it = tg.gridPointsImmutable().begin(); it != tg.gridPointsImmutable().end(); ++it) {
      checkPoint(tg, idx, *it);
      BOOST_CHECK_EQUAL(&it->mi, &(*it).mi);
      BOOST_CHECK(!(it == std::default_sentinel));
      BOOST_CHECK(std::default_sentinel != it);
      idx++;
    }
    BOOST_CHECK_EQUAL(idx, tg.nGP());
  }
}

BOOST_AUTO_TEST_CASE(Reaching_The_End) {
  randGen.setSeed();
  BOOST_TEST_CONTEXT("Seed: " + std::to_string(randGen.getSeed())) {
    const TensorGrid tg = randomTensorGrid(GPMI{2, 3});

    auto it = tg.gridPointsImmutable().begin();
    for (size_t i = 0; i < tg.nGP(); i++) {
      BOOST_CHECK(it != std::default_sentinel);
      ++it;
    }
    BOOST_CHECK(it == std::default_sentinel);
    BOOST_CHECK(std::default_sentinel == it);
  }
}

// A copy owns its own element and advances on its own.
BOOST_AUTO_TEST_CASE(Copies_Advance_Independently) {
  randGen.setSeed();
  BOOST_TEST_CONTEXT("Seed: " + std::to_string(randGen.getSeed())) {
    const TensorGrid tg = randomTensorGrid(GPMI{3, 2, 4});

    auto it = tg.gridPointsImmutable().begin();
    ++it;
    ++it;
    ++it;
    auto copy = it;
    BOOST_CHECK_NE(&*copy, &*it);
    ++copy;
    ++copy;
    checkPoint(tg, 3, *it);
    checkPoint(tg, 5, *copy);
    it = copy;
    ++copy;
    checkPoint(tg, 5, *it);
    checkPoint(tg, 6, *copy);

    // The iterators outlive the (temporary) range object
    auto moved = std::move(copy);
    checkPoint(tg, 6, *moved);
    ++moved;
    checkPoint(tg, 7, *moved);
  }
}

BOOST_AUTO_TEST_CASE(Ranges_Algorithms_And_Views) {
  randGen.setSeed();
  BOOST_TEST_CONTEXT("Seed: " + std::to_string(randGen.getSeed())) {
    const TensorGrid tg = randomTensorGrid(GPMI{3, 4, 2});

    BOOST_CHECK_EQUAL(static_cast<size_t>(std::ranges::distance(tg.gridPointsImmutable())),
                      tg.nGP());
    BOOST_CHECK_EQUAL(static_cast<size_t>(std::ranges::count_if(
                          tg.gridPointsImmutable(),
                          [](const TensorGridIteratorElement& point) { return point.mi[1] == 2; })),
                      tg.nGP() / 4);
    BOOST_CHECK_EQUAL(
        std::ranges::fold_left(tg.gridPointsImmutable(), size_t{0},
                               [](const size_t sum, const TensorGridIteratorElement& point) {
                                 return sum + point.mi[0];
                               }),
        tg.nGP() / 3 * (0 + 1 + 2));

    size_t idx = 0;
    std::ranges::for_each(
        tg.gridPointsImmutable(),
        [&tg, &idx](const TensorGridIteratorElement& point) { checkPoint(tg, idx++, point); });
    BOOST_CHECK_EQUAL(idx, tg.nGP());

    // Grid points whose node index in the last dimension is 1: the linear indices 12, ..., 23.
    idx = 12;
    for (const TensorGridIteratorElement& point :
         tg.gridPointsImmutable() |
             std::views::filter([](const TensorGridIteratorElement& p) { return p.mi[2] == 1; })) {
      checkPoint(tg, idx++, point);
    }
    BOOST_CHECK_EQUAL(idx, 24u);

    idx = 0;
    for (const TensorGridIteratorElement& point : tg.gridPointsImmutable() | std::views::take(5)) {
      checkPoint(tg, idx++, point);
    }
    BOOST_CHECK_EQUAL(idx, 5u);
  }
}

// Algorithms that take a pair of iterators of the same type need std::views::common.
BOOST_AUTO_TEST_CASE(Classic_Algorithms_Via_Common_View) {
  randGen.setSeed();
  BOOST_TEST_CONTEXT("Seed: " + std::to_string(randGen.getSeed())) {
    const TensorGrid tg = randomTensorGrid(4, 5);

    auto common = tg.gridPointsImmutable() | std::views::common;
    size_t idx = 0;
    std::for_each(
        common.begin(), common.end(),
        [&tg, &idx](const TensorGridIteratorElement& point) { checkPoint(tg, idx++, point); });
    BOOST_CHECK_EQUAL(idx, tg.nGP());

    const std::ptrdiff_t nInFirstNode =
        std::count_if(common.begin(), common.end(),
                      [](const TensorGridIteratorElement& point) { return point.mi[0] == 0; });
    BOOST_CHECK_EQUAL(static_cast<size_t>(nInFirstNode), tg.nGP() / tg.getGPCntPerDim()[0]);
  }
}

BOOST_AUTO_TEST_SUITE_END()
