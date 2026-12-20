// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file node_family_singletons_test.cpp
 * @brief Boost.Test cases for the node-family singletons and the interpolation methods they
 * return (one shared generic barycentric formula, the optimized one for Clenshaw-Curtis).
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/unit_test.hpp>

#include <memory>
#include <sgpp/combigrid/node_families/getter/clenshaw_curtis_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/getter/equidistant_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/getter/first_type_chebyshev_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/getter/second_type_chebyshev_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/default_methods/barycentric_formula.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/getters/barycentric_formula_getter.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/getters/optimized_barycentric_formula_getter.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/interpolation_method.hpp>
#include <sgpp/combigrid/type_defs.hpp>

#include <vector>

using namespace sgpp::combigrid;

BOOST_AUTO_TEST_SUITE(NodeFamily_singletons)

BOOST_AUTO_TEST_CASE(getters_return_stable_singletons) {
  BOOST_CHECK_EQUAL(getEquidistantNodes(), getEquidistantNodes());
  BOOST_CHECK_EQUAL(getFirstTypeChebyshevNodes(), getFirstTypeChebyshevNodes());
  // Clenshaw-Curtis nodes are the Chebyshev nodes of the second kind: one singleton
  BOOST_CHECK_EQUAL(getClenshawCurtisNodes(), getSecondTypeChebyshevNodes());
  BOOST_CHECK_NE(getEquidistantNodes(), getFirstTypeChebyshevNodes());
  BOOST_CHECK_NE(getEquidistantNodes(), getClenshawCurtisNodes());
  BOOST_CHECK_NE(getFirstTypeChebyshevNodes(), getClenshawCurtisNodes());
  BOOST_CHECK(!(*getEquidistantNodes() == *getClenshawCurtisNodes()));
  BOOST_CHECK(*getClenshawCurtisNodes() == *getSecondTypeChebyshevNodes());
}

BOOST_AUTO_TEST_CASE(interpolation_method_per_family_and_node_set) {
  const InterpolationMethod* const generic = getBarycentricFormula();
  BOOST_REQUIRE(generic != nullptr);
  BOOST_CHECK_EQUAL(getBarycentricFormula(), generic);
  BOOST_CHECK_NE(getOptBarycentricFormula(), generic);

  for (const GPCntType nNodes : {1u, 2u, 3u, 7u, 65u}) {
    for (const bool includeBoundary : {false, true}) {
      BOOST_TEST_CONTEXT("n" << nNodes << " boundary " << includeBoundary) {
        // Up to two nodes the generic formula needs no weights, i.e. no instance per node set
        for (const NodeFamily* const family :
             {getEquidistantNodes(), getFirstTypeChebyshevNodes(), getClenshawCurtisNodes()}) {
          const auto method = family->getInterpolationMethod(nNodes, includeBoundary);
          BOOST_REQUIRE(method != nullptr);
          if (family == getClenshawCurtisNodes() && includeBoundary) {
            // The closed-form weights are those of the node sets with boundary nodes
            BOOST_CHECK_EQUAL(method.get(), getOptBarycentricFormula());
            continue;
          }
          BOOST_CHECK_EQUAL(method.get() == generic, nNodes <= 2);
          BOOST_CHECK(dynamic_cast<const global_interpolation::BarycentricFormula*>(method.get()) !=
                      nullptr);
        }
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(concurrent_lookup_returns_equal_methods) {
  const int nThreads = 8;
  std::vector<std::shared_ptr<const InterpolationMethod>> seen(nThreads);

#pragma omp parallel for num_threads(nThreads)
  for (int t = 0; t < nThreads; t++) {
    seen[t] = getFirstTypeChebyshevNodes()->getInterpolationMethod(5, false);
  }

  const auto nodes = getFirstTypeChebyshevNodes()->genNodes(5, false);
  const std::vector<double> values{1.0, -2.0, 0.5, 3.0, 0.25};
  const double expected = getBarycentricFormula()->interpolate(0.3, nodes, values);
  for (const auto& method : seen) {
    BOOST_REQUIRE(method != nullptr);
    BOOST_CHECK_EQUAL(method->interpolate(0.3, nodes, values), expected);
  }
}

BOOST_AUTO_TEST_SUITE_END()
