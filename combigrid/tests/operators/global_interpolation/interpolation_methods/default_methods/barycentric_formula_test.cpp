// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file barycentric_formula_test.cpp
 * @brief Boost.Test cases for the barycentric formulas: the generic one and the formulas with
 * closed-form weights of the Chebyshev nodes, on the node sets of all built-in families with and
 * without boundary nodes (trivial cases, values at the nodes, polynomial reproduction,
 * extrapolation).
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/unit_test.hpp>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <functional>
#include <sgpp/base/tools/RandomNumberGenerator.hpp>
#include <sgpp/combigrid/node_families/clenshaw_curtis_nodes.hpp>
#include <sgpp/combigrid/node_families/equidistant_nodes.hpp>
#include <sgpp/combigrid/node_families/first_type_chebyshev_nodes.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/node_families/node_set.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/default_methods/barycentric_formula.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/interpolation_method.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <string>
#include <vector>

using namespace sgpp::combigrid;

namespace {

/// A method on a node set: the generic formula or the method of the family.
struct Case {
  std::string name;
  NodeFamily family;
  InterpolationMethod method;
};

std::vector<Case> cases() {
  const InterpolationMethod generic = global_interpolation::BarycentricFormula();
  std::vector<Case> result;
  for (const auto& [name, family] : {std::pair<std::string, NodeFamily>{"equi", EquidistantNodes()},
                                     {"cheb1", FirstTypeChebyshevNodes()},
                                     {"cc", ClenshawCurtisNodes()}}) {
    result.push_back({"generic " + name, family, generic});
    result.push_back({"own " + name, family, family->getInterpolationMethod()});
  }
  return result;
}

/// The interpolant of @p values on @p set at @p x with @p method; @p absSum receives
/// sum_i |L_i(x) values_i|, the scale of its round-off.
double interpolate(const InterpolationMethod& method, const NodeSet& set, const double x,
                   const std::vector<double>& values, double* const absSum = nullptr) {
  std::vector<double> weights(set.size()), basis(set.size());
  method->genWeights(set, weights);
  method->basisValues(x, set.nodes(), weights, basis);
  double sum = 0.0, abs = 0.0;
  for (size_t i = 0; i < basis.size(); i++) {
    sum += basis[i] * values[i];
    abs += std::abs(basis[i] * values[i]);
  }
  if (absSum != nullptr) *absSum = abs;
  return sum;
}

/// Calls @p check(case, set) for every case and every node set of 0 to 9 nodes.
void forAllSets(const std::function<void(const Case&, const NodeSet&)>& check) {
  for (const Case& c : cases()) {
    for (const bool boundary : {false, true}) {
      for (GPCntType nInner = 0; nInner <= 7; nInner++) {
        const NodeSet set(c.family, nInner, boundary);
        BOOST_TEST_CONTEXT(c.name << " n " << set.size() << " boundary " << boundary) {
          check(c, set);
        }
      }
    }
  }
}

}  // namespace

BOOST_AUTO_TEST_SUITE(barycentric_formula)

BOOST_AUTO_TEST_CASE(trivial_cases) {
  sgpp::base::RandomNumberGenerator& randGen = sgpp::base::RandomNumberGenerator::getInstance();
  randGen.setSeed();
  BOOST_TEST_CONTEXT("Seed: " << randGen.getSeed()) {
    forAllSets([&](const Case& c, const NodeSet& set) {
      const double x = randGen.getUniformRN(0, 1);
      const std::span<const double> nodes = set.nodes();
      if (set.size() == 1) {
        BOOST_CHECK_EQUAL(interpolate(c.method, set, x, {0.7}), 0.7);
      } else if (set.size() == 2) {
        const std::vector<double> values{randGen.getUniformRN(-1, 1), randGen.getUniformRN(-1, 1)};
        const double expected =
            (values[1] - values[0]) / (nodes[1] - nodes[0]) * (x - nodes[0]) + values[0];
        // Round-off relative to the values: the interpolant between them may be close to 0
        double absSum = 0.0;
        const double value = interpolate(c.method, set, x, values, &absSum);
        BOOST_CHECK_SMALL(value - expected, 1e-14 * (1.0 + absSum));
      }
    });
  }
}

BOOST_AUTO_TEST_CASE(values_at_the_nodes) {
  // Within the tolerance of the node search: the value of the node (no division by zero)
  forAllSets([](const Case& c, const NodeSet& set) {
    std::vector<double> values(set.size());
    for (size_t i = 0; i < values.size(); i++) values[i] = std::sin(1.0 + 3.0 * i);
    for (size_t i = 0; i < values.size(); i++) {
      BOOST_CHECK_EQUAL(interpolate(c.method, set, set.nodes()[i], values), values[i]);
      if (set.size() > 2) {  // One or two nodes: the linear interpolant, no search
        BOOST_CHECK_EQUAL(interpolate(c.method, set, set.nodes()[i] + 1e-15, values), values[i]);
      }
    }
  });
}

BOOST_AUTO_TEST_CASE(reproduces_polynomials_of_degree_n_minus_1) {
  // Inside, at the ends and outside of [0, 1] (extrapolation)
  forAllSets([](const Case& c, const NodeSet& set) {
    if (set.size() == 0) return;
    const auto polynomial = [&](const double x) {
      double value = 0.0;
      for (size_t k = 0; k < set.size(); k++) value = value * x + (0.3 + 0.1 * k);
      return value;
    };
    std::vector<double> values(set.size());
    for (size_t i = 0; i < values.size(); i++) values[i] = polynomial(set.nodes()[i]);
    for (const double x : {0.0, 0.137, 0.42, 0.5, 0.93, 1.0, -0.2, 1.5}) {
      // Round-off relative to the sum of |L_i(x) f_i| (large when extrapolating)
      double absSum = 0.0;
      const double value = interpolate(c.method, set, x, values, &absSum);
      BOOST_CHECK_SMALL(value - polynomial(x), 1e-12 * (1.0 + absSum));
    }
  });
}

BOOST_AUTO_TEST_CASE(closed_form_weights_equal_the_generic_ones) {
  // Up to a common factor: the generic weights have the maximum absolute value 1 and the sign of
  // prod_{j != i} (x_i - x_j), i.e. the last weight is positive
  const global_interpolation::BarycentricFormula generic;
  for (const NodeFamily& family :
       {NodeFamily(FirstTypeChebyshevNodes()), NodeFamily(ClenshawCurtisNodes())}) {
    for (const bool boundary : {false, true}) {
      for (const GPCntType nInner : {1u, 2u, 3u, 7u, 30u, 63u, 128u}) {
        const NodeSet set(family, nInner, boundary);
        std::vector<double> closed(set.size()), expected(set.size());
        family->getInterpolationMethod()->genWeights(set, closed);
        generic.genWeights(set, expected);
        double scale = 0.0;
        for (const double w : closed) scale = std::max(scale, std::abs(w));
        if (closed.back() < 0.0) scale = -scale;
        BOOST_TEST_CONTEXT("n " << set.size() << " boundary " << boundary) {
          for (size_t i = 0; i < closed.size(); i++) {
            BOOST_CHECK_SMALL(closed[i] / scale - expected[i], 1e-11);  // generic: O(n^2) round-off
          }
        }
      }
    }
  }
}

BOOST_AUTO_TEST_SUITE_END()
