// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file estimate_output_magnitudes_test.cpp
 * @brief Boost.Test cases for @c estimateOutputMagnitudes: values, domain mapping, independence of
 * the thread count, evaluations, the end-of-operator hook, non-finite values, exceptions and
 * invalid arguments.
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/unit_test.hpp>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstddef>
#include <limits>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/functions/source_functions/vector_source_function.hpp>
#include <sgpp/combigrid/operators/output_magnitudes/estimate_output_magnitudes.hpp>
#include <sgpp/combigrid/tools/data_vector/normalization.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/interp_gain_tools.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <stdexcept>
#include <vector>

#include "../dimension_adaptive_refinement/dim_adapt_ref_test_tools.hpp"

using dim_adapt_ref_test::ThreadCount;
using sgpp::base::DataVector;
using sgpp::combigrid::estimateOutputMagnitudes;
using sgpp::combigrid::HyperCubeArea;
using sgpp::combigrid::VectorSourceFunc;

namespace {

/// Outputs of different signs and sizes; output 2 is 0.
void testFunc(const DataVector& x, std::span<double> out) {
  double sum = 0.0;
  for (const double coordinate : x) sum += coordinate;
  out[0] = std::exp(sum);
  out[1] = -1e-9 * (1.0 + sum * sum);
  out[2] = 0.0;
}

/// Counts the calls of the end-of-operator hook.
class HookCounter : public VectorSourceFunc {
 public:
  using VectorSourceFunc::VectorSourceFunc;
  void finishOperatorCall() const override { nCalls++; }
  mutable size_t nCalls = 0;
};

}  // namespace

BOOST_AUTO_TEST_SUITE(estimate_output_magnitudes)

BOOST_AUTO_TEST_CASE(largest_absolute_values_at_the_points_mapped_to_the_domain) {
  const VectorSourceFunc f(testFunc, 3);
  for (const HyperCubeArea& domain :
       {HyperCubeArea{{0.0, 1.0}}, HyperCubeArea{{-1.0, 2.0}, {0.5, 0.75}, {-3.0, -1.0}}}) {
    for (const size_t nPoints : {1, 16, 64, 100}) {
      std::vector<double> expected(3, 0.0), values(3);
      for (const DataVector& unit :
           sgpp::combigrid::tools::dim_adapt_ref::uniformUnitPoints(nPoints, domain.size())) {
        testFunc(sgpp::combigrid::tools::denormalizeDataVector(unit, domain), values);
        for (size_t k = 0; k < 3; k++) expected[k] = std::max(expected[k], std::abs(values[k]));
      }
      const std::vector<double> result = estimateOutputMagnitudes(f, domain, nPoints);
      BOOST_CHECK_EQUAL_COLLECTIONS(result.begin(), result.end(), expected.begin(), expected.end());
      BOOST_CHECK_EQUAL(result[2], 0.0);
    }
    BOOST_CHECK(estimateOutputMagnitudes(f, domain) == estimateOutputMagnitudes(f, domain, 64));
  }
}

BOOST_AUTO_TEST_CASE(the_result_does_not_depend_on_the_thread_count) {
  const VectorSourceFunc f(testFunc, 3);
  const HyperCubeArea domain(5, {-1.0, 1.0});
  std::vector<std::vector<double>> results;
  for (const int nThreads : {1, 3, 16}) {
    const ThreadCount threads(nThreads);
    results.push_back(estimateOutputMagnitudes(f, domain));
  }
  BOOST_CHECK(results[1] == results[0]);
  BOOST_CHECK(results[2] == results[0]);
}

BOOST_AUTO_TEST_CASE(one_evaluation_per_point_and_one_hook_call) {
  std::atomic<size_t> count{0};
  const HookCounter f(
      [&count](const DataVector& x, std::span<double> out) {
        count++;
        testFunc(x, out);
      },
      3);
  estimateOutputMagnitudes(f, HyperCubeArea(2, {0.0, 1.0}), 50);
  BOOST_CHECK_EQUAL(count.load(), 50U);
  BOOST_CHECK_EQUAL(f.nCalls, 1U);
}

BOOST_AUTO_TEST_CASE(values_that_are_not_finite_are_reported) {
  const VectorSourceFunc f(
      [](const DataVector& x, std::span<double> out) {
        const bool special = x[0] > 0.5;
        out[0] = special ? std::numeric_limits<double>::quiet_NaN() : 1.0;
        out[1] = special ? -std::numeric_limits<double>::infinity() : 1.0;
        out[2] = x[0];
      },
      3);
  const std::vector<double> result = estimateOutputMagnitudes(f, {{0.0, 1.0}});
  BOOST_CHECK(std::isnan(result[0]));
  BOOST_CHECK_EQUAL(result[1], std::numeric_limits<double>::infinity());
  BOOST_CHECK(result[2] > 0.5 && result[2] < 1.0);
}

BOOST_AUTO_TEST_CASE(exceptions_of_the_function_and_invalid_arguments) {
  const HookCounter failing(
      [](const DataVector&, std::span<double>) { throw std::runtime_error("failure"); }, 1);
  for (const int nThreads : {1, 16}) {
    const ThreadCount threads(nThreads);
    BOOST_CHECK_THROW(estimateOutputMagnitudes(failing, {{0.0, 1.0}}), std::runtime_error);
  }
  BOOST_CHECK_EQUAL(failing.nCalls, 0U);

  const VectorSourceFunc f(testFunc, 3);
  BOOST_CHECK_THROW(estimateOutputMagnitudes(f, HyperCubeArea()), std::invalid_argument);
  BOOST_CHECK_THROW(estimateOutputMagnitudes(f, {{0.0, 1.0}}, 0), std::invalid_argument);
}

BOOST_AUTO_TEST_SUITE_END()
