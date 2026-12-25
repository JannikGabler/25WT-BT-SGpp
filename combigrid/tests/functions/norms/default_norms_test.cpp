// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file default_norms_test.cpp
 * @brief Boost.Test cases for the built-in vector norms (@c VectorNorm): values, absolute values,
 * identity for one non-negative value (bitwise, also 0, subnormal and infinite values), scaling of
 * the euclidean norm, zero weights, relative maximum (also zero magnitudes), NaN propagation and
 * invalid arguments.
 */

#define BOOST_TEST_DYN_LINK
#include <boost/test/unit_test.hpp>

#include <bit>
#include <cmath>
#include <cstdint>
#include <limits>
#include <sgpp/combigrid/functions/norms/default_norms.hpp>
#include <stdexcept>
#include <vector>

using sgpp::combigrid::euclideanNorm;
using sgpp::combigrid::maxNorm;
using sgpp::combigrid::relativeMaxNorm;
using sgpp::combigrid::sumNorm;
using sgpp::combigrid::VectorNorm;
using sgpp::combigrid::weightedMaxNorm;

namespace {

constexpr double INF = std::numeric_limits<double>::infinity();
constexpr double NAN_VALUE = std::numeric_limits<double>::quiet_NaN();

uint64_t bitsOf(const double value) { return std::bit_cast<uint64_t>(value); }

double apply(const VectorNorm& norm, const std::vector<double>& values) { return norm(values); }

}  // namespace

BOOST_AUTO_TEST_SUITE(default_norms)

BOOST_AUTO_TEST_CASE(builtin_norms_are_the_identity_for_one_value) {
  const std::vector<VectorNorm> norms{maxNorm(), sumNorm(), euclideanNorm(), weightedMaxNorm({1})};
  for (const double value : {0.0, 1.0, 3.5e-7, std::numeric_limits<double>::denorm_min(),
                             std::numeric_limits<double>::min(), 1e300, 1.7e308, INF}) {
    for (const VectorNorm& norm : norms) {
      BOOST_CHECK_EQUAL(bitsOf(apply(norm, {value})), bitsOf(value));
    }
  }
}

BOOST_AUTO_TEST_CASE(builtin_norm_values) {
  const std::vector<double> e{3.0, 4.0, 1.0};
  BOOST_CHECK_EQUAL(apply(maxNorm(), e), 4.0);
  BOOST_CHECK_EQUAL(apply(sumNorm(), e), 8.0);
  BOOST_CHECK_CLOSE_FRACTION(apply(euclideanNorm(), e), std::sqrt(26.0), 1e-15);
  BOOST_CHECK_EQUAL(apply(weightedMaxNorm({1.0, 0.5, 10.0}), e), 10.0);
  BOOST_CHECK_EQUAL(apply(weightedMaxNorm({0.0, 1.0, 0.0}), e), 4.0);  // selects output 1
  for (const VectorNorm& norm : {maxNorm(), sumNorm(), euclideanNorm()}) {
    BOOST_CHECK_EQUAL(apply(norm, {}), 0.0);
    BOOST_CHECK_EQUAL(apply(norm, {0.0, 0.0}), 0.0);
  }
  // No overflow / underflow of the squares
  BOOST_CHECK_CLOSE_FRACTION(apply(euclideanNorm(), {3e300, 4e300}), 5e300, 1e-15);
  BOOST_CHECK_CLOSE_FRACTION(apply(euclideanNorm(), {3e-300, 4e-300}), 5e-300, 1e-15);
  BOOST_CHECK_EQUAL(apply(euclideanNorm(), {1.0, INF}), INF);
  // A zero weight skips its output (0 * inf would be NaN); all weights 0 give 0
  BOOST_CHECK_EQUAL(apply(weightedMaxNorm({0.0, 2.0}), {INF, 1.5}), 3.0);
  BOOST_CHECK_EQUAL(apply(weightedMaxNorm({0.0, 0.0}), {1.0, 2.0}), 0.0);
}

BOOST_AUTO_TEST_CASE(builtin_norms_use_absolute_values) {
  for (const double value : {-2.5, -0.0, -INF}) {
    for (const VectorNorm& norm : {maxNorm(), sumNorm(), euclideanNorm(), weightedMaxNorm({1})}) {
      BOOST_CHECK_EQUAL(bitsOf(apply(norm, {value})), bitsOf(std::abs(value)));
    }
  }
  const std::vector<double> e{-3.0, 4.0, -1.0};
  BOOST_CHECK_EQUAL(apply(maxNorm(), e), 4.0);
  BOOST_CHECK_EQUAL(apply(maxNorm(), {-5.0, 4.0}), 5.0);
  BOOST_CHECK_EQUAL(apply(sumNorm(), e), 8.0);
  BOOST_CHECK_CLOSE_FRACTION(apply(euclideanNorm(), e), std::sqrt(26.0), 1e-15);
  BOOST_CHECK_EQUAL(apply(weightedMaxNorm({2.0, 1.0, 10.0}), e), 10.0);
  BOOST_CHECK_EQUAL(apply(weightedMaxNorm({0.0, 0.0, 1.0}), {-INF, 1.0, -2.0}), 2.0);
}

BOOST_AUTO_TEST_CASE(builtin_norms_propagate_nan) {
  for (const VectorNorm& norm :
       {maxNorm(), sumNorm(), euclideanNorm(), weightedMaxNorm({1, 1, 1})}) {
    BOOST_CHECK(std::isnan(apply(norm, {1.0, NAN_VALUE, 2.0})));
    BOOST_CHECK(std::isnan(apply(norm, {NAN_VALUE, 5.0, 0.0})));
  }
}

BOOST_AUTO_TEST_CASE(weighted_max_rejects_invalid_weights_and_sizes) {
  BOOST_CHECK_THROW(weightedMaxNorm({}), std::invalid_argument);
  BOOST_CHECK_THROW(weightedMaxNorm({1.0, -1.0}), std::invalid_argument);
  BOOST_CHECK_THROW(weightedMaxNorm({1.0, INF}), std::invalid_argument);
  BOOST_CHECK_THROW(weightedMaxNorm({NAN_VALUE}), std::invalid_argument);
  const VectorNorm norm = weightedMaxNorm({1.0, 2.0});
  BOOST_CHECK_THROW(apply(norm, {1.0}), std::invalid_argument);
  BOOST_CHECK_THROW(apply(norm, {1.0, 2.0, 3.0}), std::invalid_argument);
}

BOOST_AUTO_TEST_CASE(relative_max_divides_by_the_magnitudes) {
  const VectorNorm norm = relativeMaxNorm({4.0, -0.5, 0x1p-40});  // the sign does not matter
  BOOST_CHECK_EQUAL(apply(norm, {2.0, 0.0, 0.0}), 0.5);
  BOOST_CHECK_EQUAL(apply(norm, {2.0, -1.0, 0.0}), 2.0);
  BOOST_CHECK_EQUAL(apply(norm, {2.0, 1.0, 0x1p-38}), 4.0);
  BOOST_CHECK_EQUAL(apply(norm, {0.0, 0.0, 0.0}), 0.0);
  BOOST_CHECK_EQUAL(apply(relativeMaxNorm({1e300, 1e-300}), {1e300, 0.0}), 1.0);
  BOOST_CHECK(std::isnan(apply(norm, {1.0, NAN_VALUE, 2.0})));
}

BOOST_AUTO_TEST_CASE(relative_max_judges_zero_magnitudes_at_the_largest_one) {
  for (const double zero : {0.0, -0.0, std::numeric_limits<double>::denorm_min()}) {
    const VectorNorm norm = relativeMaxNorm({4.0, zero, 0.5});
    BOOST_CHECK_EQUAL(apply(norm, {0.0, 2.0, 0.0}), 0.5);
    BOOST_CHECK_EQUAL(apply(norm, {0.0, 2.0, 1.0}), 2.0);
    // Only zeros: the maximum norm
    BOOST_CHECK_EQUAL(apply(relativeMaxNorm({zero, zero}), {3.0, -5.0}), 5.0);
  }
}

BOOST_AUTO_TEST_CASE(relative_max_rejects_invalid_magnitudes_and_sizes) {
  BOOST_CHECK_THROW(relativeMaxNorm({}), std::invalid_argument);
  BOOST_CHECK_THROW(relativeMaxNorm({1.0, INF}), std::invalid_argument);
  BOOST_CHECK_THROW(relativeMaxNorm({NAN_VALUE, 1.0}), std::invalid_argument);
  BOOST_CHECK_THROW(apply(relativeMaxNorm({1.0, 2.0}), {1.0}), std::invalid_argument);
}

BOOST_AUTO_TEST_SUITE_END()
