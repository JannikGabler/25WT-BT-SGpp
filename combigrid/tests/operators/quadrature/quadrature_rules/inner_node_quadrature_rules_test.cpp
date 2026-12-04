// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file inner_node_quadrature_rules_test.cpp
 * @brief Boost.Test cases for the 1D quadrature rules of the equidistant and Clenshaw-Curtis
 * families on node sets without the boundary nodes (the levels below a boundary level offset):
 * Fejér's second rule and the composite Simpson / trapezoidal rules of the inner nodes.
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/unit_test.hpp>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <numbers>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/node_families/getter/clenshaw_curtis_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/getter/equidistant_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/getter/second_type_chebyshev_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/default_rules/clenshaw_curtis_quadrature_rule.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/default_rules/fejer_second_quadrature_rule.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/default_rules/simpson_quadrature_rule.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/default_rules/trapezoidal_quadrature_rule.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/getters/clenshaw_curtis_quadrature_rule_getter.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/getters/fejer_second_quadrature_rule_getter.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/getters/simpson_quadrature_rule_getter.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/getters/trapezoidal_quadrature_rule_getter.hpp>
#include <sgpp/combigrid/tools/defines/dependencies_defines.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <stdexcept>
#include <string>
#include <vector>

using sgpp::base::DataVector;
using sgpp::combigrid::GPCntType;
using sgpp::combigrid::NodeFamily;
using sgpp::combigrid::QuadRule;
using sgpp::combigrid::quadrature_rules::ClenshawCurtisQuadRule;
using sgpp::combigrid::quadrature_rules::FejerSecondQuadRule;
using sgpp::combigrid::quadrature_rules::SimpsonQuadRule;
using sgpp::combigrid::quadrature_rules::TrapezoidalQuadRule;

namespace {

/// Weights on [0, 1] (nodes in increasing order) by mpmath at 60 digits, computed independently
/// of the C++ formulas: Fejér's second rule as the solution of the moment system on the inner
/// Clenshaw-Curtis nodes; the equidistant rules as the integrals of the Lagrange polynomials of
/// each panel (Simpson: quadratic on [2ih, 2(i+1)h], the end panels through h, 2h, 3h and
/// mirrored; trapezoidal: linear per segment, the end segments extended).
const std::vector<double> FEJER2_N2{0.5, 0.5};
const std::vector<double> FEJER2_N3{0.33333333333333333, 0.33333333333333333, 0.33333333333333333};
const std::vector<double> FEJER2_N6{0.11345762336221477, 0.16339693018849316, 0.22314544644929207,
                                    0.22314544644929207, 0.16339693018849316, 0.11345762336221477};
const std::vector<double> FEJER2_N7{0.088982340481024951, 0.12380952380952381, 0.19673194523326076,
                                    0.18095238095238095,  0.19673194523326076, 0.12380952380952381,
                                    0.088982340481024951};
const std::vector<double> SIMPSON_N3{0.66666666666666667, -0.33333333333333333,
                                     0.66666666666666667};
const std::vector<double> SIMPSON_N5{0.38888888888888889, -0.055555555555555556,
                                     0.33333333333333333, -0.055555555555555556,
                                     0.38888888888888889};
const std::vector<double> SIMPSON_N9{
    0.23333333333333333,  -0.033333333333333333, 0.16666666666666667,
    0.066666666666666667, 0.13333333333333333,   0.066666666666666667,
    0.16666666666666667,  -0.033333333333333333, 0.23333333333333333};
const std::vector<double> TRAPEZOID_N2{0.5, 0.5};
const std::vector<double> TRAPEZOID_N4{0.4, 0.1, 0.1, 0.4};
const std::vector<double> TRAPEZOID_N6{0.28571428571428571,  0.071428571428571429,
                                       0.14285714285714286,  0.14285714285714286,
                                       0.071428571428571429, 0.28571428571428571};

const FejerSecondQuadRule FEJER2;
const SimpsonQuadRule INNER_SIMPSON(false);
const TrapezoidalQuadRule INNER_TRAPEZOID(false);

std::vector<double> weightsOf(const QuadRule& rule, const size_t nNodes) {
  std::vector<double> weights(nNodes);
  rule.genWeightsInplace(weights);
  return weights;
}

void checkClose(const std::vector<double>& actual, const std::vector<double>& expected,
                const double tol, const std::string& what) {
  BOOST_REQUIRE_EQUAL(actual.size(), expected.size());
  for (size_t i = 0; i < actual.size(); i++) {
    BOOST_CHECK_MESSAGE(std::abs(actual[i] - expected[i]) <= tol,
                        what << " weight " << i << ": " << actual[i] << " vs. " << expected[i]);
  }
}

bool symmetricBitwise(const std::vector<double>& weights) {
  return std::equal(weights.begin(), weights.end(), weights.rbegin());
}

/// Fejér's second rule on [0, 1] for n inner nodes by its classical formula in long double:
/// w_k = 2 sin(t_k) / m * sum_{j=1..m/2} sin((2j - 1) t_k) / (2j - 1), t_k = k pi / m, m = n + 1
/// (the arguments reduced exactly modulo 2 pi).
std::vector<double> fejerSecondReference(const size_t n) {
  const uint64_t m = n + 1;
  std::vector<double> weights(n);
  for (uint64_t k = 1; k <= n; k++) {
    long double sum = 0.0L;
    for (uint64_t j = 1; j <= m / 2; j++) {
      const uint64_t r = ((2 * j - 1) * k) % (2 * m);
      sum += std::sin(std::numbers::pi_v<long double> * static_cast<long double>(r) /
                      static_cast<long double>(m)) /
             static_cast<long double>(2 * j - 1);
    }
    const long double sinT = std::sin(std::numbers::pi_v<long double> *
                                      static_cast<long double>(k) / static_cast<long double>(m));
    weights[k - 1] = static_cast<double>(2.0L * sinT / static_cast<long double>(m) * sum);
  }
  return weights;
}

/// The integral of T_k(2x - 1) over [0, 1].
double chebyshevMoment(const size_t k) {
  if (k % 2 == 1) return 0.0;
  const double kDouble = static_cast<double>(k);
  return 1.0 / (1.0 - kDouble * kDouble);
}

/// The largest error of the rule on T_0(2x - 1), ..., T_maxDegree(2x - 1) (Chebyshev recurrence).
double maxMomentError(const std::vector<double>& weights, const DataVector& nodes,
                      const size_t maxDegree) {
  std::vector<double> sums(maxDegree + 1, 0.0);
  for (size_t i = 0; i < weights.size(); i++) {
    const double t = 2.0 * nodes[i] - 1.0;
    double previous = 1.0, current = t;
    sums[0] += weights[i];
    if (maxDegree >= 1) sums[1] += weights[i] * t;
    for (size_t k = 2; k <= maxDegree; k++) {
      const double next = 2.0 * t * current - previous;
      previous = current;
      current = next;
      sums[k] += weights[i] * current;
    }
  }
  double maxError = 0.0;
  for (size_t k = 0; k <= maxDegree; k++) {
    maxError = std::max(maxError, std::abs(sums[k] - chebyshevMoment(k)));
  }
  return maxError;
}

/// The error of the rule on @p f with the exact integral @p exact over [0, 1] (nodes j / (n + 1)).
template <typename F>
double equidistantError(const std::vector<double>& weights, const F& f, const double exact) {
  const double h = 1.0 / static_cast<double>(weights.size() + 1);
  long double sum = 0.0L;
  for (size_t j = 0; j < weights.size(); j++) {
    sum += weights[j] * f(h * static_cast<double>(j + 1));
  }
  return static_cast<double>(sum - exact);
}

long double sumOf(const std::vector<double>& weights) {
  long double sum = 0.0L;
  for (const double w : weights) sum += w;
  return sum;
}

double absSumOf(const std::vector<double>& weights) {
  double sum = 0.0;
  for (const double w : weights) sum += std::abs(w);
  return sum;
}

}  // namespace

BOOST_AUTO_TEST_SUITE(inner_node_quadrature_rules)

BOOST_AUTO_TEST_CASE(small_rules_and_flags) {
  for (const QuadRule* rule : std::vector<const QuadRule*>{&FEJER2, &INNER_SIMPSON}) {
    BOOST_CHECK(weightsOf(*rule, 1) == std::vector<double>{1.0});  // the midpoint
  }
  BOOST_CHECK(weightsOf(INNER_TRAPEZOID, 1) == std::vector<double>{1.0});
  BOOST_CHECK(weightsOf(FEJER2, 0).empty());
  BOOST_CHECK(weightsOf(INNER_TRAPEZOID, 0).empty());
  BOOST_CHECK_THROW(weightsOf(INNER_SIMPSON, 4), std::invalid_argument);
  BOOST_CHECK(!INNER_SIMPSON.includesBoundary() && SimpsonQuadRule(true).includesBoundary());
  BOOST_CHECK(!INNER_TRAPEZOID.includesBoundary() && TrapezoidalQuadRule(true).includesBoundary());
}

BOOST_AUTO_TEST_CASE(weights_match_high_precision_reference) {
  const double tol = 4e-16;
  checkClose(weightsOf(FEJER2, 2), FEJER2_N2, tol, "Fejer-2 n2");
  checkClose(weightsOf(FEJER2, 3), FEJER2_N3, tol, "Fejer-2 n3");
  checkClose(weightsOf(FEJER2, 6), FEJER2_N6, tol, "Fejer-2 n6");
  checkClose(weightsOf(FEJER2, 7), FEJER2_N7, tol, "Fejer-2 n7");
  checkClose(weightsOf(INNER_SIMPSON, 3), SIMPSON_N3, tol, "Simpson n3");
  checkClose(weightsOf(INNER_SIMPSON, 5), SIMPSON_N5, tol, "Simpson n5");
  checkClose(weightsOf(INNER_SIMPSON, 9), SIMPSON_N9, tol, "Simpson n9");
  checkClose(weightsOf(INNER_TRAPEZOID, 2), TRAPEZOID_N2, tol, "trapezoidal n2");
  checkClose(weightsOf(INNER_TRAPEZOID, 4), TRAPEZOID_N4, tol, "trapezoidal n4");
  checkClose(weightsOf(INNER_TRAPEZOID, 6), TRAPEZOID_N6, tol, "trapezoidal n6");
}

BOOST_AUTO_TEST_CASE(fejer_second_exact_up_to_degree_n_minus_1) {
  const NodeFamily* const cc = sgpp::combigrid::getClenshawCurtisNodes();
  for (size_t n = 1; n <= 80; n++) {
    const std::vector<double> w = weightsOf(FEJER2, n);
    const double error = maxMomentError(w, cc->genNodes(static_cast<GPCntType>(n), false), n - 1);
    BOOST_CHECK_MESSAGE(error <= 1e-14, "n = " << n << ": moment error " << error);
  }
}

BOOST_AUTO_TEST_CASE(fejer_second_matches_classical_formula) {
  // Any FFT backend or none (the Clenshaw-Curtis weights below the correction)
  for (const size_t n : {2, 3, 4, 7, 8, 15, 16, 31, 100, 127, 255}) {
    checkClose(weightsOf(FEJER2, n), fejerSecondReference(n), 4e-16,
               "Fejer-2 n" + std::to_string(n));
  }
}

BOOST_AUTO_TEST_CASE(fejer_second_positive_symmetric_and_normalized) {
  std::vector<size_t> sizes{1, 2, 3, 4, 5, 7, 8, 31, 64, 127, 255, 1023};
#ifdef SGPP_COMBIGRID_HAVE_FFT
  sizes.insert(sizes.end(), {8191, 32767, 131071});  // O(n^2) without an FFT backend
#endif
  for (const size_t n : sizes) {
    const std::vector<double> w = weightsOf(FEJER2, n);
    BOOST_CHECK_MESSAGE(symmetricBitwise(w), "n = " << n);
    BOOST_CHECK_MESSAGE(*std::ranges::min_element(w) > 0.0, "n = " << n);
    BOOST_CHECK_SMALL(static_cast<double>(sumOf(w) - 1.0L), 1e-14);
  }
}

BOOST_AUTO_TEST_CASE(inner_simpson_exact_for_cubics_and_its_piecewise_quadratics) {
  for (size_t n = 3; n <= 129; n += 2) {
    const std::vector<double> w = weightsOf(INNER_SIMPSON, n);
    const double h = 1.0 / static_cast<double>(n + 1);
    BOOST_CHECK_MESSAGE(symmetricBitwise(w), "n = " << n);
    for (size_t p = 0; p <= 3; p++) {
      const double error = equidistantError(
          w, [p](const double x) { return std::pow(x, static_cast<double>(p)); },
          1.0 / static_cast<double>(p + 1));
      BOOST_CHECK_MESSAGE(std::abs(error) <= 1e-14, "n = " << n << ", x^" << p << ": " << error);
    }
    // (x - c)_+^2 for every panel boundary c = 2ih with 4h <= c <= 1 - 4h (the end panels, whose
    // quadratic is extended to the boundary, are not split)
    for (size_t i = 2; 2 * i + 4 <= n + 1; i++) {
      const double c = 2.0 * static_cast<double>(i) * h;
      const double error = equidistantError(
          w, [c](const double x) { return (x > c) ? (x - c) * (x - c) : 0.0; },
          std::pow(1.0 - c, 3.0) / 3.0);
      BOOST_CHECK_MESSAGE(std::abs(error) <= 1e-14, "n = " << n << ", c = " << c << ": " << error);
    }
    // Stability: sum |w| = 1 + 4h/3 (n >= 5), 5/3 (n = 3)
    BOOST_CHECK_CLOSE(absSumOf(w), (n == 3) ? 5.0 / 3.0 : 1.0 + 4.0 * h / 3.0, 1e-12);
  }
}

BOOST_AUTO_TEST_CASE(inner_trapezoid_exact_for_linear_functions_and_positive) {
  for (size_t n = 2; n <= 64; n++) {
    const std::vector<double> w = weightsOf(INNER_TRAPEZOID, n);
    BOOST_CHECK_MESSAGE(symmetricBitwise(w), "n = " << n);
    BOOST_CHECK_SMALL(static_cast<double>(sumOf(w) - 1.0L), 1e-14);
    const double error = equidistantError(w, [](const double x) { return 3.0 * x - 1.0; }, 0.5);
    BOOST_CHECK_SMALL(error, 1e-14);
    // The piecewise linear interpolant: exact for (x - c)_+ at every node c = jh, 2 <= j <= n - 1
    const double h = 1.0 / static_cast<double>(n + 1);
    for (size_t j = 2; j + 1 <= n; j++) {
      const double c = static_cast<double>(j) * h;
      const double kinkError = equidistantError(
          w, [c](const double x) { return std::max(x - c, 0.0); }, (1.0 - c) * (1.0 - c) / 2.0);
      BOOST_CHECK_MESSAGE(std::abs(kinkError) <= 1e-14, "n = " << n << ", c = " << c);
    }
    BOOST_CHECK(*std::ranges::min_element(w) >= 0.0);
  }
}

BOOST_AUTO_TEST_CASE(rules_with_boundary_unchanged) {
  // Closed composite rules (h = 1 / (n - 1)) and Clenshaw-Curtis exact up to degree n - 1
  const std::vector<double> simpson = weightsOf(SimpsonQuadRule(true), 5);
  checkClose(simpson, {1.0 / 12, 4.0 / 12, 2.0 / 12, 4.0 / 12, 1.0 / 12}, 1e-16, "Simpson n5");
  const std::vector<double> trapezoid = weightsOf(TrapezoidalQuadRule(true), 4);
  checkClose(trapezoid, {1.0 / 6, 1.0 / 3, 1.0 / 3, 1.0 / 6}, 1e-16, "trapezoidal n4");
  const NodeFamily* const cc = sgpp::combigrid::getClenshawCurtisNodes();
  const ClenshawCurtisQuadRule clenshawCurtis;
  for (size_t n = 2; n <= 40; n++) {
    const std::vector<double> w = weightsOf(clenshawCurtis, n);
    BOOST_CHECK_SMALL(maxMomentError(w, cc->genNodes(static_cast<GPCntType>(n), true), n - 1),
                      1e-14);
  }
}

BOOST_AUTO_TEST_CASE(gen_weights_matches_gen_weights_inplace) {
  const std::vector<const QuadRule*> rules{&FEJER2, &INNER_TRAPEZOID};
  for (const QuadRule* rule : rules) {
    for (const GPCntType n : {0u, 1u, 2u, 10u, 33u}) {
      const DataVector weights = rule->genWeights(n);
      const std::vector<double> inplace = weightsOf(*rule, n);
      BOOST_CHECK(std::equal(weights.begin(), weights.end(), inplace.begin(), inplace.end()));
    }
  }
  const DataVector simpson = INNER_SIMPSON.genWeights(33);
  const std::vector<double> inplace = weightsOf(INNER_SIMPSON, 33);
  BOOST_CHECK(std::equal(simpson.begin(), simpson.end(), inplace.begin(), inplace.end()));
}

BOOST_AUTO_TEST_CASE(node_families_return_their_rules) {
  using sgpp::combigrid::getClenshawCurtisQuadRule;
  using sgpp::combigrid::getFejerSecondQuadRule;
  using sgpp::combigrid::getSimpsonQuadRule;
  using sgpp::combigrid::getTrapezoidalQuadRule;
  const NodeFamily* const equi = sgpp::combigrid::getEquidistantNodes();
  const NodeFamily* const cc = sgpp::combigrid::getClenshawCurtisNodes();
  const NodeFamily* const cheb2 = sgpp::combigrid::getSecondTypeChebyshevNodes();
  for (const bool boundary : {false, true}) {
    for (const GPCntType n : {1u, 2u, 3u, 4u, 17u}) {
      const QuadRule* const equiRule =
          (n % 2 == 1) ? getSimpsonQuadRule(boundary) : getTrapezoidalQuadRule(boundary);
      BOOST_CHECK(equi->getQuadRule(n, boundary) == equiRule);
      const QuadRule* const ccRule =
          boundary ? getClenshawCurtisQuadRule() : getFejerSecondQuadRule();
      BOOST_CHECK(cc->getQuadRule(n, boundary) == ccRule);
      BOOST_CHECK(cheb2->getQuadRule(n, boundary) == ccRule);
    }
  }
  BOOST_CHECK(getSimpsonQuadRule(false) != getSimpsonQuadRule(true));
  BOOST_CHECK(getTrapezoidalQuadRule(false) != getTrapezoidalQuadRule(true));
}

BOOST_AUTO_TEST_SUITE_END()
