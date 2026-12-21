// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file node_family_singletons_test.cpp
 * @brief Boost.Test cases for the node-family singletons and the quadrature rules and
 * interpolation methods they return (one shared object per family, for all node sets).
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
#include <sgpp/combigrid/operators/global_interpolation/methods/default_methods/first_type_chebyshev_barycentric_formula.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/default_methods/second_type_chebyshev_barycentric_formula.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/interpolation_method.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/default_rules/equidistant_quadrature_rule.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/default_rules/first_type_chebyshev_quadrature_rule.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/default_rules/second_type_chebyshev_quadrature_rule.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <typeinfo>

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

BOOST_AUTO_TEST_CASE(rule_and_method_per_family) {
  using namespace global_interpolation;  // NOLINT(build/namespaces)
  using namespace quadrature_rules;      // NOLINT(build/namespaces)
  const NodeFamily* const equi = getEquidistantNodes();
  const NodeFamily* const cheb1 = getFirstTypeChebyshevNodes();
  const NodeFamily* const cc = getClenshawCurtisNodes();

  // Copies of one shared object per family (no allocation per call)
  for (const NodeFamily* family : {equi, cheb1, cc}) {
    BOOST_CHECK(family->getQuadRule() == family->getQuadRule());
    BOOST_CHECK(family->getInterpolationMethod() == family->getInterpolationMethod());
  }

  // The rule of each family and the method of each Chebyshev family are their own classes; the
  // equidistant nodes use the default method (the generic barycentric formula)
  BOOST_CHECK(typeid(*equi->getQuadRule()) == typeid(EquidistantQuadRule));
  BOOST_CHECK(typeid(*cheb1->getQuadRule()) == typeid(FirstTypeChebyshevQuadRule));
  BOOST_CHECK(typeid(*cc->getQuadRule()) == typeid(SecondTypeChebyshevQuadRule));
  BOOST_CHECK(typeid(*equi->getInterpolationMethod()) == typeid(BarycentricFormula));
  BOOST_CHECK(typeid(*cheb1->getInterpolationMethod()) ==
              typeid(FirstTypeChebyshevBarycentricFormula));
  BOOST_CHECK(typeid(*cc->getInterpolationMethod()) ==
              typeid(SecondTypeChebyshevBarycentricFormula));
}

BOOST_AUTO_TEST_CASE(concurrent_getters_return_the_same_objects) {
  const int nThreads = 8;
  std::vector<InterpolationMethod> methods(nThreads,
                                           getEquidistantNodes()->getInterpolationMethod());
  std::vector<QuadRule> rules(nThreads, getEquidistantNodes()->getQuadRule());

#pragma omp parallel for num_threads(nThreads)
  for (int t = 0; t < nThreads; t++) {
    methods[t] = getFirstTypeChebyshevNodes()->getInterpolationMethod();
    rules[t] = getFirstTypeChebyshevNodes()->getQuadRule();
  }

  for (int t = 0; t < nThreads; t++) {
    BOOST_CHECK(methods[t] == getFirstTypeChebyshevNodes()->getInterpolationMethod());
    BOOST_CHECK(rules[t] == getFirstTypeChebyshevNodes()->getQuadRule());
  }
}

BOOST_AUTO_TEST_SUITE_END()
