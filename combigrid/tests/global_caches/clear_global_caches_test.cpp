// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file clear_global_caches_test.cpp
 * @brief Boost.Test cases for @c clearGlobalCaches: clears the global node cache and the global
 * cache of barycentric weights, data in use stays valid, caches owned by objects are not affected.
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/unit_test.hpp>
#include <cstddef>
#include <sgpp/combigrid/barycentric_weight_cache/barycentric_weight_cache.hpp>
#include <sgpp/combigrid/barycentric_weight_cache/barycentric_weight_cache_getter.hpp>
#include <sgpp/combigrid/barycentric_weight_cache/barycentric_weight_key.hpp>
#include <sgpp/combigrid/functions/level_to_grid_point_count_functions/level_to_grid_point_count_functions.hpp>
#include <sgpp/combigrid/functions/source_functions/source_function.hpp>
#include <sgpp/combigrid/global_caches/clear_global_caches.hpp>
#include <sgpp/combigrid/grids/deltas_sparse_grid.hpp>
#include <sgpp/combigrid/node_cache/node_cache.hpp>
#include <sgpp/combigrid/node_cache/node_cache_getter.hpp>
#include <sgpp/combigrid/node_cache/node_line.hpp>
#include <sgpp/combigrid/node_families/getter/clenshaw_curtis_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/getter/equidistant_nodes_getter.hpp>
#include <sgpp/combigrid/operators/quadrature/deltas_sparse_grid_quadrature.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <vector>

using namespace sgpp::combigrid;

BOOST_AUTO_TEST_SUITE(Clear_Global_Caches)

BOOST_AUTO_TEST_CASE(Clears_The_Global_Node_Cache) {
  NodeCache& global = getGlobalNodeCache();
  const NodeLine held = global.getLine({getClenshawCurtisNodes(), 7, 0});
  const double* const nodes = held.nodes(true).data();
  const std::vector<double> expected(nodes, nodes + held.nStoredNodes());
  BOOST_CHECK_GE(global.nRetainedLines(), size_t{1});

  clearGlobalCaches();
  BOOST_CHECK_EQUAL(global.nRetainedLines(), size_t{0});

  // In use: valid, and still shared with later queries
  BOOST_CHECK(std::vector<double>(nodes, nodes + held.nStoredNodes()) == expected);
  BOOST_CHECK_EQUAL(global.getLine(held.key()).nodes(true).data(), nodes);
  clearGlobalCaches();
  clearGlobalCaches();  // nothing retained
  BOOST_CHECK_EQUAL(global.nRetainedLines(), size_t{0});
}

BOOST_AUTO_TEST_CASE(Clears_The_Global_Barycentric_Weight_Cache) {
  BarycentricWeightCache& global = getGlobalBarycentricWeightCache();
  const BarycentricWeightKey heldKey{getEquidistantNodes(), 7, true};
  const BarycentricWeightCache::Weights held = global.getWeights(heldKey);
  const std::vector<double> expected = *held;
  (void)global.getWeights({getEquidistantNodes(), 15, true});
  BOOST_CHECK_GE(global.nRetainedEntries(), size_t{2});

  clearGlobalCaches();
  BOOST_CHECK_EQUAL(global.nRetainedEntries(), size_t{0});

  // In use: valid, and still shared with later queries
  BOOST_CHECK(*held == expected);
  BOOST_CHECK_EQUAL(global.getWeights(heldKey).get(), held.get());
  clearGlobalCaches();
}

BOOST_AUTO_TEST_CASE(Keeps_Caches_Owned_By_Objects) {
  NodeCache cache;
  (void)cache.getLine({getClenshawCurtisNodes(), 7, 0});

  CompleteSGGenInstr genInstr(3, 2);
  genInstr.setNodeFamily(getClenshawCurtisNodes());
  genInstr.setLvl2GPCntFunc(doublingLvl2GPCntFunction);
  const DeltasSparseGrid grid(genInstr);
  const SourceFunc f([](const auto& x) { return x[0] + 2.0 * x[1]; });
  const double integral = quadrature(f, grid);
  const size_t nEntries = grid.getCrossCallOperatorDataCacheEntries().size();
  BOOST_CHECK_GE(nEntries, size_t{1});

  clearGlobalCaches();
  BOOST_CHECK_EQUAL(cache.nRetainedLines(), size_t{1});
  BOOST_CHECK_EQUAL(grid.getCrossCallOperatorDataCacheEntries().size(), nEntries);
  BOOST_CHECK_EQUAL(quadrature(f, grid), integral);
}

BOOST_AUTO_TEST_SUITE_END()
