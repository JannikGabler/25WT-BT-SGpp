// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file barycentric_weight_cache_test.cpp
 * @brief Boost.Test cases for @c BarycentricWeightCache: the weights are bitwise those of the
 * nodes of a grid, sharing, retention and errors, and the methods of the node families that use it.
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/unit_test.hpp>

#include <omp.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstddef>
#include <limits>
#include <memory>
#include <sgpp/combigrid/barycentric_weight_cache/barycentric_weight_cache.hpp>
#include <sgpp/combigrid/barycentric_weight_cache/barycentric_weight_cache_getter.hpp>
#include <sgpp/combigrid/barycentric_weight_cache/barycentric_weight_key.hpp>
#include <sgpp/combigrid/barycentric_weight_cache/barycentric_weight_key_hash.hpp>
#include <sgpp/combigrid/constants.hpp>
#include <sgpp/combigrid/node_cache/node_cache.hpp>
#include <sgpp/combigrid/node_cache/node_line.hpp>
#include <sgpp/combigrid/node_families/equidistant_nodes.hpp>
#include <sgpp/combigrid/node_families/getter/clenshaw_curtis_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/getter/equidistant_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/getter/first_type_chebyshev_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/getters/barycentric_formula_getter.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/interpolation_method.hpp>
#include <sgpp/combigrid/tools/operators/global_interpolation/interpolation_methods/default_methods/barycentric_formula.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <stdexcept>
#include <thread>
#include <vector>

using namespace sgpp::combigrid;

namespace {

/// Equidistant nodes that count the generations of their nodes and throw while @c armed.
class CountingNodes : public node_families::EquidistantNodes {
 public:
  using EquidistantNodes::genNodesWithoutBoundary;

  void genNodesWithoutBoundary(const GPCntType nNodes, const std::span<double> out) const override {
    nGenerations++;
    if (armed) throw std::runtime_error("No nodes");
    EquidistantNodes::genNodesWithoutBoundary(nNodes, out);
  }

  mutable std::atomic<size_t> nGenerations{0};
  std::atomic<bool> armed{false};
};

const std::vector<GPCntType> INNER_COUNTS = {0, 1, 2, 3, 4, 7, 15, 32, 63};

}  // namespace

BOOST_AUTO_TEST_SUITE(Barycentric_Weight_Cache)

BOOST_AUTO_TEST_CASE(Weights_Are_Bitwise_Those_Of_The_Node_Lines) {
  BarycentricWeightCache cache;
  NodeCache nodeCache;
  for (const NodeFamily* const family : {getEquidistantNodes(), getFirstTypeChebyshevNodes()}) {
    for (const GPCntType nInner : INNER_COUNTS) {
      for (const bool includeBoundary : {false, true}) {
        const BarycentricWeightKey key{family, nInner, includeBoundary};
        if (key.nNodes() < 2) continue;
        BOOST_TEST_CONTEXT("inner nodes " << nInner << " boundary " << includeBoundary) {
          const NodeLine line = nodeCache.getLine({family, nInner});
          const std::vector<double> expected =
              tools::barycentricFormulaWeights(line.nodes(includeBoundary));
          BOOST_CHECK(*cache.getWeights(key) == expected);  // cold
          BOOST_CHECK(*cache.getWeights(key) == expected);  // warm
          BOOST_CHECK_EQUAL(expected.size(), key.nNodes());
        }
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(Weights_Do_Not_Depend_On_The_Number_Of_Threads) {
  // Node counts on both sides of the gate of the parallel computation
  const size_t gate = constants::barycentric_weight_cache::MIN_NODES_FOR_CONCURRENCY;
  const int maxThreads = omp_get_max_threads();
  for (const size_t n : {gate - 1, gate, 3 * gate + 1}) {
    const auto nodes = getFirstTypeChebyshevNodes()->genNodes(static_cast<GPCntType>(n), false);
    omp_set_num_threads(1);
    const std::vector<double> expected = tools::barycentricFormulaWeights(nodes);
    omp_set_num_threads(4);
    const std::vector<double> parallel = tools::barycentricFormulaWeights(nodes);
    std::vector<double> nested;
#pragma omp parallel num_threads(2)
#pragma omp single
    nested = tools::barycentricFormulaWeights(nodes);
    omp_set_num_threads(maxThreads);
    BOOST_TEST_CONTEXT("n " << n) {
      BOOST_CHECK(parallel == expected);
      BOOST_CHECK(nested == expected);
    }
  }
}

BOOST_AUTO_TEST_CASE(Methods_Of_The_Families_Equal_The_Formula_Without_Weights) {
  constexpr size_t N_OUTPUTS = 3;
  const InterpolationMethod& generic = *getBarycentricFormula();
  for (const NodeFamily* const family :
       {getEquidistantNodes(), getFirstTypeChebyshevNodes(), getClenshawCurtisNodes()}) {
    for (const GPCntType n : {1u, 2u, 3u, 4u, 5u, 9u, 17u, 33u}) {
      for (const bool includeBoundary : {false, true}) {
        // Clenshaw-Curtis nodes with boundary nodes have a formula of their own
        if (family == getClenshawCurtisNodes() && includeBoundary) continue;
        const auto nodes = family->genNodes(n, includeBoundary);
        const auto method = family->getInterpolationMethod(n, includeBoundary);
        std::vector<double> values(n * N_OUTPUTS);
        for (size_t i = 0; i < values.size(); i++) values[i] = std::sin(0.7 * i + 0.1);
        const std::span<const double> scalarValues = std::span<const double>(values).first(n);

        for (const double pos : {0.0, 0.137, 0.5, 0.93, 1.0, -0.2}) {
          BOOST_TEST_CONTEXT("n " << n << " boundary " << includeBoundary << " pos " << pos) {
            BOOST_CHECK_EQUAL(method->interpolate(pos, nodes, scalarValues),
                              generic.interpolate(pos, nodes, scalarValues));
            std::vector<double> out(N_OUTPUTS), expectedOut(N_OUTPUTS);
            method->interpolate(pos, nodes, values, N_OUTPUTS, out);
            generic.interpolate(pos, nodes, values, N_OUTPUTS, expectedOut);
            BOOST_CHECK(out == expectedOut);
            std::vector<double> basis(n), expectedBasis(n);
            method->basisValues(pos, nodes, basis);
            generic.basisValues(pos, nodes, expectedBasis);
            BOOST_CHECK(basis == expectedBasis);
          }
        }
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(Computed_Once_Per_Node_Set) {
  static CountingNodes family;  // outlives its entries in the global cache
  family.nGenerations = 0;
  getGlobalBarycentricWeightCache().clear();
  for (int repetition = 0; repetition < 3; repetition++) {
    (void)family.getInterpolationMethod(9, true);
    (void)family.getInterpolationMethod(7, false);  // the same inner nodes without the boundary
  }
  BOOST_CHECK_EQUAL(family.nGenerations.load(), 2u);
  (void)family.getInterpolationMethod(2, true);  // needs no weights
  BOOST_CHECK_EQUAL(family.nGenerations.load(), 2u);
  getGlobalBarycentricWeightCache().clear();
}

BOOST_AUTO_TEST_CASE(Method_Outlives_The_Clearing_Of_The_Cache) {
  const auto nodes = getEquidistantNodes()->genNodes(9, true);
  const auto method = getEquidistantNodes()->getInterpolationMethod(9, true);
  std::vector<double> before(9), after(9);
  method->basisValues(0.3, nodes, before);
  getGlobalBarycentricWeightCache().clear();
  method->basisValues(0.3, nodes, after);
  BOOST_CHECK(before == after);
}

BOOST_AUTO_TEST_CASE(Retention) {
  const BarycentricWeightKey small{getEquidistantNodes(), 3, true};    // 5 nodes
  const BarycentricWeightKey large{getEquidistantNodes(), 127, true};  // 129 nodes

  BarycentricWeightCache cache;  // default: retains everything
  BOOST_CHECK_EQUAL(cache.getKeepThreshold(), std::numeric_limits<size_t>::max());
  const size_t emptyBytes = cache.memoryBytes();
  (void)cache.getWeights(small);
  (void)cache.getWeights(large);
  BOOST_CHECK_EQUAL(cache.nRetainedEntries(), 2u);
  BOOST_CHECK_GE(cache.memoryBytes(), emptyBytes + (5 + 129) * sizeof(double));

  cache.setKeepThreshold(5);
  BOOST_CHECK_EQUAL(cache.getKeepThreshold(), 5u);
  BOOST_CHECK_EQUAL(cache.nRetainedEntries(), 1u);
  BOOST_CHECK_EQUAL(cache.nEntries(), 1u);
  {
    const BarycentricWeightCache::Weights held = cache.getWeights(large);
    BOOST_CHECK_EQUAL(cache.nRetainedEntries(), 1u);
    BOOST_CHECK_EQUAL(cache.nEntries(), 2u);
    BOOST_CHECK_EQUAL(cache.getWeights(large).get(), held.get());  // in use: shared
  }
  BOOST_CHECK_EQUAL(cache.nEntries(), 1u);
  cache.clear();
  BOOST_CHECK_EQUAL(cache.nEntries(), 0u);

  BarycentricWeightCache keepsNothing(0);
  (void)keepsNothing.getWeights(small);
  BOOST_CHECK_EQUAL(keepsNothing.nEntries(), 0u);
}

BOOST_AUTO_TEST_CASE(Errors_Leave_The_Cache_Usable) {
  BarycentricWeightCache cache;
  CountingNodes family;  // only in the local cache
  BOOST_CHECK_THROW(cache.getWeights({nullptr, 7, true}), std::invalid_argument);
  BOOST_CHECK_THROW(cache.getWeights({&family, 0, false}), std::invalid_argument);
  BOOST_CHECK_THROW(cache.getWeights({&family, 1, false}), std::invalid_argument);

  family.armed = true;
  BOOST_CHECK_THROW(cache.getWeights({&family, 7, true}), std::runtime_error);
  BOOST_CHECK_EQUAL(cache.nEntries(), 0u);
  family.armed = false;
  const auto nodes = family.genNodes(9, true);
  BOOST_CHECK(*cache.getWeights({&family, 7, true}) == tools::barycentricFormulaWeights(nodes));
}

BOOST_AUTO_TEST_CASE(Keys_Differ_In_Every_Field) {
  const BarycentricWeightKeyHash hash;
  const BarycentricWeightKey key{getEquidistantNodes(), 7, true};
  for (const BarycentricWeightKey& other :
       {BarycentricWeightKey{getFirstTypeChebyshevNodes(), 7, true},
        BarycentricWeightKey{getEquidistantNodes(), 9, true},
        BarycentricWeightKey{getEquidistantNodes(), 7, false},
        BarycentricWeightKey{getEquidistantNodes(), 9, false}}) {  // the same number of nodes
    BOOST_CHECK(!(key == other));
    BOOST_CHECK_NE(hash(key), hash(other));
  }
  BOOST_CHECK(key == (BarycentricWeightKey{getEquidistantNodes(), 7, true}));
}

BOOST_AUTO_TEST_SUITE_END()

BOOST_AUTO_TEST_SUITE(Barycentric_Weight_Cache_concurrency)

BOOST_AUTO_TEST_CASE(Concurrent_Queries_Clears_And_Threshold_Changes) {
  BarycentricWeightCache cache;
  CountingNodes family;
  std::vector<std::vector<double>> expected;
  for (const GPCntType nInner : INNER_COUNTS) {
    expected.push_back(tools::barycentricFormulaWeights(family.genNodes(nInner + 2, true)));
  }
  constexpr size_t N_THREADS = 4, N_ROUNDS = 300;
  std::vector<size_t> nErrors(N_THREADS, 0);
  {
    std::vector<std::jthread> threads;
    for (size_t t = 0; t < N_THREADS; t++) {
      threads.emplace_back([&, t]() {
        for (size_t round = 0; round < N_ROUNDS; round++) {
          const size_t i = (round * (t + 1)) % INNER_COUNTS.size();
          nErrors[t] += *cache.getWeights({&family, INNER_COUNTS[i], true}) != expected[i];
          if (round % 50 == t) cache.clear();
          if (round % 70 == t) cache.setKeepThreshold(round % 2 == 0 ? 10 : 1000);
        }
      });
    }
  }
  for (size_t t = 0; t < N_THREADS; t++) BOOST_CHECK_EQUAL(nErrors[t], 0u);
}

BOOST_AUTO_TEST_SUITE_END()
