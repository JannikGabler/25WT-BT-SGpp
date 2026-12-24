// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file delta_node_orders_test.cpp
 * @brief Boost.Test cases for @c misc::DeltaNodeOrders: the order of the regular nodes of a level
 * is the concatenation of the delta nodes of the levels up to it, found by the node values.
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/tools/context.hpp>
#include <boost/test/unit_test.hpp>

#include <cmath>
#include <sgpp/combigrid/functions/growth_functions/doubling_growth.hpp>
#include <sgpp/combigrid/grids/deltas_sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/delta_node_orders.hpp>
#include <sgpp/combigrid/node_families/clenshaw_curtis_nodes.hpp>
#include <sgpp/combigrid/node_families/equidistant_nodes.hpp>
#include <sgpp/combigrid/node_families/first_type_chebyshev_nodes.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/multiindex_vector_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <vector>

#include "../../functions/growth_functions/growth_test_tools.hpp"

using namespace sgpp::combigrid;
using growth_test_tools::FuncGrowth;
using misc::DeltaNodeOrders;

namespace {

GPCntType slower(const LvlType lvl) { return (2u << (lvl / 2)) - 1; }  // 1, 1, 3, 3, 7, 7
GPCntType timesThree(const LvlType lvl) { return lvl == 0 ? 1 : 3 * timesThree(lvl - 1); }

void checkOrders(const SGGenInstr& genInstr) {
  const SparseGrid sg(genInstr);
  const DeltasSparseGrid dsg(genInstr);
  const DeltaNodeOrders orders(dsg);
  for (size_t dim = 0; dim < dsg.nDim(); dim++) {
    std::vector<double> deltaNodes;  // Of the levels 0, ..., lvl
    for (LvlType lvl = 0; lvl <= dsg.maxLvl(dim); lvl++) {
      for (const double node : dsg.getUnitNodes(dim, lvl)) deltaNodes.push_back(node);
      const std::span<const double> regular = sg.getUnitNodes(dim, lvl);
      const std::span<const GPCntType> order = orders.order(dim, lvl);
      BOOST_TEST_CONTEXT("dimension " << dim << ", level " << lvl) {
        BOOST_REQUIRE_EQUAL(order.size(), regular.size());
        BOOST_REQUIRE_EQUAL(order.size(), deltaNodes.size());
        for (size_t k = 0; k < order.size(); k++) {
          BOOST_REQUIRE_LT(order[k], regular.size());
          BOOST_CHECK_SMALL(regular[order[k]] - deltaNodes[k], 1e-14);
        }
      }
    }
  }
}

}  // namespace

BOOST_AUTO_TEST_SUITE(delta_node_orders)

BOOST_AUTO_TEST_CASE(Handwritten_Order) {
  // Offset 1: level 0 {1/2}, level 1 {0, 1/4, 1/2, 3/4, 1}, level 2 {0, 1/8, ..., 1}
  CompleteSGGenInstr genInstr(2, 1);
  genInstr.setBoundaryLevelOffset(1);
  const DeltaNodeOrders orders{DeltasSparseGrid(genInstr)};
  const auto check = [&](const LvlType lvl, const std::vector<GPCntType>& expected) {
    const std::span<const GPCntType> order = orders.order(0, lvl);
    BOOST_CHECK_EQUAL_COLLECTIONS(order.begin(), order.end(), expected.begin(), expected.end());
  };
  check(0, {0});
  check(1, {2, 0, 1, 3, 4});
  check(2, {4, 0, 2, 6, 8, 1, 3, 5, 7});
}

BOOST_AUTO_TEST_CASE(Orders_List_The_Delta_Nodes_Of_The_Levels) {
  for (const LvlType offset : {0u, 1u, 2u, 1000u}) {
    BOOST_TEST_CONTEXT("offset " << offset) {
      CompleteSGGenInstr genInstr(5, 4);
      genInstr.setBoundaryLevelOffset(offset);
      genInstr.setNodeFamilies({EquidistantNodes(), ClenshawCurtisNodes(), ClenshawCurtisNodes(),
                                FirstTypeChebyshevNodes()});
      genInstr.setGrowthFunctions(
          {DoublingGrowth(), DoublingGrowth(), FuncGrowth(slower), FuncGrowth(timesThree)});
      checkOrders(genInstr);
    }
  }
}

BOOST_AUTO_TEST_CASE(Dimensions_With_The_Same_Nodes_And_Different_Maximum_Levels) {
  // Consecutive dimensions share the orders: those of the largest level of all of them
  const LvlMIVec mis(std::vector<LvlMI>{{1, 0, 0, 0, 0}, {0, 5, 0, 0, 0}, {0, 0, 0, 3, 0}});
  MIVecSGGenInstr genInstr(mis);
  genInstr.setBoundaryLevelOffset(1);
  checkOrders(genInstr);

  const DeltaNodeOrders orders{DeltasSparseGrid(genInstr)};
  BOOST_CHECK_EQUAL(orders.order(0, 1).data(), orders.order(3, 1).data());
  genInstr.setNodeFamilyForDim(ClenshawCurtisNodes(), 2);
  checkOrders(genInstr);
}

BOOST_AUTO_TEST_SUITE_END()
