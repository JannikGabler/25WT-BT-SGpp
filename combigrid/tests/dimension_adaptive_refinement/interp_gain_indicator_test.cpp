// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file interp_gain_indicator_test.cpp
 * @brief Boost.Test cases for @c DimAdaptRefInterpGainIndicator: its values are differences of
 * library interpolants (textbookInterpolate) at the points, for every node family, boundary offset
 * and domain; scalar and vector-valued functions, data across calls, both grid types, exceptions.
 */

#define BOOST_TEST_DYN_LINK
#include <boost/test/tools/context.hpp>
#include <boost/test/unit_test.hpp>

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <map>
#include <set>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/constants.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_composite_product_indicator.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_criteria.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_interp_gain_indicator.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_new_points_indicator.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_quad_gain_indicator.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_statistics.hpp>
#include <sgpp/combigrid/functions/growth_functions/linear_growth.hpp>
#include <sgpp/combigrid/functions/norms/default_norms.hpp>
#include <sgpp/combigrid/functions/source_functions/caching/cached_source_function.hpp>
#include <sgpp/combigrid/functions/source_functions/source_function.hpp>
#include <sgpp/combigrid/functions/source_functions/vector_source_function.hpp>
#include <sgpp/combigrid/grids/deltas_sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/operators/global_interpolation/global_interpolation.hpp>
#include <sgpp/combigrid/operators/textbook/textbook_global_interpolation.hpp>
#include <sgpp/combigrid/tools/data_vector/normalization.hpp>
#include <sgpp/combigrid/tools/defines/dependencies_defines.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/interp_gain_tools.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <stdexcept>
#include <string>
#include <vector>

#include "builtin_indicator_test_tools.hpp"
#include "dim_adapt_ref_test_tools.hpp"
#include "grid_refine_test_tools.hpp"

using namespace sgpp::combigrid;         // NOLINT(build/namespaces)
using namespace builtin_indicator_test;  // NOLINT(build/namespaces)
using dim_adapt_ref_test::bits;
using dim_adapt_ref_test::CC_B1;
using dim_adapt_ref_test::closureOf;
using dim_adapt_ref_test::freshGridOf;
using dim_adapt_ref_test::rootGrid;
using dim_adapt_ref_test::ThreadCount;
using dim_adapt_ref_test::toMIVec;
using sgpp::base::DataVector;

namespace {

using TestMI = dim_adapt_ref_test::MI;

constexpr LvlType NO_BOUNDARY = std::numeric_limits<LvlType>::max();

/// A grid configuration: the settings of the other indicator tests and the growth function.
struct Config {
  Settings settings;
  bool linearGrowth;
  std::string name(const size_t nDim) const {
    return describe(settings, nDim) + (linearGrowth ? " linear growth" : "");
  }
};

/// Every node family, boundary offsets 0 / 1 / 2 / none, unit and shifted domains, both growths.
std::vector<Config> allConfigs() {
  std::vector<Config> configs;
  for (const Settings& settings : allSettings()) {
    configs.push_back({settings, false});
    if (settings.unitDomain) configs.push_back({settings, true});
    if (settings.boundaryLvlOffset == 0) {
      configs.push_back({{settings.nodeFamily, NO_BOUNDARY, settings.unitDomain}, false});
    }
  }
  return configs;
}

void configureInstr(SGGenInstr& genInstr, const Config& config) {
  configure(genInstr, config.settings);
  if (config.linearGrowth) genInstr.setGrowthFunction(LinearGrowth());
}

/// The interpolant of @p func on the single tensor grid @p mi at @p point: the combination
/// technique on the closure of one multi-index is the interpolation on its tensor grid.
double tensorGridInterpolant(const std::function<double(const DataVector&)>& func, const TestMI& mi,
                             const DataVector& point, const Config& config) {
  MIVecSGGenInstr genInstr(toMIVec({mi}, mi.size()));
  configureInstr(genInstr, config);
  return textbookInterpolate(SourceFunc(func), point, SparseGrid(genInstr));
}

/// The alternating sum of the interpolants of @p func over the backward box of @p mi.
double increment(const std::function<double(const DataVector&)>& func, const TestMI& mi,
                 const DataVector& point, const Config& config) {
  double sum = 0.0;
  for (size_t mask = 0; mask < (size_t{1} << mi.size()); mask++) {
    TestMI lower = mi;
    bool inBox = true;
    for (size_t k = 0; k < mi.size(); k++) {
      if (((mask >> k) & 1) == 0) continue;
      inBox = inBox && mi[k] > 0;
      if (inBox) lower[k]--;
    }
    if (!inBox) continue;
    const double value = tensorGridInterpolant(func, lower, point, config);
    sum += std::popcount(mask) % 2 == 0 ? value : -value;
  }
  return sum;
}

/// Three points in the domain of @p settings (the last one near a corner).
std::vector<DataVector> somePoints(const size_t nDim, const Settings& settings) {
  const HyperCubeArea area(nDim, settings.unitDomain ? std::pair{0.0, 1.0} : std::pair{-0.5, 1.5});
  std::vector<DataVector> points;
  for (const double base : {0.31, 0.77, 0.02}) {
    DataVector unit(nDim);
    for (size_t k = 0; k < nDim; k++) unit[k] = base + 0.013 * static_cast<double>(k);
    points.push_back(tools::denormalizeDataVector(unit, area));
  }
  return points;
}

DimAdaptRefCriteria smallCriteria(const size_t maxTensorGrids, const LvlType maxLevel = 4) {
  DimAdaptRefCriteria criteria;
  criteria.maxBulk = 4;
  criteria.maxTensorGrids = maxTensorGrids;
  criteria.maxLevel = {maxLevel};
  return criteria;
}

/// Dominated by linear effects, symmetric about the center of the unit hypercube.
double centeredFunc(const DataVector& x) {
  double sum = 0.0;
  for (size_t k = 0; k < x.size(); k++) sum += (x[k] - 0.5) / static_cast<double>(k + 1);
  return std::exp(sum);
}

/// The largest interpolation error on @p grid at a few points.
double maxError(double (*func)(const DataVector&), const SparseGrid& grid) {
  double error = 0.0;
  for (const DataVector& point : tools::dim_adapt_ref::uniformUnitPoints(100, grid.nDim())) {
    DataVector other(point);
    for (double& x : other) x = 1.0 - x;  // Not the points of the indicator
    error = std::max(error, std::abs(interpolate(SourceFunc(func), other, grid) - func(other)));
  }
  return error;
}

}  // namespace

BOOST_AUTO_TEST_SUITE(dim_adapt_ref_interp_gain_indicator)

BOOST_AUTO_TEST_CASE(values_are_the_largest_increments_of_the_interpolant) {
  const SourceFunc func(smoothFunc);
  for (const Config& config : allConfigs()) {
    for (const size_t nDim : {1, 2, 3}) {
      BOOST_TEST_CONTEXT(config.name(nDim)) {
        CompleteSGGenInstr genInstr(0, nDim);
        configureInstr(genInstr, config);
        SparseGrid grid(genInstr);
        const std::vector<DataVector> points = somePoints(nDim, config.settings);
        DimAdaptRefInterpGainIndicator gain(func, points);
        Recorder record(gain);
        grid.refine(record, smallCriteria(nDim == 3 ? 6 : 8, nDim == 3 ? 2 : 3));
        BOOST_CHECK_GE(record.values.size(), nDim == 1 ? 4U : 6U);

        for (const auto& [mi, value] : record.values) {
          double expected = 0.0;
          for (const DataVector& point : points) {
            // On levels that are not nested: the increment of the interpolant on mi
            const bool nested = isNested(config.settings) && !config.linearGrowth;
            const auto interpolant = [&](const DataVector& x) {
              return tensorGridInterpolant(smoothFunc, mi, x, config);
            };
            const double delta = nested     ? increment(smoothFunc, mi, point, config)
                                 : nDim < 3 ? increment(interpolant, mi, point, config)
                                            : std::numeric_limits<double>::quiet_NaN();  // Too slow
            expected = std::max(expected, std::abs(delta));
            if (std::isnan(delta)) expected = delta;
          }
          if (!std::isnan(expected)) BOOST_CHECK_SMALL(value - expected, 1e-10);
          BOOST_CHECK(record.errors.at(mi) == std::vector<double>{value});
        }
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(built_in_points_are_fixed_and_lie_in_the_domain) {
  // The first outputs of SplitMix64 with seed 0
  const auto unit = tools::dim_adapt_ref::uniformUnitPoints(2, 2);
  const uint64_t outputs[] = {0xE220A8397B1DCDAFULL, 0x6E789E6AA1B965F4ULL, 0x06C45D188009454FULL,
                              0xF88BB8A8724C81ECULL};
  for (size_t i = 0; i < 4; i++) {
    BOOST_CHECK_EQUAL(unit[i / 2][i % 2], static_cast<double>(outputs[i] >> 11) * 0x1.0p-53);
  }

  // No points given = the built-in points given
  for (const bool unitDomain : {true, false}) {
    const Settings settings{ClenshawCurtisNodes(), 1, unitDomain};
    const HyperCubeArea area(3, unitDomain ? std::pair{0.0, 1.0} : std::pair{-0.5, 1.5});
    std::vector<DataVector> points;
    for (const DataVector& point : tools::dim_adapt_ref::uniformUnitPoints(
             constants::dim_adapt_ref::N_INTERP_GAIN_POINTS, 3)) {
      points.push_back(tools::denormalizeDataVector(point, area));
    }
    const SourceFunc func(smoothFunc);
    DimAdaptRefInterpGainIndicator builtIn(func), given(func, points);
    Recorder recordBuiltIn(builtIn), recordGiven(given);
    SparseGrid grid1 = completeGrid(0, 3, settings), grid2 = completeGrid(0, 3, settings);
    grid1.refine(recordBuiltIn, smallCriteria(30));
    grid2.refine(recordGiven, smallCriteria(30));
    BOOST_REQUIRE(closureOf(grid1) == closureOf(grid2));
    for (const auto& [mi, value] : recordBuiltIn.values) {
      BOOST_CHECK_SMALL(value - recordGiven.values.at(mi), 1e-13);
    }
  }
}

BOOST_AUTO_TEST_CASE(invalid_points_and_norms_throw) {
  const SourceFunc func(smoothFunc);
  const VectorSourceFunc vectorFunc([](const DataVector&, std::span<double> out) { out[0] = 1; },
                                    2);
  const double nan = std::numeric_limits<double>::quiet_NaN();
  const std::vector<DataVector> differentSizes{DataVector(2, 0.5), DataVector(3, 0.5)};
  const std::vector<DataVector> notFinite{DataVector(2, nan)};
  BOOST_CHECK_THROW(DimAdaptRefInterpGainIndicator(func, differentSizes), std::invalid_argument);
  BOOST_CHECK_THROW(DimAdaptRefInterpGainIndicator(func, notFinite), std::invalid_argument);
  BOOST_CHECK_THROW(DimAdaptRefInterpGainIndicator(vectorFunc, notFinite), std::invalid_argument);

  // Points of another dimensionality: the first refinement throws, the indicator stays usable
  DimAdaptRefInterpGainIndicator gain(func, {DataVector(2, 0.4)});
  {
    SparseGrid grid3 = completeGrid(0, 3, CC_B1);
    BOOST_CHECK_THROW(grid3.refine(gain, smallCriteria(5)), std::invalid_argument);
  }
  SparseGrid grid2 = completeGrid(0, 2, CC_B1);
  BOOST_CHECK_GT(grid2.refine(gain, smallCriteria(5)).addedTensorGrids, 0U);

  DimAdaptRefInterpGainIndicator vectorGain(vectorFunc);
  BOOST_CHECK_THROW(vectorGain.setOutputNorm(VectorNorm()), std::invalid_argument);
  BOOST_CHECK_THROW(vectorGain.setOutputNorm(weightedMaxNorm({1.0})), std::invalid_argument);
  vectorGain.setOutputNorm(weightedMaxNorm({1.0, 2.0}));
}

BOOST_AUTO_TEST_CASE(refinement_resolves_effects_the_quadrature_does_not_see) {
  const SourceFunc func(centeredFunc);
  DimAdaptRefInterpGainIndicator interp(func);
  DimAdaptRefQuadGainIndicator quad(func);
  DimAdaptRefCriteria criteria;
  criteria.maxBulk = 16;
  criteria.relTolerance = 1e-5;
  criteria.maxEvaluations = 200000;
  SparseGrid byInterp = completeGrid(0, 5, CC_B1), byQuad = completeGrid(0, 5, CC_B1);
  const DimAdaptRefStatistics stats = byInterp.refine(interp, criteria);
  byQuad.refine(quad, criteria);

  // f(root) = 1: the estimate is an upper bound of the true error here
  BOOST_CHECK(stats.stopReason == DimAdaptRefStopReason::Tolerance);
  BOOST_CHECK_CLOSE_FRACTION(stats.rootErrorContributions[0], 1.0, 1e-14);
  BOOST_CHECK_LE(maxError(centeredFunc, byInterp), 1e-5);
  BOOST_CHECK_GT(maxError(centeredFunc, byQuad), 1e-4);
}

BOOST_AUTO_TEST_CASE(vector_outputs_equal_the_scalar_runs) {
  const size_t nDim = 3, m = 3;
  const auto output = [](const DataVector& x, const size_t k) {
    return smoothFunc(x) * std::cos((1.0 + static_cast<double>(k)) * x[k]);
  };
  const VectorSourceFunc vectorFunc(
      [&](const DataVector& x, std::span<double> out) {
        for (size_t k = 0; k < out.size(); k++) out[k] = output(x, k);
      },
      m);

  for (const Settings& settings : {CC_B1, Settings{FirstTypeChebyshevNodes(), 0, false}}) {
    for (size_t k = 0; k < m; k++) {
      const SourceFunc scalarFunc([&](const DataVector& x) { return output(x, k); });
      DimAdaptRefInterpGainIndicator scalar(scalarFunc), vector(vectorFunc);
      BOOST_CHECK_EQUAL(vector.nErrorContributions(), m);
      std::vector<double> weights(m, 0.0);
      weights[k] = 1.0;
      vector.setOutputNorm(weightedMaxNorm(weights));  // Ranks by output k only
      Recorder recordScalar(scalar), recordVector(vector);
      SparseGrid grid1 = completeGrid(1, nDim, settings), grid2 = completeGrid(1, nDim, settings);
      grid1.refine(recordScalar, smallCriteria(25));
      grid2.refine(recordVector, smallCriteria(25));
      BOOST_CHECK(closureOf(grid1) == closureOf(grid2));
      for (const auto& [mi, value] : recordScalar.values) {
        BOOST_CHECK_SMALL(recordVector.errors.at(mi)[k] - value, 1e-13);
        BOOST_CHECK_EQUAL(recordVector.errors.at(mi)[k], recordVector.values.at(mi));
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(both_grid_types_refine_to_the_same_set) {
  const SourceFunc func(smoothFunc);
  for (const Settings& settings : allSettings()) {
    if (!isNested(settings)) continue;
    BOOST_TEST_CONTEXT(describe(settings, 3)) {
      DimAdaptRefInterpGainIndicator gain1(func), gain2(func);
      SparseGrid sg = rootGrid<SparseGrid>(3, settings);
      DeltasSparseGrid dsg = rootGrid<DeltasSparseGrid>(3, settings);
      for (int call = 0; call < 2; call++) {
        const DimAdaptRefStatistics s1 = sg.refine(gain1, smallCriteria(20));
        const DimAdaptRefStatistics s2 = dsg.refine(gain2, smallCriteria(20));
        BOOST_CHECK(closureOf(sg) == closureOf(dsg));
        BOOST_CHECK_EQUAL(bits(s1.errorEstimate[0]), bits(s2.errorEstimate[0]));
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(data_is_kept_across_calls_and_dropped_with_other_core_attributes) {
  SparseGrid grid = completeGrid(2, 3, CC_B1);
  const CountingFunc counter;
  const SourceFunc func(counter.callable());
  DimAdaptRefInterpGainIndicator gain(func);
  DimAdaptRefNewPointsIndicator cost;
  DimAdaptRefCompositeProductIndicator profit(gain, cost);

  // First call: only the active multi-indices of the start grid (|l|_1 = 2) and the root
  size_t startPoints = pointCount(grid, TestMI(3, 0));
  for (const TestMI& mi : closureOf(grid)) {
    if (mi[0] + mi[1] + mi[2] == 2) startPoints += pointCount(grid, mi);
  }
  const DimAdaptRefStatistics first = grid.refine(profit, smallCriteria(20));
  BOOST_CHECK_EQUAL(counter.take(), startPoints + first.requestedPoints);

  // Second call: only the added multi-indices; with nothing to add: no evaluation
  const DimAdaptRefStatistics second = grid.refine(gain, smallCriteria(20));
  BOOST_CHECK_GT(second.addedTensorGrids, 0U);
  BOOST_CHECK_EQUAL(counter.take(), second.requestedPoints);
  const size_t memory = gain.memoryBytes();
  grid.refine(gain, smallCriteria(0));
  BOOST_CHECK_EQUAL(counter.take(), 0U);
  BOOST_CHECK_EQUAL(gain.memoryBytes(), memory);

  // Other core attributes (here also another domain and dimensionality): like a new indicator
  const Settings other{EquidistantNodes(), 0, false};
  SparseGrid grid1 = completeGrid(0, 2, other), grid2 = completeGrid(0, 2, other);
  DimAdaptRefInterpGainIndicator fresh(func);
  const DimAdaptRefStatistics s1 = grid1.refine(gain, smallCriteria(15));
  const DimAdaptRefStatistics s2 = grid2.refine(fresh, smallCriteria(15));
  BOOST_CHECK(s1.indicatorReset);
  BOOST_CHECK(closureOf(grid1) == closureOf(grid2));
  BOOST_CHECK_EQUAL(bits(s1.errorEstimate[0]), bits(s2.errorEstimate[0]));

  // A copy is independent
  DimAdaptRefInterpGainIndicator copy = gain;
  SparseGrid grid3 = freshGridOf(grid1, other);
  const DimAdaptRefStatistics s3 = grid1.refine(gain, smallCriteria(15));
  const DimAdaptRefStatistics s4 = grid3.refine(copy, smallCriteria(15));
  BOOST_CHECK(closureOf(grid1) == closureOf(grid3));
  BOOST_CHECK_EQUAL(bits(s3.errorEstimate[0]), bits(s4.errorEstimate[0]));
}

#ifdef SGPP_COMBIGRID_COMPILE_BOOST_POINT_VALUE_TABLE
BOOST_AUTO_TEST_CASE(cached_function_evaluates_every_point_once) {
  const ThreadCount threads(1);  // Concurrent misses of one point may both evaluate it
  for (const Settings& settings : allSettings()) {
    BOOST_TEST_CONTEXT(describe(settings, 3)) {
      SparseGrid grid = completeGrid(0, 3, settings);
      const CountingFunc counter;
      const CachedSourceFunc func(counter.callable());
      DimAdaptRefInterpGainIndicator gain(func);
      for (int call = 0; call < 2; call++) {
        grid.refine(gain, smallCriteria(15));
        BOOST_CHECK_EQUAL(counter.count->load(), distinctPointCount(grid));
      }
      interpolate(func, somePoints(3, settings)[0], grid);  // Every point is in the cache
      BOOST_CHECK_EQUAL(counter.count->load(), distinctPointCount(grid));
    }
  }
}
#endif

BOOST_AUTO_TEST_CASE(values_do_not_depend_on_the_thread_count) {
  // d = 1 up to level 9 (1025 nodes): the weights of long lines are computed in parallel
  const SourceFunc func(smoothFunc);
  for (const Settings& settings : {CC_B1, Settings{FirstTypeChebyshevNodes(), 1, false}}) {
    for (const size_t nDim : {1, 4}) {
      std::vector<std::map<TestMI, double>> values;
      std::vector<std::set<TestMI>> sets;
      for (const int nThreads : {1, 3, 16}) {
        const ThreadCount threads(nThreads);
        SparseGrid grid = completeGrid(1, nDim, settings);
        DimAdaptRefInterpGainIndicator gain(func);
        Recorder record(gain);
        grid.refine(record, smallCriteria(60, nDim == 1 ? 9 : 5));
        values.push_back(record.values);
        sets.push_back(closureOf(grid));
      }
      BOOST_CHECK(sets[1] == sets[0] && sets[2] == sets[0]);
      BOOST_CHECK(values[1] == values[0] && values[2] == values[0]);  // Bitwise (no NaN, no -0)
      if (nDim == 1) BOOST_CHECK_EQUAL(sets[0].size(), 10U);
    }
  }
}

BOOST_AUTO_TEST_CASE(long_lines_have_the_increments_of_the_interpolants) {
  // Level 9 (1025 nodes) on both sides of the parallel gate; a kink, so that it still matters
  const auto kink = [](const DataVector& x) { return std::abs(x[0] - 0.3); };
  const SourceFunc func(kink);
  for (const NodeFamily& family :
       {NodeFamily(ClenshawCurtisNodes()), NodeFamily(FirstTypeChebyshevNodes())}) {
    const Config config{{family, 1, true}, false};
    const std::vector<DataVector> points = somePoints(1, config.settings);
    SparseGrid grid = completeGrid(0, 1, config.settings);
    DimAdaptRefInterpGainIndicator gain(func, points);
    Recorder record(gain);
    grid.refine(record, smallCriteria(20, 9));
    for (const LvlType lvl : {3U, 8U, 9U}) {
      // The products of the textbook interpolation underflow for lines of this length
      const SparseGrid fine = completeGrid(lvl, 1, config.settings);
      const SparseGrid coarse = completeGrid(lvl - 1, 1, config.settings);
      const SourceFunc interpolant([&](const DataVector& x) {
        return isNested(config.settings) ? kink(x) : interpolate(func, x, fine);
      });
      double expected = 0.0;
      for (const DataVector& point : points) {
        const double delta =
            interpolate(func, point, fine) - interpolate(interpolant, point, coarse);
        expected = std::max(expected, std::abs(delta));
      }
      BOOST_CHECK_GT(expected, 1e-6);
      BOOST_CHECK_SMALL(record.values.at({lvl}) - expected, 1e-12);
    }
  }
}

BOOST_AUTO_TEST_CASE(composite_ranks_by_gain_per_new_point) {
  const SourceFunc func(smoothFunc);
  DimAdaptRefInterpGainIndicator gain(func), alone(func);
  DimAdaptRefNewPointsIndicator cost;
  DimAdaptRefCompositeProductIndicator profit(gain, cost);
  SparseGrid grid = completeGrid(0, 3, CC_B1);
  Recorder record(profit), recordAlone(alone);
  grid.refine(record, smallCriteria(25));
  grid.refine(recordAlone, smallCriteria(0));
  for (const auto& [mi, value] : recordAlone.values) {
    BOOST_CHECK_EQUAL(record.values.at(mi),
                      value * (1.0 / static_cast<double>(newPointCount(grid, mi))));
    BOOST_CHECK(record.errors.at(mi) == std::vector<double>{value});
  }
}

BOOST_AUTO_TEST_CASE(exceptions_and_nan_leave_the_indicator_usable) {
  for (const int nThreads : {1, 16}) {
    for (const bool returnsNaN : {true, false}) {
      BOOST_TEST_CONTEXT(nThreads << " threads, NaN " << returnsNaN) {
        const ThreadCount threads(nThreads);
        bool fail = true;
        const SourceFunc func([&](const DataVector& x) {
          if (fail && x[0] > 0.97) {
            if (returnsNaN) return std::numeric_limits<double>::quiet_NaN();
            throw std::runtime_error("source function failure");
          }
          return smoothFunc(x);
        });
        DimAdaptRefInterpGainIndicator gain(func), fresh(func);
        {
          SparseGrid grid = completeGrid(0, 2, CC_B1);
          BOOST_CHECK_THROW(grid.refine(gain, smallCriteria(15)), std::runtime_error);
        }  // The grid may only be destroyed (SparseGrid::refine)

        fail = false;
        SparseGrid grid1 = completeGrid(0, 2, CC_B1), grid2 = completeGrid(0, 2, CC_B1);
        const DimAdaptRefStatistics s1 = grid1.refine(gain, smallCriteria(15));
        const DimAdaptRefStatistics s2 = grid2.refine(fresh, smallCriteria(15));
        BOOST_CHECK(closureOf(grid1) == closureOf(grid2));
        BOOST_CHECK_EQUAL(bits(s1.errorEstimate[0]), bits(s2.errorEstimate[0]));
      }
    }
  }
}

BOOST_AUTO_TEST_SUITE_END()
