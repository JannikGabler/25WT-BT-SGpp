// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file sparse_grid_refine_test.cpp
 * @brief Boost.Test cases for @c SparseGrid::refine with a synthetic indicator of known values:
 * the refined set, stop reason, counts, rounds and error estimate equal a naive reference
 * implementation of the algorithm (starts from a root-only, a complete and a multi-index-vector
 * grid; budgets, maxLevel, minTensorGrids, relative and absolute tolerances, bulk parameters); the
 * refined grid equals a fresh grid of the same set (sequence, nodes, operator results bitwise) for
 * all node families, boundary level offsets 0 / 1 / 2 and non-unit domains; budgets are never
 * exceeded; step-wise calls give the fresh grid of the set after every call; repeated calls reuse
 * the indicator's data; an explicit maxBulk makes the result
 * thread-count independent; the engine keeps every multi-index for grids that store their whole
 * set (deltas sparse grid).
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/tools/context.hpp>
#include <boost/test/unit_test.hpp>

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <limits>
#include <set>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_criteria.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_statistics.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_stop_reason.hpp>
#include <sgpp/combigrid/functions/norms/default_norms.hpp>
#include <sgpp/combigrid/functions/source_functions/source_function.hpp>
#include <sgpp/combigrid/grids/deltas_sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/miscellaneous/sparse_grid_nodes/sparse_grid_node_handler.hpp>
#include <sgpp/combigrid/node_families/getter/clenshaw_curtis_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/getter/equidistant_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/getter/first_type_chebyshev_nodes_getter.hpp>
#include <sgpp/combigrid/operators/global_interpolation/global_interpolation.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/multiindex_vector_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/dim_adapt_ref_engine.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <string>
#include <vector>

#include "../multiindices/ct_coeff_test_oracle.hpp"

#include "dim_adapt_ref_test_tools.hpp"

using sgpp::base::DataVector;
using sgpp::combigrid::CompleteSGGenInstr;
using sgpp::combigrid::DeltasSparseGrid;
using sgpp::combigrid::DimAdaptRefStatistics;
using sgpp::combigrid::MIVecSGGenInstr;
using sgpp::combigrid::SourceFunc;
using sgpp::combigrid::SparseGrid;
using namespace dim_adapt_ref_test;  // NOLINT(build/namespaces)

namespace {

const Settings CC_B1{sgpp::combigrid::getClenshawCurtisNodes(), 1, true};

double testFunc(const DataVector& x) {
  double value = 1.0;
  for (size_t k = 0; k < x.size(); k++) value *= std::exp(0.3 * x[k]) + 0.2 * x[k] * x[k];
  return value;
}

uint64_t bits(const double value) { return std::bit_cast<uint64_t>(value); }

/// Bit patterns of quadrature and global interpolation on @p grid.
std::vector<uint64_t> operatorResults(const SparseGrid& grid) {
  const SourceFunc func(testFunc);
  DataVector point(grid.nDim());
  for (size_t k = 0; k < grid.nDim(); k++) {
    point[k] = grid.getDomainNodes(k, 0).front() + 0.07 * static_cast<double>(k + 1) + 0.03;
  }
  return {bits(sgpp::combigrid::quadrature(func, grid)),
          bits(sgpp::combigrid::interpolate(func, point, grid))};
}

/// A grid with only the root multi-index.
SparseGrid rootGrid(const size_t nDim, const Settings& settings) {
  CompleteSGGenInstr genInstr(0, nDim);
  configure(genInstr, settings);
  return SparseGrid(genInstr);
}

/// Checks that @p grid equals a fresh grid of its closure (sequence, nodes, operators bitwise).
void checkEqualsFreshGrid(const SparseGrid& grid, const Settings& settings) {
  const LvlMIVec closure = toMIVec(closureOf(grid), grid.nDim());
  MIVecSGGenInstr genInstr(closure);
  configure(genInstr, settings);
  const SparseGrid fresh(genInstr);
  BOOST_CHECK(grid == fresh);
  BOOST_CHECK(std::ranges::equal(grid.getCoefficients(), fresh.getCoefficients()));
  BOOST_CHECK(operatorResults(grid) == operatorResults(fresh));
}

/// Refines @p grid and compares everything with the reference from the same start set.
DimAdaptRefStatistics refineAndCompare(SparseGrid& grid, const DimAdaptRefCriteria& criteria,
                                       const Settings& settings, const size_t nErr = 1) {
  const std::set<MI> start = closureOf(grid);
  SyntheticIndicator indicator(nErr);
  indicator.checkContext = true;  // while the set is small
  const DimAdaptRefStatistics stats = grid.refine(indicator, criteria);
  ReferenceRefinement reference(start, criteria, criteria.maxBulk, nErr,
                                settings.boundaryLvlOffset);
  const ReferenceResult expected = reference.run();

  BOOST_CHECK(closureOf(grid) == expected.set);
  BOOST_CHECK(stats.stopReason == expected.reason);
  BOOST_TEST_MESSAGE("stop " << static_cast<int>(stats.stopReason) << ", added "
                             << stats.addedTensorGrids);
  BOOST_CHECK_EQUAL(stats.addedTensorGrids, expected.added);
  BOOST_CHECK_EQUAL(stats.requestedPoints, expected.requested);
  BOOST_CHECK_EQUAL(stats.rounds, expected.rounds);
  BOOST_CHECK_EQUAL(stats.nMI, expected.set.size());
  BOOST_CHECK_EQUAL(stats.nActive, expected.nActive);
  BOOST_CHECK(stats.errorEstimate == expected.estimate);
  BOOST_CHECK_EQUAL(stats.maxRankingValue, expected.maxRanking);
  BOOST_CHECK_EQUAL(stats.addedTensorGrids, expected.set.size() - start.size());
  BOOST_CHECK_EQUAL(indicator.nBegin, 1U);
  BOOST_CHECK_EQUAL(indicator.nEnd, 1U);
  checkEqualsFreshGrid(grid, settings);
  return stats;
}

/// Criteria variants with an explicit maxBulk (thread-count independent).
std::vector<std::pair<std::string, DimAdaptRefCriteria>> criteriaVariants() {
  std::vector<std::pair<std::string, DimAdaptRefCriteria>> variants;
  DimAdaptRefCriteria c;
  c.maxBulk = 5;
  c.maxTensorGrids = 40;
  variants.emplace_back("maxTensorGrids", c);
  c.maxTensorGrids = std::numeric_limits<size_t>::max();
  c.maxEvaluations = 3000;
  variants.emplace_back("maxEvaluations", c);
  c.maxEvaluations = std::numeric_limits<size_t>::max();
  c.relTolerance = 1e-2;
  c.maxTensorGrids = 400;  // bounds the test's cost; the tolerance stops first in low d
  variants.emplace_back("relTolerance", c);
  c.relTolerance = 0;
  c.absTolerance = std::ldexp(1.0, -9);
  variants.emplace_back("absTolerance", c);
  c.maxTensorGrids = std::numeric_limits<size_t>::max();
  c = DimAdaptRefCriteria();
  c.maxBulk = 3;
  c.maxLevel = {3};
  variants.emplace_back("maxLevel", c);
  c.maxLevel.clear();
  c.bulkThreshold = 0.0;
  c.maxTensorGrids = 30;
  variants.emplace_back("theta0", c);
  c.bulkThreshold = 1.0;
  c.maxBulk = 1;
  variants.emplace_back("sequential", c);
  c = DimAdaptRefCriteria();
  c.maxBulk = 4;
  c.absTolerance = 1.0;  // reached at once
  c.minTensorGrids = 15;
  variants.emplace_back("minTensorGrids", c);
  return variants;
}

}  // namespace

BOOST_AUTO_TEST_SUITE(dim_adapt_ref_sparse_grid_refine)

BOOST_AUTO_TEST_CASE(matches_reference_from_root_complete_and_mivec_grids) {
  const LvlMIVec anisotropic{{0, 0, 0}, {1, 0, 0}, {2, 0, 0}, {3, 0, 0},
                             {0, 1, 0}, {1, 1, 0}, {0, 0, 1}, {0, 0, 2}};
  for (auto [name, criteria] : criteriaVariants()) {
    // Doubling growth: a level-40 tensor grid in d = 1 would need 2^41 nodes
    if (criteria.maxLevel.empty()) criteria.maxLevel = {10};
    BOOST_TEST_CONTEXT(name) {
      for (const size_t nDim : {1, 2, 3, 5}) {
        BOOST_TEST_CONTEXT("root d" << nDim) {
          SparseGrid grid = rootGrid(nDim, CC_B1);
          refineAndCompare(grid, criteria, CC_B1);
        }
      }
      BOOST_TEST_CONTEXT("complete d3 L2") {
        CompleteSGGenInstr genInstr(2, 3);
        configure(genInstr, CC_B1);
        SparseGrid grid(genInstr);
        refineAndCompare(grid, criteria, CC_B1);
      }
      BOOST_TEST_CONTEXT("mivec") {
        MIVecSGGenInstr genInstr(anisotropic);
        configure(genInstr, CC_B1);
        SparseGrid grid(genInstr);
        refineAndCompare(grid, criteria, CC_B1, 2);
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(higher_dimensions) {
  for (const size_t nDim : {10, 20, 50}) {
    BOOST_TEST_CONTEXT("d" << nDim) {
      DimAdaptRefCriteria criteria;
      criteria.maxBulk = 16;
      criteria.maxEvaluations = 20000;
      SparseGrid grid = rootGrid(nDim, CC_B1);
      refineAndCompare(grid, criteria, CC_B1);
    }
  }
}

BOOST_AUTO_TEST_CASE(node_families_offsets_and_domains) {
  for (NodeFamily* family :
       {sgpp::combigrid::getEquidistantNodes(), sgpp::combigrid::getClenshawCurtisNodes(),
        sgpp::combigrid::getFirstTypeChebyshevNodes()}) {
    for (const LvlType offset : {0U, 1U, 2U}) {
      for (const bool unit : {true, false}) {
        const Settings settings{family, offset, unit};
        BOOST_TEST_CONTEXT("offset " << offset << ", unit " << unit) {
          DimAdaptRefCriteria criteria;
          criteria.maxBulk = 4;
          criteria.maxEvaluations = 4000;
          SparseGrid grid = rootGrid(3, settings);
          refineAndCompare(grid, criteria, settings);
        }
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(budgets_are_never_exceeded) {
  for (const size_t maxEvaluations : {0, 1, 10, 100, 1000, 5000}) {
    DimAdaptRefCriteria criteria;
    criteria.maxEvaluations = maxEvaluations;
    SparseGrid grid = rootGrid(6, CC_B1);
    const std::set<MI> before = closureOf(grid);
    SyntheticIndicator indicator;
    const DimAdaptRefStatistics stats = grid.refine(indicator, criteria);
    size_t points = 0;
    for (const MI& mi : closureOf(grid)) {
      if (!before.contains(mi)) points += pointCount(mi, 1);
    }
    BOOST_CHECK_LE(stats.requestedPoints, maxEvaluations);
    BOOST_CHECK_EQUAL(stats.requestedPoints, points);
    BOOST_CHECK(stats.stopReason == DimAdaptRefStopReason::MaxEvaluations);
  }
  for (const size_t maxTensorGrids : {0, 1, 5, 17}) {
    DimAdaptRefCriteria criteria;
    criteria.maxTensorGrids = maxTensorGrids;
    SparseGrid grid = rootGrid(6, CC_B1);
    SyntheticIndicator indicator;
    const DimAdaptRefStatistics stats = grid.refine(indicator, criteria);
    BOOST_CHECK_LE(stats.addedTensorGrids, maxTensorGrids);
    BOOST_CHECK_EQUAL(closureOf(grid).size(), 1 + stats.addedTensorGrids);
    BOOST_CHECK(stats.stopReason == DimAdaptRefStopReason::MaxTensorGrids);
  }
}

BOOST_AUTO_TEST_CASE(min_tensor_grids_delays_only_the_tolerance) {
  DimAdaptRefCriteria criteria;
  criteria.absTolerance = 1.0;  // reached at once
  criteria.minTensorGrids = 12;
  SparseGrid grid = rootGrid(4, CC_B1);
  SyntheticIndicator indicator;
  DimAdaptRefStatistics stats = grid.refine(indicator, criteria);
  BOOST_CHECK(stats.stopReason == DimAdaptRefStopReason::Tolerance);
  BOOST_CHECK_GE(stats.addedTensorGrids, 12U);

  criteria.maxEvaluations = 30;  // budgets win
  SparseGrid grid2 = rootGrid(4, CC_B1);
  stats = grid2.refine(indicator, criteria);
  BOOST_CHECK(stats.stopReason == DimAdaptRefStopReason::MaxEvaluations);
  BOOST_CHECK_LT(stats.addedTensorGrids, 12U);
  BOOST_CHECK_LE(stats.requestedPoints, 30U);
}

BOOST_AUTO_TEST_CASE(max_level_bounds_new_multi_indices) {
  DimAdaptRefCriteria criteria;
  criteria.maxLevel = {1, 3, 0};
  SparseGrid grid = rootGrid(3, CC_B1);
  SyntheticIndicator indicator;
  const DimAdaptRefStatistics stats = grid.refine(indicator, criteria);
  std::set<MI> box;
  for (LvlType a = 0; a <= 1; a++) {
    for (LvlType b = 0; b <= 3; b++) box.insert({a, b, 0});
  }
  BOOST_CHECK(closureOf(grid) == box);
  BOOST_CHECK(stats.stopReason == DimAdaptRefStopReason::NoCandidates);
  BOOST_CHECK_EQUAL(stats.nActive, 1U);  // (1, 3, 0): active, not refinable

  // The grid's own multi-indices beyond maxLevel stay; nothing beyond it is added
  CompleteSGGenInstr genInstr(3, 2);
  configure(genInstr, CC_B1);
  SparseGrid complete(genInstr);
  const std::set<MI> before = closureOf(complete);
  criteria.maxLevel = {2};
  complete.refine(indicator, criteria);
  for (const MI& mi : closureOf(complete)) {
    BOOST_CHECK(before.contains(mi) || (mi[0] <= 2 && mi[1] <= 2));
  }
  BOOST_CHECK(std::ranges::includes(closureOf(complete), before));
}

BOOST_AUTO_TEST_CASE(tolerance_holds_per_output_at_the_end) {
  for (const bool relative : {true, false}) {
    DimAdaptRefCriteria criteria;
    (relative ? criteria.relTolerance : criteria.absTolerance) = 1e-3;
    SparseGrid grid = rootGrid(3, CC_B1);
    SyntheticIndicator indicator(2);
    const DimAdaptRefStatistics stats = grid.refine(indicator, criteria);
    BOOST_CHECK(stats.stopReason == DimAdaptRefStopReason::Tolerance);
    BOOST_REQUIRE_EQUAL(stats.errorEstimate.size(), 2U);
    BOOST_REQUIRE_EQUAL(stats.rootErrorContributions.size(), 2U);
    // Default maximum norm; output 1 is half of output 0, so every output meets its own threshold
    BOOST_CHECK_EQUAL(stats.errorEstimateNorm, stats.errorEstimate[0]);
    BOOST_CHECK_EQUAL(stats.rootErrorNorm, stats.rootErrorContributions[0]);
    for (size_t out = 0; out < 2; out++) {
      const double reference = relative ? stats.rootErrorContributions[out] : 1.0;
      BOOST_CHECK_LE(stats.errorEstimate[out], 1e-3 * reference);
    }
  }
}

BOOST_AUTO_TEST_CASE(tolerance_uses_the_output_norm_of_the_criteria) {
  // Sum norm: estimate_0 + estimate_1 <= 1e-3 * (root_0 + root_1) is reached later than the max
  for (const bool sum : {false, true}) {
    DimAdaptRefCriteria criteria;
    criteria.relTolerance = 1e-3;
    if (sum) criteria.outputNorm = sgpp::combigrid::sumNorm();
    SparseGrid grid = rootGrid(3, CC_B1);
    SyntheticIndicator indicator(2);
    const DimAdaptRefStatistics stats = grid.refine(indicator, criteria);
    BOOST_CHECK(stats.stopReason == DimAdaptRefStopReason::Tolerance);
    const double expected = sum ? stats.errorEstimate[0] + stats.errorEstimate[1]
                                : std::max(stats.errorEstimate[0], stats.errorEstimate[1]);
    BOOST_CHECK_EQUAL(stats.errorEstimateNorm, expected);
    BOOST_CHECK_LE(stats.errorEstimateNorm, 1e-3 * stats.rootErrorNorm);
  }
}

BOOST_AUTO_TEST_CASE(repeated_calls_reuse_the_indicator_data) {
  SparseGrid grid = rootGrid(5, CC_B1);
  SyntheticIndicator indicator;
  DimAdaptRefCriteria criteria;
  criteria.maxBulk = 4;
  criteria.maxTensorGrids = 20;
  const DimAdaptRefStatistics first = grid.refine(indicator, criteria);
  BOOST_CHECK_EQUAL(indicator.nComputed, first.initialBatchSize + first.addedTensorGrids);
  // The second call's initial batch (the grid's maximal multi-indices, the root) is cached
  const size_t computedBefore = indicator.nComputed;
  const DimAdaptRefStatistics second = grid.refine(indicator, criteria);
  BOOST_CHECK(!second.indicatorReset);
  BOOST_CHECK_EQUAL(indicator.nClears, 0U);
  BOOST_CHECK_GT(second.initialBatchSize, 0U);
  BOOST_CHECK_EQUAL(indicator.nComputed - computedBefore, second.addedTensorGrids);
  BOOST_CHECK_GT(second.indicatorMemoryBytes, 0U);
  // A further call matches the reference from the grown grid
  refineAndCompare(grid, criteria, CC_B1);
}

// Many calls of different sizes (one multi-index to thousands; the grid crosses the thresholds of
// the parallel passes of its sort): after every call the grid equals a fresh grid of its set (the
// sequence, i.e. the canonical order, and the coefficients); a call that adds nothing keeps it.
BOOST_AUTO_TEST_CASE(step_wise_calls_equal_fresh_grids) {
  for (const size_t nDim : {2, 7}) {
    BOOST_TEST_CONTEXT("d" << nDim) {
      SparseGrid grid = rootGrid(nDim, CC_B1);
      SyntheticIndicator indicator;
      for (const size_t step : {1, 3, 0, 40, 1, 700, 2, 5000, 6000}) {
        DimAdaptRefCriteria criteria;
        criteria.maxBulk = 16;
        criteria.maxTensorGrids = step;
        criteria.maxLevel = {nDim == 2 ? LvlType{12} : LvlType{6}};  // point counts fit size_t
        const sgpp::combigrid::LvlMIVec before(grid.getTensorGridMIs());
        const DimAdaptRefStatistics stats = grid.refine(indicator, criteria);
        if (stats.addedTensorGrids == 0) {
          BOOST_CHECK(grid.getTensorGridMIs() == before.getView());
          continue;
        }
        MIVecSGGenInstr genInstr(toMIVec(closureOf(grid), nDim));
        configure(genInstr, CC_B1);
        const SparseGrid fresh(genInstr);
        BOOST_CHECK(grid == fresh);
        BOOST_CHECK(std::ranges::equal(grid.getCoefficients(), fresh.getCoefficients()));
      }
      BOOST_TEST_MESSAGE("d" << nDim << ": " << grid.nTG(sgpp::combigrid::TGSelection::All)
                             << " multi-indices");
    }
  }
}

BOOST_AUTO_TEST_CASE(explicit_max_bulk_is_thread_count_independent) {
  std::set<MI> sets[2];
  for (const int nThreads : {1, 16}) {
    const ThreadCount threads(nThreads);
    DimAdaptRefCriteria criteria;
    criteria.maxBulk = 8;
    criteria.maxEvaluations = 50000;
    SparseGrid grid = rootGrid(8, Settings{sgpp::combigrid::getEquidistantNodes(), 0, true});
    SyntheticIndicator indicator;
    grid.refine(indicator, criteria);
    sets[nThreads == 1 ? 0 : 1] = closureOf(grid);
  }
  BOOST_CHECK(sets[0] == sets[1]);
}

BOOST_AUTO_TEST_CASE(max_seconds_zero_adds_nothing) {
  SparseGrid grid = rootGrid(3, CC_B1);
  SyntheticIndicator indicator;
  DimAdaptRefCriteria criteria;
  criteria.maxSeconds = 0.0;
  const DimAdaptRefStatistics stats = grid.refine(indicator, criteria);
  BOOST_CHECK(stats.stopReason == DimAdaptRefStopReason::MaxSeconds);
  BOOST_CHECK_EQUAL(stats.addedTensorGrids, 0U);
  BOOST_CHECK_EQUAL(grid.nTG(), 1U);
}

// Node lines never move: the spans of the (dimension, level) pairs the grid keeps stay valid
// through a refinement, with new levels (unbounded) and without (maxLevel = the current maxima).
BOOST_AUTO_TEST_CASE(node_spans_of_kept_levels_stay_valid) {
  const Settings nonUnit{sgpp::combigrid::getClenshawCurtisNodes(), 1, false};
  for (const bool newLevels : {true, false}) {
    BOOST_TEST_CONTEXT("new levels " << newLevels) {
      CompleteSGGenInstr genInstr(2, 3);
      configure(genInstr, nonUnit);
      SparseGrid grid(genInstr);
      std::vector<const double*> unit, domain;
      std::vector<sgpp::combigrid::LvlType> maxLvls;
      for (size_t k = 0; k < 3; k++) {
        maxLvls.push_back(grid.maxLvl(k));
        for (sgpp::combigrid::LvlType l = 0; l <= grid.maxLvl(k); l++) {
          unit.push_back(grid.getUnitNodes(k, l).data());
          domain.push_back(grid.getDomainNodes(k, l).data());
        }
      }
      SyntheticIndicator indicator;
      DimAdaptRefCriteria criteria;
      criteria.maxBulk = 4;
      criteria.maxTensorGrids = 12;
      if (!newLevels) criteria.maxLevel = {2};
      const DimAdaptRefStatistics stats = grid.refine(indicator, criteria);
      BOOST_CHECK_GT(stats.addedTensorGrids, 0U);
      size_t pos = 0;
      bool grown = false;
      for (size_t k = 0; k < 3; k++) {
        grown = grown || grid.maxLvl(k) > maxLvls[k];
        for (sgpp::combigrid::LvlType l = 0; l <= maxLvls[k]; l++, pos++) {
          BOOST_CHECK_EQUAL(grid.getUnitNodes(k, l).data(), unit[pos]);
          BOOST_CHECK_EQUAL(grid.getDomainNodes(k, l).data(), domain[pos]);
        }
      }
      BOOST_CHECK_EQUAL(grown, newLevels);
      checkEqualsFreshGrid(grid, nonUnit);
    }
  }
}

// The grid hands its nodes to the engine, which extends them with the closure: every call sees
// the point counts of all multi-indices (checked by the indicator at the start of each call), the
// grid's nodes cover exactly the closure's levels afterwards, and the grid equals a fresh grid of
// the same set after every call.
BOOST_AUTO_TEST_CASE(grid_hands_its_nodes_to_the_engine) {
  for (const LvlType offset : {0U, 1U}) {
    for (const size_t nDim : {1, 3}) {
      BOOST_TEST_CONTEXT("offset " << offset << ", d" << nDim) {
        const Settings settings{sgpp::combigrid::getClenshawCurtisNodes(), offset, false};
        SparseGrid grid = rootGrid(nDim, settings);
        SyntheticIndicator indicator;
        indicator.checkContext = true;
        DimAdaptRefCriteria criteria;
        criteria.maxBulk = 2;
        criteria.maxTensorGrids = 6;
        criteria.maxLevel = {6};
        for (int call = 0; call < 4; call++) {
          grid.refine(indicator, criteria);
          const sgpp::combigrid::CTCoeffMIClosure& closure = grid.getCTCoeffMIClosure();
          for (size_t k = 0; k < nDim; k++) {
            BOOST_CHECK_EQUAL(grid.getSGNodeHandler().maxLvl(k), closure.maxLvl(k));
          }
          checkEqualsFreshGrid(grid, settings);
        }
        BOOST_CHECK_EQUAL(indicator.nBegin, 4U);
      }
    }
  }
}

// A tensor grid with more than 2^64 points (d = 50, boundary nodes from level 0: 3^50): the
// refinement's point counts saturate (the indicator sees the largest size_t, the requested points
// saturate and stop the call at the next candidate).
BOOST_AUTO_TEST_CASE(huge_tensor_grids_get_saturated_point_counts) {
  class Recorder : public SyntheticIndicator {
   public:
    void computeBatch(const DimAdaptRefContext& context, const DimAdaptRefBatch& batch) override {
      for (const size_t idx : batch.mis) nGP.push_back(context.nGP[idx]);
      SyntheticIndicator::computeBatch(context, batch);
    }
    std::vector<size_t> nGP;
  };
  SparseGrid grid = rootGrid(50, {sgpp::combigrid::getClenshawCurtisNodes(), 0, true});
  Recorder indicator;
  DimAdaptRefCriteria criteria;
  criteria.maxBulk = 1;
  criteria.maxLevel.assign(50, 0);
  criteria.maxLevel[0] = 2;  // one candidate per round: (1, 0, ...), then (2, 0, ...)
  const DimAdaptRefStatistics stats = grid.refine(indicator, criteria);
  BOOST_CHECK_EQUAL(stats.addedTensorGrids, 1U);
  BOOST_CHECK(stats.stopReason == DimAdaptRefStopReason::MaxEvaluations);
  BOOST_CHECK_EQUAL(stats.requestedPoints, std::numeric_limits<size_t>::max());
  BOOST_REQUIRE(!indicator.nGP.empty());
  for (const size_t nGP : indicator.nGP) {
    BOOST_CHECK_EQUAL(nGP, std::numeric_limits<size_t>::max());
  }
}

// d = 39, boundary nodes from level 0, dimension 0 up to level 2: products just below 2^64 (up
// to 9 * 3^38) are exact (the indicator checks them against the tensor grids).
BOOST_AUTO_TEST_CASE(point_counts_just_below_the_overflow_are_exact) {
  const Settings settings{sgpp::combigrid::getClenshawCurtisNodes(), 0, true};
  SparseGrid grid = rootGrid(39, settings);
  SyntheticIndicator indicator;
  indicator.checkContext = true;
  DimAdaptRefCriteria criteria;
  criteria.maxBulk = 1;
  criteria.maxTensorGrids = 1;
  criteria.maxLevel.assign(39, 0);
  criteria.maxLevel[0] = 2;
  for (int call = 0; call < 2; call++) grid.refine(indicator, criteria);
  BOOST_CHECK_EQUAL(indicator.nBegin, 2U);
  BOOST_CHECK_EQUAL(grid.getCTCoeffMIClosure().size(), 3U);
  // Structure only (no operators: 3^39 points)
  MIVecSGGenInstr genInstr(toMIVec(closureOf(grid), grid.nDim()));
  configure(genInstr, settings);
  BOOST_CHECK(grid == SparseGrid(genInstr));
}

BOOST_AUTO_TEST_CASE(engine_keeps_every_multi_index_for_whole_set_grids) {
  CompleteSGGenInstr genInstr(2, 3);
  configure(genInstr, CC_B1);
  const DeltasSparseGrid grid(genInstr);
  SyntheticIndicator indicator;
  DimAdaptRefCriteria criteria;
  criteria.maxBulk = 4;
  criteria.maxTensorGrids = 25;
  sgpp::combigrid::CTCoeffMIClosure closure = grid.getCTCoeffMIClosure();
  // The regular nodes of the set (the grid's are delta nodes)
  sgpp::combigrid::misc::SGNodeHandler nodes(grid.getNodeStorage(), /*deltaNodes=*/false);
  const DimAdaptRefStatistics stats =
      sgpp::combigrid::tools::dim_adapt_ref::DimAdaptRefEngine(grid.getCoreAttributes(), closure,
                                                               nodes, indicator, criteria)
          .run();
  const sgpp::combigrid::LvlMIVecView mis = closure.getMIs();
  BOOST_CHECK_EQUAL(mis.size(), grid.nTG() + stats.addedTensorGrids);
  BOOST_CHECK(mis.isDownwardsClosed());
  BOOST_CHECK(std::ranges::equal(closure.getCoefficients(), ct_coeff_test_oracle::ctCoeffsOf(mis)));
  // The same set as for a SparseGrid of the same start
  SparseGrid sg(genInstr);
  SyntheticIndicator sgIndicator;
  sg.refine(sgIndicator, criteria);
  std::set<MI> dsgSet;
  for (size_t i = 0; i < mis.size(); i++) dsgSet.insert(MI(mis[i].data(), mis[i].data() + 3));
  BOOST_CHECK(closureOf(sg) == dsgSet);
}

BOOST_AUTO_TEST_SUITE_END()
