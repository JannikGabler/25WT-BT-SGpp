// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file root_zero_refinement_test.cpp
 * @brief Boost.Test cases for the tolerances of the dimension-adaptive refinement if the function
 * is 0 (or only round-off) at the grid point of the root multi-index: comparison with the naive
 * reference, accuracy with every built-in gain on both grid types for scalar and vector-valued
 * functions, the absolute tolerance on a root grid, larger start grids, repeated calls, budgets
 * below the root's candidates, functions that are 0 or constant and the documented limit.
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/tools/context.hpp>
#include <boost/test/unit_test.hpp>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <functional>
#include <limits>
#include <memory>
#include <set>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_composite_product_indicator.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_criteria.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_indicator.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_interp_gain_indicator.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_new_points_indicator.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_quad_gain_indicator.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_statistics.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_stop_reason.hpp>
#include <sgpp/combigrid/functions/norms/default_norms.hpp>
#include <sgpp/combigrid/functions/source_functions/source_function.hpp>
#include <sgpp/combigrid/functions/source_functions/vector_source_function.hpp>
#include <sgpp/combigrid/grids/deltas_sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/tools/data_vector/normalization.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/interp_gain_tools.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <string>
#include <utility>
#include <vector>

#include "dim_adapt_ref_test_tools.hpp"
#include "grid_refine_test_tools.hpp"

using sgpp::base::DataVector;
using namespace sgpp::combigrid;     // NOLINT(build/namespaces)
using namespace dim_adapt_ref_test;  // NOLINT(build/namespaces)

namespace {

using LevelIndex = dim_adapt_ref_test::MI;

constexpr size_t N_DIM = 4;
constexpr double LOWER = -0.5, UPPER = 1.5;

/// Clenshaw-Curtis nodes with boundary nodes from level 1 on (the root's only point is the center
/// 0.5 of the domain).
const Settings SETTINGS{ClenshawCurtisNodes(), 1, false};

/// (sum_k w_k (x_k - 0.5) + shift) * prod_k exp(c_k x_k), w_k = weight / (k + 1)^2: exactly
/// shift * const at the center, on every machine (0.5 - 0.5 = 0).
struct Tilted {
  double weight = 1.0, shift = 0.0;

  static double c(const size_t k) { return 0.8 / static_cast<double>(k + 1); }
  double w(const size_t k) const { return weight / static_cast<double>((k + 1) * (k + 1)); }

  double operator()(const DataVector& x) const {
    double sum = shift, exponent = 0.0;
    for (size_t k = 0; k < x.size(); k++) {
      sum += w(k) * (x[k] - 0.5);
      exponent += c(k) * x[k];
    }
    return sum * std::exp(exponent);
  }

  double integral() const {
    double product = 1.0, sum = shift;
    for (size_t k = 0; k < N_DIM; k++) {
      const auto primitive = [&](const double x) { return std::exp(c(k) * x) / c(k); };
      const double zeroth = primitive(UPPER) - primitive(LOWER);
      // Integral of (x - 0.5) exp(c x) by parts
      const double first =
          (UPPER - 0.5) * primitive(UPPER) - (LOWER - 0.5) * primitive(LOWER) - zeroth / c(k);
      product *= zeroth;
      sum += w(k) * first / zeroth;
    }
    return product * sum;
  }
};

/// An indicator with everything it refers to.
struct Gain {
  std::unique_ptr<DimAdaptRefQuadGainIndicator> quad;
  std::unique_ptr<DimAdaptRefInterpGainIndicator> interp;
  DimAdaptRefNewPointsIndicator newPoints;
  std::unique_ptr<DimAdaptRefCompositeProductIndicator> product;

  template <typename Func>
  Gain(const std::string& kind, const Func& f) {
    if (kind == "interpolation") {
      interp = std::make_unique<DimAdaptRefInterpGainIndicator>(f);
    } else {
      quad = std::make_unique<DimAdaptRefQuadGainIndicator>(f);
      if (kind == "composite") {
        product = std::make_unique<DimAdaptRefCompositeProductIndicator>(*quad, newPoints);
      }
    }
  }

  DimAdaptRefIndicator& get() {
    if (interp) return *interp;
    if (product) return *product;
    return *quad;
  }
};

const std::vector<std::string> KINDS{"quadrature", "composite", "interpolation"};

DimAdaptRefCriteria tolerances(const double relTolerance, const double absTolerance) {
  DimAdaptRefCriteria criteria;
  criteria.relTolerance = relTolerance;
  criteria.absTolerance = absTolerance;
  criteria.maxEvaluations = 200000;
  criteria.maxBulk = 4;
  return criteria;
}

template <typename Grid = SparseGrid>
Grid completeGridOf(const LvlType lvl) {
  CompleteSGGenInstr genInstr(lvl, N_DIM);
  configure(genInstr, SETTINGS);
  return Grid(genInstr);
}

/// Largest interpolation error of @p expected at points the indicator does not use.
template <typename Grid>
double interpolationError(const SourceFunc& f, const Grid& grid) {
  const auto points = tools::dim_adapt_ref::uniformUnitPoints(90, N_DIM);
  const HyperCubeArea domain(N_DIM, {LOWER, UPPER});
  double error = 0.0;
  for (size_t p = 64; p < points.size(); p++) {
    const DataVector x = tools::denormalizeDataVector(points[p], domain);
    error = std::max(error, std::abs(interpolate(f, x, grid) - f.evaluate(x)));
  }
  return error;
}

bool stoppedBy(const DimAdaptRefStatistics& stats, const DimAdaptRefStopReason reason) {
  return stats.stopReason == reason;
}

/// Refines a root grid for @p tilted with a relative tolerance and checks stop and true error.
template <typename Grid>
std::set<LevelIndex> checkRelativeTolerance(const std::string& kind, const Tilted& tilted) {
  const bool interpolation = kind == "interpolation";
  const double tolerance = interpolation ? 1e-4 : 1e-7;
  const SourceFunc f(tilted);
  Gain gain(kind, f);
  Grid grid = rootGrid<Grid>(N_DIM, SETTINGS);
  const DimAdaptRefStatistics stats = grid.refine(gain.get(), tolerances(tolerance, 0));

  BOOST_CHECK(stoppedBy(stats, DimAdaptRefStopReason::Tolerance));
  BOOST_CHECK_GT(stats.addedTensorGrids, N_DIM);
  BOOST_CHECK_GT(stats.relToleranceReference, 0.1);
  BOOST_CHECK_LE(stats.errorEstimateNorm, tolerance * stats.relToleranceReference);
  const double error = interpolation ? interpolationError(f, grid)
                                     : std::abs(quadrature(f, grid) - tilted.integral());
  BOOST_CHECK_LE(error, 10 * tolerance * stats.relToleranceReference);
  return closureOf(grid);
}

}  // namespace

BOOST_AUTO_TEST_SUITE(dim_adapt_ref_root_zero)

BOOST_AUTO_TEST_CASE(matches_reference_with_a_zero_negligible_or_small_root) {
  // 2^-60: below, 2^-40: above the round-off ratio 1e-14 (the root stays the reference)
  for (const double rootFactor : {0.0, std::ldexp(1.0, -60), std::ldexp(1.0, -40)}) {
    for (const auto& [rel, abs] :
         {std::pair{1e-2, 0.0}, std::pair{0.0, 1e-3}, std::pair{1e-2, 1e-3}, std::pair{1.0, 0.0},
          std::pair{1e-3, 1e-13}}) {
      for (const size_t minTensorGrids : {0, 1, 7}) {
        DimAdaptRefCriteria criteria = tolerances(rel, abs);
        criteria.maxTensorGrids = 150;
        criteria.minTensorGrids = minTensorGrids;
        criteria.maxLevel = {10};
        BOOST_TEST_CONTEXT("root factor " << rootFactor << ", rel " << rel << ", abs " << abs
                                          << ", min " << minTensorGrids) {
          SparseGrid root = rootGrid<SparseGrid>(3, CC_B1);
          refineAndCompare(root, criteria, CC_B1, 2, rootFactor);
          refineAndCompare(root, criteria, CC_B1, 2, rootFactor);  // a second call
          DeltasSparseGrid rootDSG = rootGrid<DeltasSparseGrid>(2, CC_B1);
          refineAndCompare(rootDSG, criteria, CC_B1, 1, rootFactor);
          CompleteSGGenInstr genInstr(2, 3);
          configure(genInstr, CC_B1);
          SparseGrid complete(genInstr);
          refineAndCompare(complete, criteria, CC_B1, 1, rootFactor);
        }
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(relative_tolerance_is_met_with_every_gain_and_grid_type) {
  for (const std::string& kind : KINDS) {
    for (const double shift : {0.0, 1e-17}) {  // exactly 0 and round-off at the center
      BOOST_TEST_CONTEXT(kind << ", shift " << shift) {
        const Tilted tilted{1.0, shift};
        BOOST_CHECK(checkRelativeTolerance<SparseGrid>(kind, tilted) ==
                    checkRelativeTolerance<DeltasSparseGrid>(kind, tilted));
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(reference_is_the_estimate_after_the_first_refinement) {
  for (const std::string& kind : KINDS) {
    BOOST_TEST_CONTEXT(kind) {
      const SourceFunc f(Tilted{});
      Gain gain(kind, f);
      SparseGrid grid = rootGrid<SparseGrid>(N_DIM, SETTINGS);
      DimAdaptRefCriteria criteria = tolerances(1e-6, 0);
      criteria.maxTensorGrids = N_DIM;  // only the root's refinement
      const DimAdaptRefStatistics first = grid.refine(gain.get(), criteria);
      BOOST_CHECK_EQUAL(first.rootErrorNorm, 0.0);
      BOOST_CHECK_GT(first.relToleranceReference, 0.0);
      BOOST_CHECK_EQUAL(first.relToleranceReference, first.errorEstimateNorm);

      // The same in later calls and from larger grids (also with a new indicator)
      criteria.maxTensorGrids = 30;
      const DimAdaptRefStatistics second = grid.refine(gain.get(), criteria);
      BOOST_CHECK_CLOSE(second.relToleranceReference, first.relToleranceReference, 1e-10);
      for (const LvlType lvl : {1, 2, 3}) {
        Gain other(kind, f);
        SparseGrid complete = completeGridOf(lvl);
        const DimAdaptRefStatistics stats = complete.refine(other.get(), criteria);
        BOOST_CHECK_CLOSE(stats.relToleranceReference, first.relToleranceReference, 1e-10);
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(larger_start_grid_and_repeated_calls_end_by_the_tolerance) {
  for (const std::string& kind : KINDS) {
    BOOST_TEST_CONTEXT(kind) {
      const SourceFunc f(Tilted{});
      Gain gain(kind, f);
      SparseGrid grid = completeGridOf(2);
      const DimAdaptRefCriteria criteria = tolerances(kind == "interpolation" ? 1e-4 : 1e-7, 0);
      DimAdaptRefStatistics stats = grid.refine(gain.get(), criteria);
      BOOST_CHECK(stoppedBy(stats, DimAdaptRefStopReason::Tolerance));
      BOOST_CHECK_GT(stats.addedTensorGrids, 0U);
      stats = grid.refine(gain.get(), criteria);  // the tolerance holds already
      BOOST_CHECK(stoppedBy(stats, DimAdaptRefStopReason::Tolerance));
      BOOST_CHECK_EQUAL(stats.addedTensorGrids, 0U);
    }
  }
}

BOOST_AUTO_TEST_CASE(absolute_tolerance_counts_on_a_root_grid) {
  for (const std::string& kind : KINDS) {
    for (const double relTolerance : {0.0, 1e-4}) {  // the first tolerance that holds stops
      BOOST_TEST_CONTEXT(kind << ", relTolerance " << relTolerance) {
        const SourceFunc f(Tilted{});
        Gain gain(kind, f);
        SparseGrid grid = rootGrid<SparseGrid>(N_DIM, SETTINGS);
        DimAdaptRefCriteria criteria = tolerances(relTolerance, 1e-5);
        DimAdaptRefStatistics stats = grid.refine(gain.get(), criteria);
        BOOST_CHECK(stoppedBy(stats, DimAdaptRefStopReason::Tolerance));
        BOOST_CHECK_EQUAL(stats.addedTensorGrids, 0U);

        criteria.minTensorGrids = 1;
        stats = grid.refine(gain.get(), criteria);
        BOOST_CHECK(stoppedBy(stats, DimAdaptRefStopReason::Tolerance));
        BOOST_CHECK_GT(stats.addedTensorGrids, N_DIM);
        BOOST_CHECK_LE(stats.errorEstimateNorm,
                       std::max(1e-5, relTolerance * stats.relToleranceReference));
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(vector_valued_functions) {
  const Tilted zero{1.0, 0.0}, small{-0.3, 0.0}, nonzero{0.5, 1.0};
  const auto pairOf = [](const Tilted& a, const Tilted& b) {
    return VectorSourceFunc(
        [a, b](const DataVector& x, std::span<double> out) {
          out[0] = a(x);
          out[1] = b(x);
        },
        2);
  };
  const DimAdaptRefCriteria criteria = tolerances(1e-6, 0);

  // All outputs 0 at the root: every output is as accurate as the largest one requires
  const VectorSourceFunc allZero = pairOf(zero, small);
  DimAdaptRefQuadGainIndicator gain(allZero), gainDSG(allZero);
  SparseGrid grid = rootGrid<SparseGrid>(N_DIM, SETTINGS);
  DeltasSparseGrid gridDSG = rootGrid<DeltasSparseGrid>(N_DIM, SETTINGS);
  const DimAdaptRefStatistics stats = grid.refine(gain, criteria);
  gridDSG.refine(gainDSG, criteria);
  BOOST_CHECK(stoppedBy(stats, DimAdaptRefStopReason::Tolerance));
  BOOST_CHECK(closureOf(grid) == closureOf(gridDSG));
  const DataVector q = quadrature(allZero, grid);
  BOOST_CHECK_SMALL(q[0] - zero.integral(), 1e-5 * stats.relToleranceReference);
  BOOST_CHECK_SMALL(q[1] - small.integral(), 1e-5 * stats.relToleranceReference);

  // The sum norm of the first estimates
  DimAdaptRefCriteria sum = criteria;
  sum.outputNorm = sumNorm();
  sum.maxTensorGrids = N_DIM;
  SparseGrid sumGrid = rootGrid<SparseGrid>(N_DIM, SETTINGS);
  const DimAdaptRefStatistics sumStats = sumGrid.refine(gain, sum);
  BOOST_CHECK_CLOSE(sumStats.relToleranceReference,
                    sumStats.errorEstimate[0] + sumStats.errorEstimate[1], 1e-10);

  // One output is not 0: the root stays the reference
  const VectorSourceFunc oneZero = pairOf(zero, nonzero);
  DimAdaptRefQuadGainIndicator oneGain(oneZero);
  SparseGrid oneGrid = rootGrid<SparseGrid>(N_DIM, SETTINGS);
  const DimAdaptRefStatistics oneStats = oneGrid.refine(oneGain, criteria);
  BOOST_CHECK(stoppedBy(oneStats, DimAdaptRefStopReason::Tolerance));
  BOOST_CHECK_EQUAL(oneStats.rootErrorContributions[0], 0.0);
  BOOST_CHECK_EQUAL(oneStats.relToleranceReference, oneStats.rootErrorNorm);
}

BOOST_AUTO_TEST_CASE(small_root_stays_the_reference) {
  for (const std::string& kind : KINDS) {
    const SourceFunc f(Tilted{1.0, 1e-9});
    Gain gain(kind, f);
    SparseGrid grid = rootGrid<SparseGrid>(N_DIM, SETTINGS);
    DimAdaptRefCriteria criteria = tolerances(1e-3, 0);
    criteria.maxEvaluations = 3000;
    const DimAdaptRefStatistics stats = grid.refine(gain.get(), criteria);
    BOOST_CHECK_GT(stats.rootErrorNorm, 0.0);
    BOOST_CHECK_EQUAL(stats.relToleranceReference, stats.rootErrorNorm);
  }
}

BOOST_AUTO_TEST_CASE(limits_below_the_refinement_of_the_root_win) {
  for (const std::string& kind : KINDS) {
    const SourceFunc f(Tilted{});
    const auto check = [&](const DimAdaptRefCriteria& criteria,
                           const DimAdaptRefStopReason reason) {
      Gain gain(kind, f);
      SparseGrid grid = rootGrid<SparseGrid>(N_DIM, SETTINGS);
      const DimAdaptRefStatistics stats = grid.refine(gain.get(), criteria);
      BOOST_CHECK(stoppedBy(stats, reason));
      BOOST_CHECK_EQUAL(stats.addedTensorGrids, 0U);
      BOOST_CHECK_EQUAL(stats.relToleranceReference, 0.0);
      BOOST_CHECK(grid == rootGrid<SparseGrid>(N_DIM, SETTINGS));
    };
    DimAdaptRefCriteria criteria = tolerances(1e-6, 0);
    criteria.maxEvaluations = 5 * N_DIM - 1;  // 5 points per forward neighbour
    check(criteria, DimAdaptRefStopReason::MaxEvaluations);
    criteria = tolerances(1e-6, 0);
    criteria.maxTensorGrids = N_DIM - 1;
    check(criteria, DimAdaptRefStopReason::MaxTensorGrids);
    criteria = tolerances(1e-6, 0);
    criteria.maxLevel = {0};
    check(criteria, DimAdaptRefStopReason::NoCandidates);
  }
}

BOOST_AUTO_TEST_CASE(zero_and_constant_functions_end_after_the_root) {
  for (const std::string& kind : KINDS) {
    for (const double value : {0.0, 3.0}) {
      BOOST_TEST_CONTEXT(kind << ", f = " << value) {
        const SourceFunc f([value](const DataVector&) { return value; });
        Gain gain(kind, f);
        SparseGrid grid = rootGrid<SparseGrid>(N_DIM, SETTINGS);
        DimAdaptRefCriteria criteria;  // no budget: the call has to end by itself
        criteria.relTolerance = 1e-10;
        criteria.maxBulk = 4;
        const DimAdaptRefStatistics stats = grid.refine(gain.get(), criteria);
        BOOST_CHECK(stoppedBy(stats, DimAdaptRefStopReason::Tolerance));
        BOOST_CHECK_EQUAL(stats.addedTensorGrids, N_DIM);
        SparseGrid complete = completeGridOf(2);
        BOOST_CHECK_EQUAL(complete.refine(gain.get(), criteria).addedTensorGrids, 0U);
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(zero_on_all_axes_needs_min_tensor_grids) {
  // 0 at the root and at its forward neighbours: the estimate cannot see it (documented)
  const SourceFunc f(
      [](const DataVector& x) { return (x[0] - 0.5) * (x[1] - 0.5) * std::exp(x[0] + x[1]); });
  for (const std::string& kind : KINDS) {
    BOOST_TEST_CONTEXT(kind) {
      Gain gain(kind, f);
      SparseGrid grid = rootGrid<SparseGrid>(N_DIM, SETTINGS);
      DimAdaptRefCriteria criteria = tolerances(1e-6, 0);
      DimAdaptRefStatistics stats = grid.refine(gain.get(), criteria);
      BOOST_CHECK(stoppedBy(stats, DimAdaptRefStopReason::Tolerance));
      BOOST_CHECK_EQUAL(stats.addedTensorGrids, N_DIM);
      BOOST_CHECK_EQUAL(stats.relToleranceReference, 0.0);

      criteria.minTensorGrids = 1;
      stats = grid.refine(gain.get(), criteria);
      BOOST_CHECK_GT(stats.addedTensorGrids, 0U);
      BOOST_CHECK(closureOf(grid).contains(LevelIndex{1, 1, 0, 0}));
    }
  }
}

BOOST_AUTO_TEST_SUITE_END()
