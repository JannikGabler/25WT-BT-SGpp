// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file chebyshev_integrals_test.cpp
 * @brief Boost.Test cases for @c tools::quadrature::chebyshevIntegral and
 * @c tools::quadrature::cosineSumCoefficient against quadrature of @f$\cos(k\theta)\sin\theta@f$
 * in long double and exact small values.
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/unit_test.hpp>

#include <cmath>
#include <cstdint>
#include <numbers>
#include <sgpp/combigrid/tools/operators/quadrature/quadrature_rules/chebyshev_integrals.hpp>

namespace {

using sgpp::combigrid::tools::quadrature::chebyshevIntegral;
using sgpp::combigrid::tools::quadrature::cosineSumCoefficient;

/// int_{-1}^{1} T_k(t) dt = int_0^pi cos(k theta) sin(theta) dtheta by the composite midpoint rule
/// in long double: error about h^2 / 12 = 2e-9 (Euler-Maclaurin, f'(pi) - f'(0) = -2 for even k)
long double numericChebyshevIntegral(const uint64_t k) {
  constexpr int POINTS = 20000;
  const long double h = std::numbers::pi_v<long double> / POINTS;
  long double sum = 0.0L;
  for (int i = 0; i < POINTS; i++) {
    const long double theta = (i + 0.5L) * h;
    sum += std::cos(static_cast<long double>(k) * theta) * std::sin(theta);
  }
  return sum * h;
}

}  // namespace

BOOST_AUTO_TEST_SUITE(tools_quadrature_chebyshev_integrals)

BOOST_AUTO_TEST_CASE(exact_small_values) {
  BOOST_CHECK_EQUAL(chebyshevIntegral(0), 2.0);
  BOOST_CHECK_EQUAL(chebyshevIntegral(1), 0.0);
  BOOST_CHECK_EQUAL(chebyshevIntegral(2), -2.0 / 3.0);
  BOOST_CHECK_EQUAL(chebyshevIntegral(7), 0.0);
  BOOST_CHECK_EQUAL(cosineSumCoefficient(1), 1.0 / 3.0);
  BOOST_CHECK_EQUAL(cosineSumCoefficient(2), 1.0 / 15.0);
}

BOOST_AUTO_TEST_CASE(match_numeric_integrals) {
  for (uint64_t k = 0; k <= 40; k++) {
    BOOST_CHECK_SMALL(static_cast<double>(chebyshevIntegral(k) - numericChebyshevIntegral(k)),
                      1e-7);
  }
  for (uint64_t j = 1; j <= 20; j++) {
    // 1 / (4j^2 - 1) = -int T_{2j} / 2, bitwise: halving is exact
    BOOST_CHECK_EQUAL(cosineSumCoefficient(j), -0.5 * chebyshevIntegral(2 * j));
  }
}

BOOST_AUTO_TEST_SUITE_END()
