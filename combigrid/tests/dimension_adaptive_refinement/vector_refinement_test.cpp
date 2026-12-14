// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file vector_refinement_test.cpp
 * @brief Boost.Test cases for the dimension-adaptive refinement with vector-valued source functions
 * (DimAdaptRefQuadGainIndicator with a VectorSourceFunc, output norms in the indicator and the
 * criteria): agreement with the scalar indicator per output and with the vector quadrature, one
 * output = the scalar run, the normed tolerance and statistics, caching, exceptions and invalid
 * norms.
 */

#define BOOST_TEST_DYN_LINK
#include <boost/test/tools/context.hpp>
#include <boost/test/unit_test.hpp>

#include <algorithm>
#include <atomic>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <memory>
#include <set>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_composite_product_indicator.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_criteria.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_new_points_indicator.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_quad_gain_indicator.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_statistics.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_stop_reason.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_tg_point_count_indicator.hpp>
#include <sgpp/combigrid/functions/norms/default_norms.hpp>
#include <sgpp/combigrid/functions/source_functions/caching/cached_vector_source_function.hpp>
#include <sgpp/combigrid/functions/source_functions/source_function.hpp>
#include <sgpp/combigrid/functions/source_functions/vector_source_function.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature.hpp>
#include <sgpp/combigrid/tools/defines/dependencies_defines.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <stdexcept>
#include <string>
#include <vector>

#include "builtin_indicator_test_tools.hpp"
#include "dim_adapt_ref_test_tools.hpp"

using sgpp::base::DataVector;
using sgpp::combigrid::DimAdaptRefCompositeProductIndicator;
using sgpp::combigrid::DimAdaptRefCriteria;
using sgpp::combigrid::DimAdaptRefIndicator;
using sgpp::combigrid::DimAdaptRefNewPointsIndicator;
using sgpp::combigrid::DimAdaptRefQuadGainIndicator;
using sgpp::combigrid::DimAdaptRefStatistics;
using sgpp::combigrid::DimAdaptRefStopReason;
using sgpp::combigrid::DimAdaptRefTGPointCountIndicator;
using sgpp::combigrid::SourceFunc;
using sgpp::combigrid::SparseGrid;
using sgpp::combigrid::VectorNorm;
using sgpp::combigrid::VectorSourceFunc;
using namespace builtin_indicator_test;  // NOLINT(build/namespaces)
using dim_adapt_ref_test::closureOf;
using dim_adapt_ref_test::ThreadCount;

namespace {

const Settings CC_B1{sgpp::combigrid::getClenshawCurtisNodes(), 1, true};

/// Output k: a smooth product whose anisotropy is rotated by k dimensions, scaled by @p scale^k
/// (outputs of different importance per dimension and magnitude).
double outputK(const DataVector& x, const size_t k, const double scale = 1.0) {
  double value = 1.0;
  for (size_t j = 0; j < x.size(); j++) {
    const double rank = static_cast<double>((j + k) % x.size() + 1);
    value *= 1.0 + (std::exp(0.7 * x[j]) - 0.3 * x[j] * x[j]) / (rank * rank);
  }
  return value * std::pow(scale, static_cast<double>(k));
}

std::function<void(const DataVector&, std::span<double>)> vectorCallable(const double scale = 1.0) {
  return [scale](const DataVector& x, std::span<double> out) {
    for (size_t k = 0; k < out.size(); k++) out[k] = outputK(x, k, scale);
  };
}

SourceFunc scalarFunc(const size_t k, const double scale = 1.0) {
  return SourceFunc([k, scale](const DataVector& x) { return outputK(x, k, scale); });
}

DimAdaptRefCriteria budgetCriteria(const size_t nDim, const size_t maxEvaluations) {
  DimAdaptRefCriteria criteria;
  criteria.maxBulk = 4;
  criteria.maxEvaluations = maxEvaluations;
  if (nDim == 1) criteria.maxLevel = {6};
  return criteria;
}

/// The tensor grids of @p grid in the canonical order with their coefficients.
std::vector<std::pair<MI, int64_t>> sequenceOf(const SparseGrid& grid) {
  std::vector<std::pair<MI, int64_t>> sequence;
  for (size_t tg = 0; tg < grid.nTG(); tg++) {
    const auto mi = grid.getTensorGridMIs()[tg];
    sequence.emplace_back(MI(mi.begin(), mi.end()), grid.getCoefficients()[tg]);
  }
  return sequence;
}

/// Statistics without the times (bit patterns of the values).
std::vector<uint64_t> digestOf(const DimAdaptRefStatistics& s) {
  std::vector<uint64_t> d{static_cast<uint64_t>(s.stopReason),
                          s.rounds,
                          s.addedTensorGrids,
                          s.requestedPoints,
                          s.initialBatchSize,
                          s.nMI,
                          s.nActive,
                          std::bit_cast<uint64_t>(s.maxRankingValue),
                          std::bit_cast<uint64_t>(s.errorEstimateNorm),
                          std::bit_cast<uint64_t>(s.rootErrorNorm)};
  for (const double v : s.errorEstimate) d.push_back(std::bit_cast<uint64_t>(v));
  for (const double v : s.rootErrorContributions) d.push_back(std::bit_cast<uint64_t>(v));
  return d;
}

/// Relative tolerance of agreements within round-off.
double tolOf(const double value) { return 1e-13 * std::max(1.0, std::abs(value)); }

}  // namespace

BOOST_AUTO_TEST_SUITE(dim_adapt_ref_vector_refinement)

BOOST_AUTO_TEST_CASE(one_output_vector_run_equals_the_scalar_run) {
  // The vector and scalar row loops (VectorValues vs. ScalarValues) may differ in the last bits
  // (e.g. FMA contraction): values are compared within round-off. The multi-index sequences agree
  // while the increments stay well above the round-off of Q (tolerance stop); deeper increments
  // (|Delta Q| near 1e-16 |Q|) are round-off themselves and their order may differ.
  for (const int nThreads : {1, 16}) {
    for (const bool product : {false, true}) {
      BOOST_TEST_CONTEXT(nThreads << " threads, product " << product) {
        const ThreadCount threads(nThreads);
        const SourceFunc scalar = scalarFunc(0);
        const VectorSourceFunc vector(vectorCallable(), 1);
        DimAdaptRefQuadGainIndicator scalarGain(scalar), vectorGain(vector);
        BOOST_CHECK_EQUAL(vectorGain.nErrorContributions(), 1U);
        DimAdaptRefNewPointsIndicator cost1, cost2;
        DimAdaptRefCompositeProductIndicator scalarProfit(scalarGain, cost1),
            vectorProfit(vectorGain, cost2);
        DimAdaptRefIndicator& a =
            product ? static_cast<DimAdaptRefIndicator&>(scalarProfit) : scalarGain;
        DimAdaptRefIndicator& b =
            product ? static_cast<DimAdaptRefIndicator&>(vectorProfit) : vectorGain;
        SparseGrid gridA = completeGrid(1, 3, CC_B1), gridB = completeGrid(1, 3, CC_B1);
        for (const double tolerance : {1e-6, 1e-8}) {
          DimAdaptRefCriteria criteria = budgetCriteria(3, 1000000);
          criteria.relTolerance = tolerance;
          const DimAdaptRefStatistics sa = gridA.refine(a, criteria);
          const DimAdaptRefStatistics sb = gridB.refine(b, criteria);
          BOOST_CHECK(sb.stopReason == DimAdaptRefStopReason::Tolerance);
          BOOST_CHECK(sequenceOf(gridA) == sequenceOf(gridB));
          BOOST_CHECK_EQUAL(sa.addedTensorGrids, sb.addedTensorGrids);
          BOOST_CHECK_EQUAL(sa.requestedPoints, sb.requestedPoints);
          BOOST_CHECK_SMALL(sa.errorEstimate[0] - sb.errorEstimate[0], 1e-14);
          BOOST_CHECK_SMALL(sa.errorEstimateNorm - sb.errorEstimateNorm, 1e-14);
          BOOST_CHECK_EQUAL(sb.errorEstimateNorm, sb.errorEstimate[0]);
          BOOST_REQUIRE_EQUAL(vectorGain.getIntegral().size(), 1U);
          BOOST_CHECK_SMALL(scalarGain.getIntegral()[0] - vectorGain.getIntegral()[0],
                            tolOf(scalarGain.getIntegral()[0]));
        }
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(output_k_equals_the_scalar_indicator_and_the_vector_quadrature) {
  // Families, boundary offsets, domains, d = 1 ... 3, m = 1, 2, 5: after a vector run, a scalar
  // indicator per output on the same grid (a call that adds nothing computes the whole set) gives
  // the same integral and error estimate; the integrals equal the vector quadrature.
  for (const Settings& settings : allSettings()) {
    for (const size_t nDim : {1, 2, 3}) {
      for (const size_t m : {1, 2, 5}) {
        BOOST_TEST_CONTEXT(describe(settings, nDim) << " m " << m) {
          SparseGrid grid = completeGrid(1, nDim, settings);
          const VectorSourceFunc f(vectorCallable(0.5), m);
          DimAdaptRefQuadGainIndicator gain(f);
          BOOST_CHECK_EQUAL(gain.getIntegral().size(), m);
          BOOST_CHECK(std::isnan(gain.getIntegral()[m - 1]));
          gain.setOutputNorm(sgpp::combigrid::sumNorm());
          grid.refine(gain, budgetCriteria(nDim, 3000));
          DimAdaptRefCriteria nothing = budgetCriteria(nDim, 0);
          const DimAdaptRefStatistics vs = grid.refine(gain, nothing);
          BOOST_CHECK_EQUAL(vs.addedTensorGrids, 0U);

          const DataVector q = sgpp::combigrid::quadrature(f, grid);
          for (size_t k = 0; k < m; k++) {
            const SourceFunc scalar = scalarFunc(k, 0.5);
            DimAdaptRefQuadGainIndicator scalarGain(scalar);
            const DimAdaptRefStatistics ss = grid.refine(scalarGain, nothing);
            BOOST_CHECK_SMALL(gain.getIntegral()[k] - scalarGain.getIntegral()[0], tolOf(q[k]));
            BOOST_CHECK_SMALL(gain.getIntegral()[k] - q[k], tolOf(q[k]));
            BOOST_CHECK_SMALL(vs.errorEstimate[k] - ss.errorEstimate[0], tolOf(q[k]));
            BOOST_CHECK_SMALL(vs.rootErrorContributions[k] - ss.rootErrorContributions[0],
                              tolOf(q[k]));
          }
        }
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(ranking_value_is_the_norm_of_the_error_contributions) {
  const VectorSourceFunc f(vectorCallable(0.1), 3);
  for (const VectorNorm& norm :
       {sgpp::combigrid::maxNorm(), sgpp::combigrid::sumNorm(), sgpp::combigrid::euclideanNorm(),
        sgpp::combigrid::weightedMaxNorm({1.0, 10.0, 100.0})}) {
    DimAdaptRefQuadGainIndicator gain(f);
    gain.setOutputNorm(norm);
    Recorder record(gain);
    SparseGrid grid = completeGrid(0, 3, CC_B1);
    grid.refine(record, budgetCriteria(3, 3000));
    BOOST_CHECK_GT(record.values.size(), 10U);
    for (const auto& [mi, value] : record.values) {
      BOOST_REQUIRE_EQUAL(record.errors.at(mi).size(), 3U);
      BOOST_CHECK_EQUAL(value, norm(record.errors.at(mi)));
    }
  }
}

BOOST_AUTO_TEST_CASE(a_unit_weight_vector_reproduces_the_scalar_run_of_that_output) {
  for (const size_t k : {0, 2}) {
    BOOST_TEST_CONTEXT("output " << k) {
      const VectorSourceFunc f(vectorCallable(), 3);
      DimAdaptRefQuadGainIndicator vectorGain(f);
      std::vector<double> weights(3, 0.0);
      weights[k] = 1.0;
      vectorGain.setOutputNorm(sgpp::combigrid::weightedMaxNorm(weights));
      DimAdaptRefCriteria vectorCriteria = budgetCriteria(4, 1000000);
      vectorCriteria.relTolerance = 1e-7;
      vectorCriteria.outputNorm = sgpp::combigrid::weightedMaxNorm(weights);
      SparseGrid vectorGrid = completeGrid(0, 4, CC_B1);
      const DimAdaptRefStatistics sv = vectorGrid.refine(vectorGain, vectorCriteria);

      const SourceFunc scalar = scalarFunc(k);
      DimAdaptRefQuadGainIndicator scalarGain(scalar);
      DimAdaptRefCriteria scalarCriteria = budgetCriteria(4, 1000000);
      scalarCriteria.relTolerance = 1e-7;
      SparseGrid scalarGrid = completeGrid(0, 4, CC_B1);
      const DimAdaptRefStatistics ss = scalarGrid.refine(scalarGain, scalarCriteria);

      BOOST_CHECK(sv.stopReason == DimAdaptRefStopReason::Tolerance);
      BOOST_CHECK(sequenceOf(vectorGrid) == sequenceOf(scalarGrid));
      BOOST_CHECK_EQUAL(sv.rounds, ss.rounds);
      BOOST_CHECK_SMALL(sv.errorEstimateNorm - ss.errorEstimateNorm, 1e-14);
      BOOST_CHECK_SMALL(vectorGain.getIntegral()[k] - scalarGain.getIntegral()[0],
                        tolOf(scalarGain.getIntegral()[0]));
    }
  }
}

BOOST_AUTO_TEST_CASE(tolerance_compares_the_norms_of_estimate_and_root) {
  // Outputs of magnitudes 1, 1e-2, 1e-4
  const VectorSourceFunc f(vectorCallable(1e-2), 3);
  const std::vector<std::pair<std::string, VectorNorm>> norms{
      {"max", sgpp::combigrid::maxNorm()},
      {"sum", sgpp::combigrid::sumNorm()},
      {"euclidean", sgpp::combigrid::euclideanNorm()},
      {"weighted", sgpp::combigrid::weightedMaxNorm({1.0, 1e2, 1e4})}};
  for (const auto& [name, norm] : norms) {
    for (const bool relative : {true, false}) {
      BOOST_TEST_CONTEXT(name << (relative ? " relative" : " absolute")) {
        DimAdaptRefQuadGainIndicator gain(f);
        DimAdaptRefCriteria criteria;
        criteria.maxTensorGrids = 5000;
        criteria.outputNorm = norm;
        (relative ? criteria.relTolerance : criteria.absTolerance) = 1e-6;
        SparseGrid grid = completeGrid(0, 3, CC_B1);
        const DimAdaptRefStatistics s = grid.refine(gain, criteria);

        BOOST_CHECK(s.stopReason == DimAdaptRefStopReason::Tolerance);
        BOOST_REQUIRE_EQUAL(s.errorEstimate.size(), 3U);
        BOOST_CHECK_EQUAL(s.errorEstimateNorm, norm(s.errorEstimate));
        BOOST_CHECK_EQUAL(s.rootErrorNorm, norm(s.rootErrorContributions));
        BOOST_CHECK_LE(s.errorEstimateNorm, 1e-6 * (relative ? s.rootErrorNorm : 1.0));
        if (name == "max" && !relative) {  // every output meets the absolute tolerance
          for (const double e : s.errorEstimate) BOOST_CHECK_LE(e, 1e-6);
        }
        if (name == "weighted") {  // every output relative to its magnitude
          for (size_t k = 0; k < 3; k++) {
            BOOST_CHECK_LE(s.errorEstimate[k] * std::pow(1e2, k),
                           1e-6 * (relative ? s.rootErrorNorm : 1.0));
          }
        }
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(scalar_statistics_norms_equal_the_single_values) {
  const SourceFunc func(smoothFunc);
  DimAdaptRefQuadGainIndicator gain(func);
  SparseGrid grid = completeGrid(0, 3, CC_B1);
  DimAdaptRefCriteria criteria = budgetCriteria(3, 5000);
  criteria.outputNorm = sgpp::combigrid::euclideanNorm();  // the identity for one output
  const DimAdaptRefStatistics s = grid.refine(gain, criteria);
  BOOST_CHECK_EQUAL(s.errorEstimateNorm, s.errorEstimate[0]);
  BOOST_CHECK_EQUAL(s.rootErrorNorm, s.rootErrorContributions[0]);
  // Without error contributions: 0
  DimAdaptRefTGPointCountIndicator cost;
  const DimAdaptRefStatistics c = grid.refine(cost, budgetCriteria(3, 100));
  BOOST_CHECK_EQUAL(c.errorEstimateNorm, 0.0);
  BOOST_CHECK_EQUAL(c.rootErrorNorm, 0.0);
}

BOOST_AUTO_TEST_CASE(vector_values_do_not_depend_on_the_thread_count) {
  std::vector<std::vector<std::pair<MI, int64_t>>> sequences;
  std::vector<std::vector<uint64_t>> results;
  for (const int nThreads : {1, 3, 16}) {
    const ThreadCount threads(nThreads);
    const VectorSourceFunc f(vectorCallable(0.3), 4);
    DimAdaptRefQuadGainIndicator gain(f);
    DimAdaptRefNewPointsIndicator cost;
    DimAdaptRefCompositeProductIndicator profit(gain, cost);
    SparseGrid grid = completeGrid(1, 4, CC_B1);
    DimAdaptRefCriteria criteria = budgetCriteria(4, 60000);
    criteria.maxBulk = 8;
    std::vector<uint64_t> result = digestOf(grid.refine(profit, criteria));
    for (const double v : gain.getIntegral()) result.push_back(std::bit_cast<uint64_t>(v));
    sequences.push_back(sequenceOf(grid));
    results.push_back(result);
  }
  for (size_t i = 1; i < sequences.size(); i++) {
    BOOST_CHECK(sequences[i] == sequences[0]);
    BOOST_CHECK(results[i] == results[0]);
  }
}

BOOST_AUTO_TEST_CASE(plain_vector_function_evaluates_each_tensor_grid_once) {
  auto count = std::make_shared<std::atomic<size_t>>(0);
  const VectorSourceFunc f(
      [count](const DataVector& x, std::span<double> out) {
        count->fetch_add(1, std::memory_order_relaxed);
        for (size_t k = 0; k < out.size(); k++) out[k] = outputK(x, k);
      },
      2);
  DimAdaptRefQuadGainIndicator gain(f);
  DimAdaptRefTGPointCountIndicator cost;
  DimAdaptRefCompositeProductIndicator profit(gain, cost);
  SparseGrid grid = completeGrid(2, 3, CC_B1);
  const std::set<MI> start = closureOf(grid);
  const DimAdaptRefStatistics first = grid.refine(profit, budgetCriteria(3, 2000));
  BOOST_CHECK_EQUAL(count->exchange(0), pointSum(grid, start) + first.requestedPoints);
  const DimAdaptRefStatistics second = grid.refine(profit, budgetCriteria(3, 4000));
  BOOST_CHECK_EQUAL(count->exchange(0), second.requestedPoints);
  BOOST_CHECK_GT(gain.memoryBytes(), closureOf(grid).size() * 2 * sizeof(double));
}

#ifdef SGPP_COMBIGRID_COMPILE_BOOST_POINT_VALUE_TABLE
BOOST_AUTO_TEST_CASE(cached_vector_function_quadrature_after_refine_needs_no_evaluation) {
  const ThreadCount threads(1);  // concurrent misses of one point may both evaluate it
  auto count = std::make_shared<std::atomic<size_t>>(0);
  const sgpp::combigrid::CachedVectorSourceFunc f(
      [count](const DataVector& x, std::span<double> out) {
        count->fetch_add(1, std::memory_order_relaxed);
        for (size_t k = 0; k < out.size(); k++) out[k] = outputK(x, k);
      },
      3);
  DimAdaptRefQuadGainIndicator gain(f);
  DimAdaptRefNewPointsIndicator cost;
  DimAdaptRefCompositeProductIndicator profit(gain, cost);
  SparseGrid grid = completeGrid(1, 3, CC_B1);
  for (const size_t budget : {1000, 3000}) {
    grid.refine(profit, budgetCriteria(3, budget));
    BOOST_CHECK_EQUAL(count->load(), distinctPointCount(grid));
  }
  const size_t before = count->load();
  const DataVector q = sgpp::combigrid::quadrature(f, grid);
  BOOST_CHECK_EQUAL(count->load(), before);
  for (size_t k = 0; k < 3; k++) BOOST_CHECK_SMALL(gain.getIntegral()[k] - q[k], tolOf(q[k]));
}
#endif

BOOST_AUTO_TEST_CASE(vector_function_exception_propagates_and_the_indicator_stays_usable) {
  for (const int nThreads : {1, 16}) {
    for (const LvlType startLvl : {5U, 0U}) {
      BOOST_TEST_CONTEXT(nThreads << " threads, start L" << startLvl) {
        const ThreadCount threads(nThreads);
        bool fail = true;
        const VectorSourceFunc f(
            [&fail](const DataVector& x, std::span<double> out) {
              if (fail && x[0] > 0.97) throw std::runtime_error("source function failure");
              for (size_t k = 0; k < out.size(); k++) out[k] = outputK(x, k);
            },
            2);
        DimAdaptRefQuadGainIndicator gain(f);
        DimAdaptRefNewPointsIndicator cost;
        DimAdaptRefCompositeProductIndicator profit(gain, cost);
        {
          SparseGrid grid = completeGrid(startLvl, 2, CC_B1);
          BOOST_CHECK_THROW(grid.refine(profit, budgetCriteria(2, 5000)), std::runtime_error);
          BOOST_CHECK(std::isnan(gain.getIntegral()[1]));
        }  // the grid may only be destroyed (SparseGrid::refine)

        fail = false;
        SparseGrid grid = completeGrid(startLvl, 2, CC_B1);
        grid.refine(profit, budgetCriteria(2, 5000));
        const DataVector q = sgpp::combigrid::quadrature(f, grid);
        for (size_t k = 0; k < 2; k++) BOOST_CHECK_SMALL(gain.getIntegral()[k] - q[k], tolOf(q[k]));
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(throwing_or_invalid_norms) {
  const VectorSourceFunc f(vectorCallable(), 2);
  // Ranking norm: invalid ones are rejected by the setter
  DimAdaptRefQuadGainIndicator gain(f);
  BOOST_CHECK_THROW(gain.setOutputNorm(VectorNorm()), std::invalid_argument);
  BOOST_CHECK_THROW(gain.setOutputNorm(sgpp::combigrid::weightedMaxNorm({1.0})),
                    std::invalid_argument);

  // Criteria norm: rejected before any change of the grid
  for (const VectorNorm& norm : {VectorNorm(), sgpp::combigrid::weightedMaxNorm({1.0, 1.0, 1.0})}) {
    SparseGrid grid = completeGrid(1, 2, CC_B1);
    const std::set<MI> before = closureOf(grid);
    DimAdaptRefCriteria criteria = budgetCriteria(2, 1000);
    criteria.outputNorm = norm;
    BOOST_CHECK_THROW(grid.refine(gain, criteria), std::invalid_argument);
    BOOST_CHECK(closureOf(grid) == before);
  }

  // A norm that throws or returns NaN during the call: the exception leaves refine, the indicator
  // stays usable
  bool fail = false;
  const VectorNorm flaky = [&fail](std::span<const double> e) {
    if (fail && e[0] < 1e-3) throw std::runtime_error("norm failure");
    return e[0];
  };
  const VectorNorm nanNorm = [&fail](std::span<const double> e) {
    return fail && e[0] < 1e-3 ? std::nan("") : e[0];
  };
  for (const bool inCriteria : {false, true}) {
    for (const VectorNorm* norm : {&flaky, &nanNorm}) {
      BOOST_TEST_CONTEXT((inCriteria ? "criteria" : "ranking")
                         << (norm == &flaky ? " throws" : " NaN")) {
        DimAdaptRefQuadGainIndicator g(f);
        DimAdaptRefCriteria criteria = budgetCriteria(2, 100000);
        criteria.relTolerance = 1e-8;
        if (inCriteria) {
          criteria.outputNorm = *norm;
        } else {
          g.setOutputNorm(*norm);
        }
        fail = true;
        {
          SparseGrid grid = completeGrid(0, 2, CC_B1);
          BOOST_CHECK_THROW(grid.refine(g, criteria), std::runtime_error);
        }
        fail = false;
        SparseGrid grid = completeGrid(0, 2, CC_B1);
        grid.refine(g, criteria);
        const DataVector q = sgpp::combigrid::quadrature(f, grid);
        BOOST_CHECK_SMALL(g.getIntegral()[0] - q[0], tolOf(q[0]));
      }
    }
  }
}

BOOST_AUTO_TEST_SUITE_END()
