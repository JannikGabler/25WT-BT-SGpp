// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file relative_norm_refinement_test.cpp
 * @brief Boost.Test cases for the dimension-adaptive refinement of vector-valued functions whose
 * outputs differ by orders of magnitude, with @c relativeMaxNorm and @c estimateOutputMagnitudes in
 * the ranking and the tolerance: relative accuracy of every output (both gain indicators, both grid
 * types, composite), outputs that are 0, repeated calls, other start grids, thread counts, one
 * output and a wrong number of magnitudes.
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
#include <set>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_composite_product_indicator.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_criteria.hpp>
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
#include <sgpp/combigrid/operators/global_interpolation/global_interpolation.hpp>
#include <sgpp/combigrid/operators/output_magnitudes/estimate_output_magnitudes.hpp>
#include <sgpp/combigrid/tools/data_vector/normalization.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/interp_gain_tools.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <stdexcept>
#include <vector>

#include "builtin_indicator_test_tools.hpp"
#include "dim_adapt_ref_test_tools.hpp"
#include "grid_refine_test_tools.hpp"

using dim_adapt_ref_test::closureOf;
using dim_adapt_ref_test::rootGrid;
using dim_adapt_ref_test::Settings;
using dim_adapt_ref_test::ThreadCount;
using sgpp::base::DataVector;
using namespace sgpp::combigrid;  // NOLINT(build/namespaces)

namespace {

using MISet = std::set<dim_adapt_ref_test::MI>;

constexpr size_t N_DIM = 4;

/// Clenshaw-Curtis nodes with boundary nodes from level 1 on; the domain is not the unit cube.
const Settings SETTINGS{ClenshawCurtisNodes(), 1, false};
constexpr double LOWER = -0.5, UPPER = 1.5;

/// Output k = scale_k * (prod_j exp(a_kj x_j) - shift_k): dimension k is the most important one,
/// larger k need more levels.
struct Outputs {
  std::vector<double> scales;
  std::vector<double> shifts;

  static double exponent(const size_t k, const size_t j) {
    const double rank = static_cast<double>((j + N_DIM - k % N_DIM) % N_DIM + 1);
    return (1.0 + static_cast<double>(k)) / (rank * rank);
  }
  double value(const size_t k, const DataVector& x) const {
    double sum = 0.0;
    for (size_t j = 0; j < N_DIM; j++) sum += exponent(k, j) * x[j];
    return scales[k] * (std::exp(sum) - shifts[k]);
  }
  double integral(const size_t k) const {
    double product = 1.0;
    for (size_t j = 0; j < N_DIM; j++) {
      const double a = exponent(k, j);
      product *= (std::exp(a * UPPER) - std::exp(a * LOWER)) / a;
    }
    return scales[k] * (product - shifts[k] * std::pow(UPPER - LOWER, N_DIM));
  }
  VectorSourceFunc func() const {
    return VectorSourceFunc(
        [*this](const DataVector& x, std::span<double> out) {
          for (size_t k = 0; k < out.size(); k++) out[k] = value(k, x);
        },
        scales.size());
  }
};

/// Magnitudes over 8 decades.
const Outputs SPREAD{{1.0, 1e-4, 1e-8}, {0.0, 0.0, 0.0}};

HyperCubeArea domain() { return HyperCubeArea(N_DIM, {LOWER, UPPER}); }

DimAdaptRefCriteria toleranceCriteria(const double absTolerance, const VectorNorm& norm) {
  DimAdaptRefCriteria criteria;
  criteria.absTolerance = absTolerance;
  criteria.outputNorm = norm;
  criteria.maxEvaluations = 2000000;
  criteria.maxBulk = 4;
  return criteria;
}

/// Largest interpolation error of every output at points the indicator does not use.
template <typename Grid>
std::vector<double> interpolationErrors(const Outputs& outputs, const Grid& grid) {
  const VectorSourceFunc f = outputs.func();
  const auto points = tools::dim_adapt_ref::uniformUnitPoints(100, N_DIM);
  std::vector<double> errors(outputs.scales.size(), 0.0);
  for (size_t p = 64; p < points.size(); p++) {
    const DataVector x = tools::denormalizeDataVector(points[p], domain());
    const DataVector value = interpolate(f, x, grid);
    for (size_t k = 0; k < errors.size(); k++) {
      errors[k] = std::max(errors[k], std::abs(value[k] - outputs.value(k, x)));
    }
  }
  return errors;
}

std::vector<uint64_t> bitsOf(const std::vector<double>& values) {
  std::vector<uint64_t> bits;
  for (const double value : values) bits.push_back(std::bit_cast<uint64_t>(value));
  return bits;
}

/// Refines from the root for quadrature; returns the relative errors (by the magnitudes times the
/// volume) and the set.
template <typename Grid>
std::vector<double> quadratureErrors(const Outputs& outputs, const std::vector<double>& magnitudes,
                                     const VectorNorm& norm, const double tolerance, MISet& set) {
  const VectorSourceFunc f = outputs.func();
  DimAdaptRefQuadGainIndicator gain(f);
  gain.setOutputNorm(norm);
  DimAdaptRefNewPointsIndicator newPoints;
  DimAdaptRefCompositeProductIndicator profit(gain, newPoints);
  Grid grid = rootGrid<Grid>(N_DIM, SETTINGS);
  const double volume = grid.getCoreAttributes().getVolumeOfDomain();
  const DimAdaptRefStatistics stats =
      grid.refine(profit, toleranceCriteria(tolerance * volume, norm));
  BOOST_CHECK(stats.stopReason == DimAdaptRefStopReason::Tolerance);

  std::vector<double> errors;
  for (size_t k = 0; k < magnitudes.size(); k++) {
    errors.push_back(std::abs(gain.getIntegral()[k] - outputs.integral(k)) /
                     (magnitudes[k] * volume));
  }
  set = closureOf(grid);
  return errors;
}

}  // namespace

BOOST_AUTO_TEST_SUITE(dim_adapt_ref_relative_norm)

BOOST_AUTO_TEST_CASE(quadrature_reaches_the_relative_accuracy_of_every_output) {
  const std::vector<double> magnitudes = estimateOutputMagnitudes(SPREAD.func(), domain());
  const double tolerance = 1e-7;
  MISet sgSet, dsgSet, maxSet;
  const VectorNorm relative = relativeMaxNorm(magnitudes);
  for (const double error :
       quadratureErrors<SparseGrid>(SPREAD, magnitudes, relative, tolerance, sgSet)) {
    BOOST_CHECK_LE(error, tolerance);
  }
  quadratureErrors<DeltasSparseGrid>(SPREAD, magnitudes, relative, tolerance, dsgSet);
  BOOST_CHECK(sgSet == dsgSet);

  // The maximum of the absolute contributions leaves the smallest output inaccurate
  const std::vector<double> maxErrors = quadratureErrors<SparseGrid>(
      SPREAD, magnitudes, maxNorm(), tolerance * magnitudes[0], maxSet);
  BOOST_CHECK_LE(maxErrors[0], tolerance);
  BOOST_TEST_MESSAGE("maximum norm: errors " << maxErrors[0] << " " << maxErrors[2]);
  BOOST_CHECK_GT(maxErrors[2], 10 * tolerance);
}

BOOST_AUTO_TEST_CASE(interpolation_reaches_the_relative_accuracy_of_every_output) {
  const VectorSourceFunc f = SPREAD.func();
  const std::vector<double> magnitudes = estimateOutputMagnitudes(f, domain());
  const double tolerance = 1e-4;
  std::vector<std::vector<double>> errors;
  for (const VectorNorm& norm :
       {relativeMaxNorm(magnitudes), weightedMaxNorm(std::vector<double>(3, 1 / magnitudes[0]))}) {
    DimAdaptRefInterpGainIndicator gain(f);
    gain.setOutputNorm(norm);
    SparseGrid grid = rootGrid<SparseGrid>(N_DIM, SETTINGS);
    DeltasSparseGrid dsg = rootGrid<DeltasSparseGrid>(N_DIM, SETTINGS);
    const DimAdaptRefStatistics stats = grid.refine(gain, toleranceCriteria(tolerance, norm));
    BOOST_CHECK(stats.stopReason == DimAdaptRefStopReason::Tolerance);
    dsg.refine(gain, toleranceCriteria(tolerance, norm));
    BOOST_CHECK(closureOf(grid) == closureOf(dsg));
    errors.push_back(interpolationErrors(SPREAD, grid));
    if (errors.size() == 1) {
      for (size_t k = 0; k < 3; k++) {
        BOOST_CHECK_LE(stats.errorEstimate[k], tolerance * magnitudes[k] * (1 + 1e-14));
      }
    }
  }
  // The tolerance bounds the estimate (checked above) at the points of the indicator; at other
  // points the error can be up to about twice as large.
  for (size_t k = 0; k < 3; k++) BOOST_CHECK_LE(errors[0][k], 3 * tolerance * magnitudes[k]);
  // Judged at the scale of the largest output, the smallest one stays inaccurate
  BOOST_CHECK_LE(errors[1][0], tolerance * magnitudes[0]);
  BOOST_TEST_MESSAGE("maximum norm: errors " << errors[1][0] / magnitudes[0] << " "
                                             << errors[1][2] / magnitudes[2]);
  BOOST_CHECK_GT(errors[1][2], 10 * tolerance * magnitudes[2]);
}

BOOST_AUTO_TEST_CASE(outputs_that_are_zero) {
  // Output 1 is 0 at the grid point of the root (the center (0.5, ...)) only, output 2 everywhere.
  double sum = 0.0;
  for (size_t j = 0; j < N_DIM; j++) sum += Outputs::exponent(1, j) * 0.5;
  const Outputs outputs{{1.0, 1e-5, 0.0}, {0.0, std::exp(sum), 0.0}};
  const VectorSourceFunc f = outputs.func();
  const std::vector<double> magnitudes = estimateOutputMagnitudes(f, domain());
  BOOST_CHECK_GT(magnitudes[1], 1e-6);
  BOOST_CHECK_EQUAL(magnitudes[2], 0.0);

  const VectorNorm norm = relativeMaxNorm(magnitudes);
  DimAdaptRefQuadGainIndicator gain(f);
  gain.setOutputNorm(norm);
  SparseGrid grid = rootGrid<SparseGrid>(N_DIM, SETTINGS);
  const double volume = grid.getCoreAttributes().getVolumeOfDomain();
  const DimAdaptRefStatistics stats = grid.refine(gain, toleranceCriteria(1e-7 * volume, norm));
  BOOST_CHECK(stats.stopReason == DimAdaptRefStopReason::Tolerance);
  BOOST_CHECK_LE(stats.rootErrorContributions[1], 1e-15);
  for (size_t k = 0; k < 2; k++) {
    BOOST_CHECK_LE(std::abs(gain.getIntegral()[k] - outputs.integral(k)),
                   1e-7 * volume * magnitudes[k]);
  }
  BOOST_CHECK_EQUAL(gain.getIntegral()[2], 0.0);
}

BOOST_AUTO_TEST_CASE(repeated_calls_and_other_start_grids_reach_the_same_accuracy) {
  const VectorSourceFunc f = SPREAD.func();
  for (const LvlType startLvl : {0U, 2U}) {
    DimAdaptRefQuadGainIndicator gain(f);
    SparseGrid grid = builtin_indicator_test::completeGrid(startLvl, N_DIM, SETTINGS);
    const double volume = grid.getCoreAttributes().getVolumeOfDomain();
    std::vector<double> rootNorms;
    for (const double tolerance : {1e-4, 1e-7}) {
      // Computed anew before every call: the same magnitudes, whatever was refined before
      const std::vector<double> magnitudes = estimateOutputMagnitudes(f, domain());
      gain.setOutputNorm(relativeMaxNorm(magnitudes));
      const DimAdaptRefStatistics stats =
          grid.refine(gain, toleranceCriteria(tolerance * volume, relativeMaxNorm(magnitudes)));
      BOOST_CHECK(stats.stopReason == DimAdaptRefStopReason::Tolerance);
      rootNorms.push_back(stats.rootErrorNorm);
      for (size_t k = 0; k < 3; k++) {
        BOOST_CHECK_LE(std::abs(gain.getIntegral()[k] - SPREAD.integral(k)),
                       tolerance * volume * magnitudes[k]);
      }
    }
    BOOST_CHECK_EQUAL(rootNorms[0], rootNorms[1]);
  }
}

BOOST_AUTO_TEST_CASE(the_refinement_does_not_depend_on_the_thread_count) {
  const VectorSourceFunc f = SPREAD.func();
  std::vector<MISet> sets;
  std::vector<std::vector<uint64_t>> estimates;
  for (const int nThreads : {1, 3, 16}) {
    const ThreadCount threads(nThreads);
    const VectorNorm norm = relativeMaxNorm(estimateOutputMagnitudes(f, domain()));
    DimAdaptRefInterpGainIndicator gain(f);
    gain.setOutputNorm(norm);
    SparseGrid grid = rootGrid<SparseGrid>(N_DIM, SETTINGS);
    estimates.push_back(bitsOf(grid.refine(gain, toleranceCriteria(1e-3, norm)).errorEstimate));
    sets.push_back(closureOf(grid));
  }
  for (size_t i = 1; i < sets.size(); i++) {
    BOOST_CHECK(sets[i] == sets[0]);
    BOOST_CHECK(estimates[i] == estimates[0]);
  }
}

BOOST_AUTO_TEST_CASE(one_output_refines_like_the_default_norm) {
  // A power of two scales the ranking values without rounding: the same order
  const Outputs outputs{{1.0}, {0.0}};
  const VectorSourceFunc f = outputs.func();
  std::vector<MISet> sets;
  for (const VectorNorm& norm : {maxNorm(), relativeMaxNorm({0.25})}) {
    DimAdaptRefQuadGainIndicator gain(f);
    gain.setOutputNorm(norm);
    DimAdaptRefCriteria criteria = toleranceCriteria(0.0, norm);
    criteria.relTolerance = 1e-7;
    SparseGrid grid = rootGrid<SparseGrid>(N_DIM, SETTINGS);
    grid.refine(gain, criteria);
    sets.push_back(closureOf(grid));
  }
  BOOST_CHECK_GT(sets[0].size(), 10U);
  BOOST_CHECK(sets[0] == sets[1]);
}

BOOST_AUTO_TEST_CASE(a_wrong_number_of_magnitudes_is_rejected_before_any_change) {
  const VectorSourceFunc f = SPREAD.func();
  const VectorNorm norm = relativeMaxNorm({1.0, 2.0});
  DimAdaptRefQuadGainIndicator quadGain(f);
  DimAdaptRefInterpGainIndicator interpGain(f);
  BOOST_CHECK_THROW(quadGain.setOutputNorm(norm), std::invalid_argument);
  BOOST_CHECK_THROW(interpGain.setOutputNorm(norm), std::invalid_argument);

  SparseGrid grid = builtin_indicator_test::completeGrid(1, N_DIM, SETTINGS);
  const MISet before = closureOf(grid);
  BOOST_CHECK_THROW(grid.refine(quadGain, toleranceCriteria(1e-3, norm)), std::invalid_argument);
  BOOST_CHECK(closureOf(grid) == before);
}

BOOST_AUTO_TEST_SUITE_END()
