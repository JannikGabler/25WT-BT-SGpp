// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file basis_values_test.cpp
 * @brief Boost.Test cases for @c InterpolationMethodBase::basisValues of the built-in methods: the
 * Lagrange basis polynomials of the node set, for the generic barycentric formula and the formulas
 * of the families, and their trivial cases.
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/unit_test.hpp>

#include <cmath>
#include <cstddef>
#include <sgpp/combigrid/node_families/clenshaw_curtis_nodes.hpp>
#include <sgpp/combigrid/node_families/equidistant_nodes.hpp>
#include <sgpp/combigrid/node_families/first_type_chebyshev_nodes.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/node_families/node_set.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/default_methods/barycentric_formula.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/interpolation_method.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <vector>

using namespace sgpp::combigrid;

namespace {

/// The Lagrange basis polynomials of @p nodes at @p x (product form).
std::vector<double> lagrangeBasis(const double x, const std::span<const double> nodes) {
  std::vector<double> basis(nodes.size(), 1.0);
  for (size_t i = 0; i < nodes.size(); i++) {
    for (size_t k = 0; k < nodes.size(); k++) {
      if (k != i) basis[i] *= (x - nodes[k]) / (nodes[i] - nodes[k]);
    }
  }
  return basis;
}

std::vector<double> basisValues(const InterpolationMethodBase& method, const NodeSet& set,
                                const double x) {
  std::vector<double> weights(set.size()), basis(set.size());
  method.genWeights(set, weights);
  method.basisValues(x, set.nodes(), weights, basis);
  return basis;
}

}  // namespace

BOOST_AUTO_TEST_SUITE(basis_values)

BOOST_AUTO_TEST_CASE(Built_In_Methods_Give_The_Lagrange_Basis) {
  const global_interpolation::BarycentricFormula generic;
  for (const NodeFamily& family :
       {NodeFamily(EquidistantNodes()), NodeFamily(FirstTypeChebyshevNodes()),
        NodeFamily(ClenshawCurtisNodes())}) {
    const InterpolationMethod own = family->getInterpolationMethod();
    for (const bool boundary : {false, true}) {
      for (const GPCntType nInner : {0u, 1u, 3u, 7u, 15u, 31u}) {
        const NodeSet set(family, nInner, boundary);
        if (set.size() == 0) continue;
        for (const double x : {0.0, 0.137, 0.5, 0.7071, 1.0, -0.2, 1.3}) {
          // Outside of the nodes (extrapolation) the second barycentric form loses accuracy with
          // the growth of the basis values: there only up to 9 nodes
          const bool outside = x < set.nodes().front() || x > set.nodes().back();
          if (outside && set.size() > 9) continue;
          const std::vector<double> expected = lagrangeBasis(x, set.nodes());
          double scale = 1.0;
          for (const double l : expected) scale += std::abs(l);
          for (const InterpolationMethodBase* method :
               {&*own, static_cast<const InterpolationMethodBase*>(&generic)}) {
            const std::vector<double> basis = basisValues(*method, set, x);
            BOOST_TEST_CONTEXT("n " << set.size() << " boundary " << boundary << " x " << x) {
              for (size_t i = 0; i < basis.size(); i++) {
                BOOST_CHECK_SMALL(basis[i] - expected[i], 1e-12 * scale);
              }
            }
          }
        }
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(Trivial_Cases) {
  const global_interpolation::BarycentricFormula formula;
  const std::vector<double> noWeights(2, 0.0);

  std::vector<double> one(1);
  formula.basisValues(0.7, std::vector<double>{0.5}, std::span(noWeights).first(1), one);
  BOOST_CHECK_EQUAL(one[0], 1.0);

  std::vector<double> two(2);
  formula.basisValues(0.25, std::vector<double>{0.0, 1.0}, noWeights, two);
  BOOST_CHECK_EQUAL(two[0], 0.75);
  BOOST_CHECK_EQUAL(two[1], 0.25);

  // On a node (within the tolerance of the node search): the unit vector of that node
  const NodeSet set(ClenshawCurtisNodes(), 3, true);
  const std::vector<double> basis = basisValues(formula, set, set.nodes()[3] + 1e-15);
  for (size_t i = 0; i < 5; i++) BOOST_CHECK_EQUAL(basis[i], (i == 3) ? 1.0 : 0.0);
}

BOOST_AUTO_TEST_CASE(Families_Return_Shared_Methods) {
  for (const NodeFamily& family :
       {NodeFamily(EquidistantNodes()), NodeFamily(FirstTypeChebyshevNodes()),
        NodeFamily(ClenshawCurtisNodes())}) {
    BOOST_CHECK(family->getInterpolationMethod() == family->getInterpolationMethod());
  }
  // Equidistant nodes: the default of NodeFamilyBase
  BOOST_CHECK(dynamic_cast<const global_interpolation::BarycentricFormula*>(
                  &*EquidistantNodes().getInterpolationMethod()) != nullptr);
}

BOOST_AUTO_TEST_SUITE_END()
