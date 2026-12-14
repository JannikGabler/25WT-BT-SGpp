// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#define BOOST_TEST_DYN_LINK
#include <boost/test/tools/context.hpp>
#include <boost/test/unit_test.hpp>

#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <set>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_composite_product_indicator.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_criteria.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_new_points_indicator.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_quad_gain_indicator.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_statistics.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_stop_reason.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_tg_point_count_indicator.hpp>
#include <sgpp/combigrid/functions/source_functions/caching/cached_source_function.hpp>
#include <sgpp/combigrid/functions/source_functions/source_function.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature.hpp>
#include <sgpp/combigrid/tools/defines/dependencies_defines.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <stdexcept>
#include <tuple>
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
using namespace builtin_indicator_test;  // NOLINT(build/namespaces)
using dim_adapt_ref_test::closureOf;
using dim_adapt_ref_test::SyntheticIndicator;
using dim_adapt_ref_test::ThreadCount;

namespace {

const Settings CC_B1{sgpp::combigrid::getClenshawCurtisNodes(), 1, true};

/// Small criteria with an explicit maxBulk (d = 1 bounded by maxLevel).
DimAdaptRefCriteria smallCriteria(const size_t nDim, const size_t maxEvaluations) {
  DimAdaptRefCriteria criteria;
  criteria.maxBulk = 4;
  criteria.maxEvaluations = maxEvaluations;
  if (nDim == 1) criteria.maxLevel = {6};
  return criteria;
}

/// The multi-indices of @p after that are not in @p before.
std::set<MI> added(const std::set<MI>& before, const std::set<MI>& after) {
  std::set<MI> result;
  for (const MI& mi : after) {
    if (before.count(mi) == 0) result.insert(mi);
  }
  return result;
}

}  // namespace

BOOST_AUTO_TEST_SUITE(dim_adapt_ref_builtin_indicators)

BOOST_AUTO_TEST_CASE(quad_gain_integral_equals_the_quadrature_of_the_refined_grid) {
  const SourceFunc func(smoothFunc);
  for (const Settings& settings : allSettings()) {
    for (const size_t nDim : {1, 2, 3}) {
      for (const LvlType startLvl : {0U, 2U}) {
        for (int kind = 0; kind < 3; kind++) {
          BOOST_TEST_CONTEXT(describe(settings, nDim)
                             << " start L" << startLvl << " kind " << kind) {
            SparseGrid grid = completeGrid(startLvl, nDim, settings);
            DimAdaptRefQuadGainIndicator gain(func);
            DimAdaptRefNewPointsIndicator newPoints;
            DimAdaptRefTGPointCountIndicator tgPoints;
            DimAdaptRefCompositeProductIndicator byNew(gain, newPoints), byAll(gain, tgPoints);
            DimAdaptRefIndicator& indicator = kind == 0   ? static_cast<DimAdaptRefIndicator&>(gain)
                                              : kind == 1 ? byNew
                                                          : byAll;
            BOOST_CHECK(std::isnan(gain.getIntegral()[0]));

            for (const size_t budget : {600, 3000}) {
              grid.refine(indicator, smallCriteria(nDim, budget));
              checkIntegral(gain, grid, settings);
            }
          }
        }
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(tolerance_stops_on_the_quadrature_increments) {
  // smoothFunc on the unit cube: prod_k (1 + w_k ((exp(0.7) - 1) / 0.7 - 0.1)), w_k = (k + 1)^-2
  for (const size_t nDim : {2, 4}) {
    double exact = 1.0;
    for (size_t k = 0; k < nDim; k++) {
      exact *= 1.0 + ((std::exp(0.7) - 1.0) / 0.7 - 0.1) / static_cast<double>((k + 1) * (k + 1));
    }
    SparseGrid grid = completeGrid(0, nDim, CC_B1);
    const SourceFunc func(smoothFunc);
    DimAdaptRefQuadGainIndicator gain(func);
    DimAdaptRefNewPointsIndicator cost;
    DimAdaptRefCompositeProductIndicator profit(gain, cost);
    DimAdaptRefCriteria criteria;
    criteria.relTolerance = 1e-10;
    criteria.maxTensorGrids = 5000;
    const DimAdaptRefStatistics stats = grid.refine(profit, criteria);

    BOOST_CHECK(stats.stopReason == DimAdaptRefStopReason::Tolerance);
    BOOST_REQUIRE_EQUAL(stats.errorEstimate.size(), 1U);
    BOOST_CHECK_LE(stats.errorEstimate[0], 1e-10 * stats.rootErrorContributions[0]);
    BOOST_CHECK_CLOSE_FRACTION(stats.rootErrorContributions[0],
                               std::abs(smoothFunc(DataVector(nDim, 0.5))), 1e-14);
    BOOST_CHECK_SMALL(gain.getIntegral()[0] - exact, 1e-8);
    checkIntegral(gain, grid, CC_B1);
  }
}

BOOST_AUTO_TEST_CASE(plain_function_evaluates_each_tensor_grid_once_per_indicator) {
  for (const LvlType startLvl : {0U, 3U}) {
    BOOST_TEST_CONTEXT("start L" << startLvl) {
      SparseGrid grid = completeGrid(startLvl, 3, CC_B1);
      const CountingFunc counter;
      const SourceFunc func(counter.callable());
      DimAdaptRefQuadGainIndicator gain(func);
      DimAdaptRefTGPointCountIndicator cost;
      DimAdaptRefCompositeProductIndicator profit(gain, cost);

      // First call: the whole closure of the start grid, then every added multi-index once
      const std::set<MI> start = closureOf(grid);
      const DimAdaptRefStatistics first = grid.refine(profit, smallCriteria(3, 2000));
      BOOST_CHECK_EQUAL(counter.take(), pointSum(grid, start) + first.requestedPoints);

      // Second call: only the added multi-indices (the active ones are known)
      const DimAdaptRefStatistics second = grid.refine(profit, smallCriteria(3, 4000));
      BOOST_CHECK_GT(second.addedTensorGrids, 0U);
      BOOST_CHECK_EQUAL(counter.take(), second.requestedPoints);
      checkIntegral(gain, grid, CC_B1);

      // Nothing to add: no evaluation at all
      DimAdaptRefCriteria none = smallCriteria(3, 0);
      grid.refine(profit, none);
      BOOST_CHECK_EQUAL(counter.take(), 0U);
      checkIntegral(gain, grid, CC_B1);
    }
  }
}

BOOST_AUTO_TEST_CASE(indicator_data_is_reused_after_an_indicator_change) {
  SparseGrid grid = completeGrid(1, 3, CC_B1);
  const CountingFunc counter;
  const SourceFunc func(counter.callable());
  DimAdaptRefQuadGainIndicator gain1(func), gain2(func);
  DimAdaptRefNewPointsIndicator cost;
  DimAdaptRefCompositeProductIndicator profit1(gain1, cost);

  const std::set<MI> start = closureOf(grid);
  const DimAdaptRefStatistics s1 = grid.refine(profit1, smallCriteria(3, 1500));
  BOOST_CHECK_EQUAL(counter.take(), pointSum(grid, start) + s1.requestedPoints);
  const std::set<MI> afterFirst = closureOf(grid);

  // A new indicator computes the whole closure
  const DimAdaptRefStatistics s2 = grid.refine(gain2, smallCriteria(3, 1500));
  BOOST_CHECK_EQUAL(counter.take(), pointSum(grid, afterFirst) + s2.requestedPoints);
  checkIntegral(gain2, grid, CC_B1);
  const std::set<MI> afterSecond = closureOf(grid);

  // The first one again: only what the second one added, and its own new multi-indices
  const DimAdaptRefStatistics s3 = grid.refine(profit1, smallCriteria(3, 1500));
  BOOST_CHECK_EQUAL(counter.take(),
                    pointSum(grid, added(afterFirst, afterSecond)) + s3.requestedPoints);
  checkIntegral(gain1, grid, CC_B1);
  BOOST_CHECK_GT(gain1.memoryBytes(), 0U);

  // Other core attributes: the data is dropped
  SparseGrid other = completeGrid(1, 3, {sgpp::combigrid::getEquidistantNodes(), 1, true});
  const DimAdaptRefStatistics s4 = other.refine(profit1, smallCriteria(3, 1500));
  BOOST_CHECK(s4.indicatorReset);
  checkIntegral(gain1, other, {sgpp::combigrid::getEquidistantNodes(), 1, true});
}

#ifdef SGPP_COMBIGRID_COMPILE_BOOST_POINT_VALUE_TABLE
BOOST_AUTO_TEST_CASE(cached_function_evaluates_every_point_once) {
  const ThreadCount threads(1);  // concurrent misses of one point may both evaluate it
  for (const Settings& settings : allSettings()) {
    if (settings.boundaryLvlOffset == 2) continue;
    BOOST_TEST_CONTEXT(describe(settings, 3)) {
      SparseGrid grid = completeGrid(1, 3, settings);
      const CountingFunc counter;
      const sgpp::combigrid::CachedSourceFunc func(counter.callable());
      DimAdaptRefQuadGainIndicator gain(func);
      DimAdaptRefNewPointsIndicator cost;
      DimAdaptRefCompositeProductIndicator profit(gain, cost);

      for (const size_t budget : {1000, 3000}) {
        grid.refine(profit, smallCriteria(3, budget));
        BOOST_CHECK_EQUAL(func.statistics().inserts, distinctPointCount(grid));
        BOOST_CHECK_EQUAL(counter.count->load(), distinctPointCount(grid));
        checkIntegral(gain, grid, settings);
      }
      sgpp::combigrid::quadrature(func, grid);  // every point is in the cache
      BOOST_CHECK_EQUAL(counter.count->load(), distinctPointCount(grid));
    }
  }
}
#endif

BOOST_AUTO_TEST_CASE(cost_indicators_alone_refine_the_cheapest_first) {
  // Costs do not decrease towards finer levels (CC, boundary offset 1), so a sequential
  // cheapest-first refinement refines in order of non-decreasing cost
  DimAdaptRefNewPointsIndicator newPoints;
  DimAdaptRefTGPointCountIndicator tgPoints;
  for (DimAdaptRefIndicator* cost : {static_cast<DimAdaptRefIndicator*>(&newPoints),
                                     static_cast<DimAdaptRefIndicator*>(&tgPoints)}) {
    SparseGrid grid = completeGrid(0, 3, CC_B1);
    Recorder record(*cost);
    DimAdaptRefCriteria criteria;
    criteria.bulkThreshold = 1.0;
    criteria.maxBulk = 1;
    criteria.maxTensorGrids = 30;
    const DimAdaptRefStatistics stats = grid.refine(record, criteria);
    BOOST_CHECK(stats.errorEstimate.empty());
    BOOST_REQUIRE_GT(record.markedValues.size(), 5U);
    BOOST_CHECK_EQUAL(record.markedValues.front(), 1.0);  // the root: one point
    for (size_t i = 1; i < record.markedValues.size(); i++) {
      BOOST_CHECK_LE(record.markedValues[i], record.markedValues[i - 1]);  // 1 / cost
    }
  }
}

BOOST_AUTO_TEST_CASE(new_points_counts_the_points_no_coarser_tensor_grid_has) {
  for (const Settings& settings : allSettings()) {
    for (const size_t nDim : {1, 2, 3}) {
      BOOST_TEST_CONTEXT(describe(settings, nDim)) {
        SparseGrid grid = completeGrid(nDim == 1 ? 4 : 2, nDim, settings);
        DimAdaptRefNewPointsIndicator newPoints;
        DimAdaptRefTGPointCountIndicator tgPoints;
        Recorder recordNew(newPoints), recordAll(tgPoints);
        DimAdaptRefCriteria criteria = smallCriteria(nDim, 2500);
        criteria.maxLevel = {5};
        grid.refine(recordNew, criteria);
        grid.refine(recordAll, criteria);

        BOOST_CHECK_GT(recordNew.values.size(), 2U);
        for (const auto& [mi, value] : recordNew.values) {
          BOOST_CHECK_EQUAL(value, 1.0 / static_cast<double>(newPointCount(grid, mi)));
          if (isNested(settings)) {  // = prod_k (n(l_k) - n(l_k - 1))
            double product = 1.0;
            for (size_t k = 0; k < nDim; k++) {
              const size_t below = mi[k] == 0 ? 0 : grid.getDomainNodes(k, mi[k] - 1).size();
              product *= static_cast<double>(grid.getDomainNodes(k, mi[k]).size() - below);
            }
            BOOST_CHECK_EQUAL(value, 1.0 / product);
          }
        }
        for (const auto& [mi, value] : recordAll.values) {
          BOOST_CHECK_EQUAL(value, 1.0 / static_cast<double>(pointCount(grid, mi)));
        }
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(composite_product_multiplies_and_forwards_every_hook) {
  // Hooks and error contributions: a synthetic gain with two outputs, a synthetic second one
  SyntheticIndicator gain(2), cost(1);
  DimAdaptRefCompositeProductIndicator product(gain, cost);
  BOOST_CHECK_EQUAL(product.nErrorContributions(), 2U);
  SparseGrid grid = completeGrid(0, 3, CC_B1);
  DimAdaptRefCriteria criteria;
  criteria.maxBulk = 3;
  criteria.maxTensorGrids = 20;
  const DimAdaptRefStatistics stats = grid.refine(product, criteria);
  const MI rootMI(3, 0);
  const LvlMIView root = dim_adapt_ref_test::viewOf(rootMI);
  BOOST_CHECK(stats.rootErrorContributions ==
              (std::vector<double>{dim_adapt_ref_test::errorOf(root, 0),
                                   dim_adapt_ref_test::errorOf(root, 1)}));
  for (const SyntheticIndicator* indicator : {&gain, &cost}) {
    BOOST_CHECK_EQUAL(indicator->nBegin, 1U);
    BOOST_CHECK_EQUAL(indicator->nEnd, 1U);
    BOOST_CHECK_GT(indicator->nMarkedOld, 0U);
    BOOST_CHECK_EQUAL(indicator->nComputed, closureOf(grid).size());
  }
  BOOST_CHECK(product.memoryBytes() >= gain.memoryBytes() + cost.memoryBytes());

  // Other core attributes: both indicators drop their data
  SparseGrid other = completeGrid(0, 3, {sgpp::combigrid::getEquidistantNodes(), 1, true});
  other.refine(product, criteria);
  BOOST_CHECK_EQUAL(gain.nClears, cost.nClears);
  BOOST_CHECK_GE(gain.nClears, 1U);

  // Ranking values: gain times 1 / (TG points)
  SyntheticIndicator gain2(1);
  DimAdaptRefTGPointCountIndicator tgPoints;
  DimAdaptRefCompositeProductIndicator byPoints(gain2, tgPoints);
  Recorder record(byPoints);
  SparseGrid grid2 = completeGrid(0, 3, CC_B1);
  grid2.refine(record, criteria);
  for (const auto& [mi, value] : record.values) {
    BOOST_CHECK_EQUAL(value, dim_adapt_ref_test::rankingOf(dim_adapt_ref_test::viewOf(mi)) *
                                 (1.0 / static_cast<double>(pointCount(grid2, mi))));
  }

  // Infinite and zero factors: positive * inf = inf, 0 * inf = 0
  const double inf = std::numeric_limits<double>::infinity();
  for (const auto& [first, second, expected] :
       {std::tuple{0.5, inf, inf}, std::tuple{0.0, inf, 0.0}, std::tuple{inf, 0.0, 0.0}}) {
    ConstantValue a(first), b(second);
    DimAdaptRefCompositeProductIndicator constants(a, b);
    Recorder recordConstants(constants);
    SparseGrid grid3 = completeGrid(0, 2, CC_B1);
    grid3.refine(recordConstants, criteria);
    BOOST_CHECK_GT(recordConstants.values.size(), 1U);
    for (const auto& [mi, value] : recordConstants.values) BOOST_CHECK_EQUAL(value, expected);
  }
}

BOOST_AUTO_TEST_CASE(values_do_not_depend_on_the_thread_count) {
  std::vector<std::set<MI>> sets;
  std::vector<uint64_t> integrals, estimates;
  for (const int nThreads : {1, 3, 16}) {
    const ThreadCount threads(nThreads);
    SparseGrid grid = completeGrid(1, 4, CC_B1);
    const SourceFunc func(smoothFunc);
    DimAdaptRefQuadGainIndicator gain(func);
    DimAdaptRefNewPointsIndicator cost;
    DimAdaptRefCompositeProductIndicator profit(gain, cost);
    DimAdaptRefCriteria criteria = smallCriteria(4, 60000);
    criteria.maxBulk = 8;
    const DimAdaptRefStatistics stats = grid.refine(profit, criteria);
    sets.push_back(closureOf(grid));
    integrals.push_back(std::bit_cast<uint64_t>(gain.getIntegral()[0]));
    estimates.push_back(std::bit_cast<uint64_t>(stats.errorEstimate[0]));
  }
  for (size_t i = 1; i < sets.size(); i++) {
    BOOST_CHECK(sets[i] == sets[0]);
    BOOST_CHECK_EQUAL(integrals[i], integrals[0]);
    BOOST_CHECK_EQUAL(estimates[i], estimates[0]);
  }
}

BOOST_AUTO_TEST_CASE(source_function_exception_propagates_and_the_indicator_stays_usable) {
  // The failing point (x_0 = 1) is in the start grid (first call: whole closure, in parallel at
  // 16 threads) or appears in the first round (root start)
  for (const int nThreads : {1, 16}) {
    for (const LvlType startLvl : {5U, 0U}) {
      BOOST_TEST_CONTEXT(nThreads << " threads, start L" << startLvl) {
        const ThreadCount threads(nThreads);
        bool fail = true;
        const SourceFunc func([&fail](const DataVector& x) {
          if (fail && x[0] > 0.97) throw std::runtime_error("source function failure");
          return smoothFunc(x);
        });
        DimAdaptRefQuadGainIndicator gain(func);
        DimAdaptRefNewPointsIndicator cost;
        DimAdaptRefCompositeProductIndicator profit(gain, cost);
        {
          SparseGrid grid = completeGrid(startLvl, 2, CC_B1);
          BOOST_CHECK_THROW(grid.refine(profit, smallCriteria(2, 5000)), std::runtime_error);
          BOOST_CHECK(std::isnan(gain.getIntegral()[0]));
        }  // the grid may only be destroyed (SparseGrid::refine)

        fail = false;
        SparseGrid grid = completeGrid(startLvl, 2, CC_B1);
        grid.refine(profit, smallCriteria(2, 5000));
        checkIntegral(gain, grid, CC_B1);
      }
    }
  }
}

BOOST_AUTO_TEST_SUITE_END()
