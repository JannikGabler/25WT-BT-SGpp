// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file growth_function_test.cpp
 * @brief Boost.Test cases for the growth functions: counts, comparison (handles, core attributes,
 * grids), growths per dimension and custom growths.
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/tools/context.hpp>
#include <boost/test/unit_test.hpp>

#include <limits>
#include <sgpp/combigrid/functions/growth_functions/doubling_growth.hpp>
#include <sgpp/combigrid/functions/growth_functions/growth_function.hpp>
#include <sgpp/combigrid/functions/growth_functions/growth_function_base.hpp>
#include <sgpp/combigrid/functions/growth_functions/linear_growth.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <type_traits>
#include <vector>

#include "growth_test_tools.hpp"

using namespace sgpp::combigrid;
using growth_test_tools::FuncGrowth;

namespace {

GPCntType tripling(const LvlType lvl) { return lvl == 0 ? 1 : 3 * tripling(lvl - 1); }
GPCntType constant(LvlType) { return 5; }

void checkEqual(const GrowthFunction& a, const GrowthFunction& b, const bool equal) {
  BOOST_CHECK_EQUAL(a == b, equal);
  BOOST_CHECK_EQUAL(b == a, equal);
  BOOST_CHECK_EQUAL(a != b, !equal);
}

}  // namespace

BOOST_AUTO_TEST_SUITE(growth_functions)

BOOST_AUTO_TEST_CASE(Doubling_Growth_Counts) {
  const GrowthFunction growth = DoublingGrowth();
  const std::vector<GPCntType> expected{1, 3, 7, 15, 31, 63};
  for (LvlType lvl = 0; lvl < expected.size(); lvl++) {
    BOOST_CHECK_EQUAL(growth->nInnerNodes(lvl), expected[lvl]);
  }
  BOOST_CHECK_EQUAL(growth->nInnerNodes(20), 2097151u);
  // The highest level whose count is representable
  BOOST_CHECK_EQUAL(growth->nInnerNodes(std::numeric_limits<GPCntType>::digits - 1),
                    std::numeric_limits<GPCntType>::max());
}

BOOST_AUTO_TEST_CASE(Linear_Growth_Counts) {
  for (LvlType lvl = 0; lvl <= 10; lvl++) {
    BOOST_CHECK_EQUAL(LinearGrowth().nInnerNodes(lvl), lvl + 1);
    BOOST_CHECK_EQUAL(LinearGrowth(4).nInnerNodes(lvl), lvl + 4);
    BOOST_CHECK_EQUAL(LinearGrowth(3, 2).nInnerNodes(lvl), 2 * lvl + 3);
    BOOST_CHECK_EQUAL(LinearGrowth(7, 0).nInnerNodes(lvl), 7u);
  }
}

BOOST_AUTO_TEST_CASE(Equality_Of_Handles) {
  checkEqual(DoublingGrowth(), DoublingGrowth(), true);
  checkEqual(LinearGrowth(), LinearGrowth(1, 1), true);
  checkEqual(LinearGrowth(3, 2), LinearGrowth(3, 2), true);
  checkEqual(LinearGrowth(3, 2), LinearGrowth(2, 2), false);
  checkEqual(LinearGrowth(3, 2), LinearGrowth(3, 1), false);
  checkEqual(DoublingGrowth(), LinearGrowth(), false);
  checkEqual(FuncGrowth(tripling), FuncGrowth(tripling), true);
  checkEqual(FuncGrowth(tripling), FuncGrowth(constant), false);
  // Compared by class, not by counts
  checkEqual(FuncGrowth(constant), LinearGrowth(5, 0), false);
}

BOOST_AUTO_TEST_CASE(A_Growth_Has_To_Define_Its_Comparison) {
  class Incomplete : public GrowthFunctionBase {
   public:
    GPCntType nInnerNodes(LvlType) const override { return 1; }
  };
  class Complete : public Incomplete {
   public:
    bool operator==(const GrowthFunctionBase& other) const override { return this == &other; }
  };
  static_assert(std::is_abstract_v<Incomplete>);
  static_assert(!std::is_abstract_v<Complete>);
  // All handles of a class without data members share one object
  const GrowthFunction growth = Complete();
  checkEqual(growth, GrowthFunction(growth), true);
  checkEqual(growth, Complete(), true);
  // With data members, comparing the addresses makes only copies of one handle equal
  class WithData : public Complete {
   public:
    GPCntType n = 1;
  };
  const GrowthFunction withData = WithData();
  checkEqual(withData, GrowthFunction(withData), true);
  checkEqual(withData, WithData(), false);
}

BOOST_AUTO_TEST_CASE(Core_Attributes_Setters_And_Getters) {
  SGCoreAttributes attributes(3);
  const auto growths = [&]() { return attributes.getGrowthFunctions(); };
  const GrowthFunction doubling = DoublingGrowth(), linear = LinearGrowth(2, 3);
  BOOST_CHECK(growths() == std::vector<GrowthFunction>(3, doubling));  // Default

  attributes.setGrowthFunction(linear);
  BOOST_CHECK(growths() == std::vector<GrowthFunction>(3, linear));
  attributes.setGrowthFunctionForDim(DoublingGrowth(), 1);
  BOOST_CHECK(growths() == std::vector<GrowthFunction>({linear, doubling, linear}));
  BOOST_CHECK(attributes.getGrowthFunctionForDim(1) == doubling);
  attributes.setGrowthFunctions({doubling, linear, FuncGrowth(tripling)});
  BOOST_CHECK(growths() == std::vector<GrowthFunction>({doubling, linear, FuncGrowth(tripling)}));

  attributes.setBoundaryLevelOffset(2);
  BOOST_CHECK_EQUAL(attributes.nNodes(0, 1), size_t{3});
  BOOST_CHECK_EQUAL(attributes.nNodes(1, 1), size_t{5});
  BOOST_CHECK_EQUAL(attributes.nNodes(2, 2), size_t{9 + 2});
}

BOOST_AUTO_TEST_CASE(Core_Attributes_Compare_The_Growths) {
  SGCoreAttributes a(2), b(2);
  a.setGrowthFunction(LinearGrowth(1, 2));
  BOOST_CHECK(!(a == b));
  b.setGrowthFunctions({LinearGrowth(1, 2), LinearGrowth(1, 2)});
  BOOST_CHECK(a == b);
  b.setGrowthFunctionForDim(LinearGrowth(1, 3), 1);
  BOOST_CHECK(!(a == b));
}

BOOST_AUTO_TEST_CASE(Grids_With_Mixed_Growths) {
  CompleteSGGenInstr genInstr(3, 3);
  genInstr.setGrowthFunctions({DoublingGrowth(), LinearGrowth(2, 3), FuncGrowth(tripling)});
  genInstr.setBoundaryLevelOffset(1);
  const SparseGrid grid(genInstr);
  for (LvlType lvl = 0; lvl <= 3; lvl++) {
    const size_t boundary = lvl >= 1 ? 2 : 0;
    BOOST_CHECK_EQUAL(grid.nNodes(0, lvl), (size_t{2} << lvl) - 1 + boundary);
    BOOST_CHECK_EQUAL(grid.nNodes(1, lvl), size_t{2} + 3 * lvl + boundary);
    BOOST_CHECK_EQUAL(grid.nNodes(2, lvl), size_t{tripling(lvl)} + boundary);
  }
  BOOST_CHECK(grid == SparseGrid(genInstr));
  genInstr.setGrowthFunctionForDim(LinearGrowth(2, 4), 1);
  BOOST_CHECK(!(grid == SparseGrid(genInstr)));
}

BOOST_AUTO_TEST_SUITE_END()
