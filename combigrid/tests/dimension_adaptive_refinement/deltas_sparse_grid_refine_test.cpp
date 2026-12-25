// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file deltas_sparse_grid_refine_test.cpp
 * @brief Boost.Test cases for @c DeltasSparseGrid::refine: with a synthetic
 * indicator of known values the refined set, stop reason, counts and error estimate equal the
 * naive reference (root, complete and multi-index-vector starts, all criteria variants); the
 * refined grid equals a fresh deltas sparse grid of the same set (sequence, delta nodes, the three
 * operators bitwise) for equidistant and Clenshaw-Curtis nodes, boundary level offsets 0 / 1 / 2
 * and non-unit domains, also after every step of step-wise calls; with the built-in indicators
 * (scalar and vector-valued f) the deltas sparse grid grows the same set with the same statistics
 * and integrals as a SparseGrid (the indicators see regular tensor grids on both grid types);
 * budgets hold, an explicit maxBulk makes the result thread-count independent; a call that adds
 * tensor grids clears the cross-call operator data cache and the quadrature index rebuilt
 * afterwards equals a fresh grid's (a call that adds nothing keeps the cache); invalid criteria
 * leave the grid unchanged, an indicator exception propagates; node spans of kept levels stay
 * valid; refine dispatches through a @c SparseGridBase reference.
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/tools/context.hpp>
#include <boost/test/unit_test.hpp>

#include <algorithm>
#include <cmath>
#include <cstddef>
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
#include <sgpp/combigrid/functions/source_functions/source_function.hpp>
#include <sgpp/combigrid/functions/source_functions/vector_source_function.hpp>
#include <sgpp/combigrid/grids/deltas_sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid_base.hpp>
#include <sgpp/combigrid/grids/tensor_grid_selection.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/deltas_sparse_grid_quadrature_index.hpp>
#include <sgpp/combigrid/node_families/clenshaw_curtis_nodes.hpp>
#include <sgpp/combigrid/node_families/equidistant_nodes.hpp>
#include <sgpp/combigrid/operators/quadrature/deltas_sparse_grid_quadrature.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/multiindex_vector_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <stdexcept>
#include <vector>

#include "dim_adapt_ref_test_tools.hpp"
#include "grid_refine_test_tools.hpp"

using sgpp::base::DataVector;
using sgpp::combigrid::CompleteSGGenInstr;
using sgpp::combigrid::DeltasSparseGrid;
using sgpp::combigrid::DimAdaptRefCompositeProductIndicator;
using sgpp::combigrid::DimAdaptRefNewPointsIndicator;
using sgpp::combigrid::DimAdaptRefQuadGainIndicator;
using sgpp::combigrid::DimAdaptRefTGPointCountIndicator;
using sgpp::combigrid::MIVecSGGenInstr;
using sgpp::combigrid::SourceFunc;
using sgpp::combigrid::SparseGrid;
using sgpp::combigrid::TGSelection;
using sgpp::combigrid::VectorSourceFunc;
using namespace dim_adapt_ref_test;  // NOLINT(build/namespaces)

namespace {

const Settings EQUI_B0{sgpp::combigrid::EquidistantNodes(), 0, true};

/// A smooth anisotropic test function (the built-in indicators rank by its increments).
double smooth(const DataVector& x) {
  double value = 1.0;
  for (size_t k = 0; k < x.size(); k++) {
    const double w = 1.0 / static_cast<double>((k + 1) * (k + 1));
    value *= 1.0 + w * (std::exp(0.7 * x[k]) - 0.3 * x[k] * x[k]);
  }
  return value;
}

void smoothVector(const DataVector& x, std::span<double> out) {
  const double value = smooth(x);
  for (size_t m = 0; m < out.size(); m++) out[m] = value * static_cast<double>(m + 1) + x[0];
}

DimAdaptRefCriteria budget(const size_t maxEvaluations, const size_t maxBulk = 8) {
  DimAdaptRefCriteria criteria;
  criteria.maxBulk = maxBulk;
  criteria.maxEvaluations = maxEvaluations;
  return criteria;
}

/// Checks that the statistics of the two calls agree bitwise.
void checkSameStatistics(const DimAdaptRefStatistics& a, const DimAdaptRefStatistics& b) {
  BOOST_CHECK(a.stopReason == b.stopReason);
  BOOST_CHECK_EQUAL(a.addedTensorGrids, b.addedTensorGrids);
  BOOST_CHECK_EQUAL(a.requestedPoints, b.requestedPoints);
  BOOST_CHECK_EQUAL(a.rounds, b.rounds);
  BOOST_CHECK_EQUAL(a.nMI, b.nMI);
  BOOST_CHECK_EQUAL(a.nActive, b.nActive);
  BOOST_CHECK(a.errorEstimate == b.errorEstimate);
  BOOST_CHECK_EQUAL(a.maxRankingValue, b.maxRankingValue);
  BOOST_CHECK_EQUAL(a.relToleranceReference, b.relToleranceReference);
}

/// Checks that the quadrature index of @p grid equals that of a fresh grid of its set.
void checkIndexEqualsFresh(const DeltasSparseGrid& grid, const Settings& settings) {
  const DeltasSparseGrid fresh = freshGridOf(grid, settings);
  const sgpp::combigrid::misc::DSGQuadIndex index(grid), freshIndex(fresh);
  BOOST_CHECK(std::ranges::equal(index.weights1D().flat(), freshIndex.weights1D().flat()));
  BOOST_REQUIRE_EQUAL(index.coeffTrie().nDim(), freshIndex.coeffTrie().nDim());
  for (size_t depth = 0; depth < grid.nDim(); depth++) {
    BOOST_CHECK(std::ranges::equal(index.coeffTrie().nodesOfDepth(depth),
                                   freshIndex.coeffTrie().nodesOfDepth(depth)));
  }
  BOOST_CHECK(
      std::ranges::equal(index.coeffTrie().leafCoeffs(), freshIndex.coeffTrie().leafCoeffs()));
}

}  // namespace

BOOST_AUTO_TEST_SUITE(dim_adapt_ref_deltas_sparse_grid_refine)

BOOST_AUTO_TEST_CASE(matches_reference_from_root_complete_and_mivec_grids) {
  const LvlMIVec anisotropic{{0, 0, 0}, {1, 0, 0}, {2, 0, 0}, {3, 0, 0},
                             {0, 1, 0}, {1, 1, 0}, {0, 0, 1}, {0, 0, 2}};
  for (auto [name, criteria] : criteriaVariants()) {
    if (criteria.maxLevel.empty()) criteria.maxLevel = {10};
    BOOST_TEST_CONTEXT(name) {
      for (const size_t nDim : {1, 2, 3, 5}) {
        BOOST_TEST_CONTEXT("root d" << nDim) {
          DeltasSparseGrid grid = rootGrid<DeltasSparseGrid>(nDim, CC_B1);
          refineAndCompare(grid, criteria, CC_B1);
        }
      }
      BOOST_TEST_CONTEXT("complete d3 L2") {
        CompleteSGGenInstr genInstr(2, 3);
        configure(genInstr, CC_B1);
        DeltasSparseGrid grid(genInstr);
        refineAndCompare(grid, criteria, CC_B1);
      }
      BOOST_TEST_CONTEXT("mivec") {
        MIVecSGGenInstr genInstr(anisotropic);
        configure(genInstr, CC_B1);
        DeltasSparseGrid grid(genInstr);
        refineAndCompare(grid, criteria, CC_B1, 2);
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(higher_dimensions) {
  for (const size_t nDim : {10, 20, 50}) {
    BOOST_TEST_CONTEXT("d" << nDim) {
      DeltasSparseGrid grid = rootGrid<DeltasSparseGrid>(nDim, CC_B1);
      refineAndCompare(grid, budget(20000, 16), CC_B1);
    }
  }
}

BOOST_AUTO_TEST_CASE(nested_node_families_offsets_and_domains) {
  for (const NodeFamily& family :
       {sgpp::combigrid::NodeFamily(sgpp::combigrid::EquidistantNodes()),
        sgpp::combigrid::NodeFamily(sgpp::combigrid::ClenshawCurtisNodes())}) {
    for (const LvlType offset : {0U, 1U, 2U}) {
      for (const bool unit : {true, false}) {
        const Settings settings{family, offset, unit};
        BOOST_TEST_CONTEXT("offset " << offset << ", unit " << unit) {
          DeltasSparseGrid grid = rootGrid<DeltasSparseGrid>(3, settings);
          refineAndCompare(grid, budget(4000, 4), settings);
          BOOST_CHECK(grid.getSGNodeHandler().deltaNodes());
        }
      }
    }
  }
}

// The indicators see regular tensor grids on both grid types: a deltas sparse grid grows the same
// set as a SparseGrid of the same start, with the same statistics and integrals (bitwise).
BOOST_AUTO_TEST_CASE(builtin_indicators_grow_the_same_set_as_on_a_sparse_grid) {
  const SourceFunc func(smooth);
  for (const std::string kind : {"gain", "gain x new points", "gain x points"}) {
    for (const Settings& settings : {CC_B1, EQUI_B0}) {
      BOOST_TEST_CONTEXT(kind << ", offset " << settings.boundaryLvlOffset) {
        DimAdaptRefQuadGainIndicator gainSG(func), gainDSG(func);
        DimAdaptRefNewPointsIndicator newSG, newDSG;
        DimAdaptRefTGPointCountIndicator pointsSG, pointsDSG;
        const bool newPoints = kind == "gain x new points";
        DimAdaptRefCompositeProductIndicator productSG(
            gainSG, newPoints ? static_cast<DimAdaptRefIndicator&>(newSG) : pointsSG);
        DimAdaptRefCompositeProductIndicator productDSG(
            gainDSG, newPoints ? static_cast<DimAdaptRefIndicator&>(newDSG) : pointsDSG);
        DimAdaptRefIndicator& indSG =
            kind == "gain" ? static_cast<DimAdaptRefIndicator&>(gainSG) : productSG;
        DimAdaptRefIndicator& indDSG =
            kind == "gain" ? static_cast<DimAdaptRefIndicator&>(gainDSG) : productDSG;
        SparseGrid sg = rootGrid<SparseGrid>(6, settings);
        DeltasSparseGrid dsg = rootGrid<DeltasSparseGrid>(6, settings);
        for (const size_t step : {3000, 20000}) {  // two calls: the second starts from the first
          checkSameStatistics(sg.refine(indSG, budget(step)), dsg.refine(indDSG, budget(step)));
          BOOST_CHECK(closureOf(sg) == closureOf(dsg));
          BOOST_CHECK_EQUAL(bits(gainSG.getIntegral()[0]), bits(gainDSG.getIntegral()[0]));
          const double q = sgpp::combigrid::quadrature(func, dsg);
          BOOST_CHECK_SMALL(q - gainDSG.getIntegral()[0], 1e-13 * std::max(1.0, std::abs(q)));
          checkEqualsFreshGrid(dsg, settings);
        }
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(vector_valued_function_grows_the_same_set_as_on_a_sparse_grid) {
  const VectorSourceFunc func(smoothVector, 3);
  DimAdaptRefQuadGainIndicator gainSG(func), gainDSG(func);
  SparseGrid sg = rootGrid<SparseGrid>(5, CC_B1);
  DeltasSparseGrid dsg = rootGrid<DeltasSparseGrid>(5, CC_B1);
  DimAdaptRefCriteria criteria = budget(1000000);
  criteria.relTolerance = 1e-6;
  checkSameStatistics(sg.refine(gainSG, criteria), dsg.refine(gainDSG, criteria));
  BOOST_CHECK(closureOf(sg) == closureOf(dsg));
  const DataVector q = sgpp::combigrid::quadrature(func, dsg);
  BOOST_REQUIRE_EQUAL(q.size(), 3U);
  for (size_t m = 0; m < 3; m++) {
    BOOST_CHECK_EQUAL(bits(gainSG.getIntegral()[m]), bits(gainDSG.getIntegral()[m]));
    BOOST_CHECK_SMALL(q[m] - gainDSG.getIntegral()[m], 1e-13 * std::max(1.0, std::abs(q[m])));
  }
}

BOOST_AUTO_TEST_CASE(budgets_are_never_exceeded) {
  for (const size_t maxEvaluations : {0, 1, 10, 100, 1000, 5000}) {
    DeltasSparseGrid grid = rootGrid<DeltasSparseGrid>(6, CC_B1);
    const std::set<MI> before = closureOf(grid);
    SyntheticIndicator indicator;
    DimAdaptRefCriteria criteria;
    criteria.maxEvaluations = maxEvaluations;
    const DimAdaptRefStatistics stats = grid.refine(indicator, criteria);
    size_t points = 0;  // regular points of the new tensor grids, as for a SparseGrid
    for (const MI& mi : closureOf(grid)) {
      if (!before.contains(mi)) points += pointCount(mi, 1);
    }
    BOOST_CHECK_LE(stats.requestedPoints, maxEvaluations);
    BOOST_CHECK_EQUAL(stats.requestedPoints, points);
    BOOST_CHECK(stats.stopReason == DimAdaptRefStopReason::MaxEvaluations);
  }
  for (const size_t maxTensorGrids : {0, 1, 5, 17}) {
    DeltasSparseGrid grid = rootGrid<DeltasSparseGrid>(6, CC_B1);
    SyntheticIndicator indicator;
    DimAdaptRefCriteria criteria;
    criteria.maxTensorGrids = maxTensorGrids;
    const DimAdaptRefStatistics stats = grid.refine(indicator, criteria);
    BOOST_CHECK_LE(stats.addedTensorGrids, maxTensorGrids);
    BOOST_CHECK_EQUAL(grid.nTG(), 1 + stats.addedTensorGrids);
  }
}

// Calls of different sizes (one multi-index to thousands: the grid crosses the thresholds of the
// parallel passes of its update): after every call the grid equals a fresh grid of its set.
BOOST_AUTO_TEST_CASE(step_wise_calls_equal_fresh_grids) {
  for (const size_t nDim : {2, 7}) {
    BOOST_TEST_CONTEXT("d" << nDim) {
      DeltasSparseGrid grid = rootGrid<DeltasSparseGrid>(nDim, CC_B1);
      SyntheticIndicator indicator;
      for (const size_t step : {1, 3, 0, 40, 1, 700, 2, 3000}) {
        DimAdaptRefCriteria criteria;
        criteria.maxBulk = 16;
        criteria.maxTensorGrids = step;
        criteria.maxLevel = {nDim == 2 ? LvlType{12} : LvlType{6}};
        const LvlMIVec before(grid.getTensorGridMIs());
        const DimAdaptRefStatistics stats = grid.refine(indicator, criteria);
        if (stats.addedTensorGrids == 0) {
          BOOST_CHECK(grid.getTensorGridMIs() == before.getView());
          continue;
        }
        const DeltasSparseGrid fresh = freshGridOf(grid, CC_B1);
        BOOST_CHECK(grid == fresh);
        BOOST_CHECK(std::ranges::equal(grid.getCoefficients(), fresh.getCoefficients()));
      }
      checkEqualsFreshGrid(grid, CC_B1);
    }
  }
}

BOOST_AUTO_TEST_CASE(explicit_max_bulk_is_thread_count_independent) {
  const SourceFunc func(smooth);
  std::set<MI> sets[2];
  uint64_t integrals[2], quadratures[2];
  for (const int nThreads : {1, 16}) {
    const ThreadCount threads(nThreads);
    DeltasSparseGrid grid = rootGrid<DeltasSparseGrid>(8, EQUI_B0);
    DimAdaptRefQuadGainIndicator gain(func);
    grid.refine(gain, budget(200000));
    const int i = nThreads == 1 ? 0 : 1;
    sets[i] = closureOf(grid);
    integrals[i] = bits(gain.getIntegral()[0]);
    quadratures[i] = bits(sgpp::combigrid::quadrature(func, grid));
  }
  BOOST_CHECK(sets[0] == sets[1]);
  BOOST_CHECK_EQUAL(integrals[0], integrals[1]);
  BOOST_CHECK_EQUAL(quadratures[0], quadratures[1]);
}

// A call that adds tensor grids clears the cross-call operator data cache (as every closure
// change); the quadrature index rebuilt afterwards equals that of a fresh grid of the set, and so
// does the quadrature. A call that adds nothing keeps the cache.
BOOST_AUTO_TEST_CASE(cross_call_cache_is_cleared_and_the_index_rebuilt) {
  const SourceFunc func(smooth);
  for (const size_t nDim : {3, 30}) {
    BOOST_TEST_CONTEXT("d" << nDim) {
      DeltasSparseGrid grid = rootGrid<DeltasSparseGrid>(nDim, CC_B1);
      SyntheticIndicator indicator;
      for (int call = 0; call < 3; call++) {
        sgpp::combigrid::quadrature(func, grid);  // default: index kept
        BOOST_CHECK_EQUAL(grid.getCrossCallOperatorDataCacheEntries().size(), 1U);
        const DimAdaptRefStatistics stats = grid.refine(indicator, budget(5000 * (call + 1)));
        BOOST_REQUIRE_GT(stats.addedTensorGrids, 0U);
        BOOST_CHECK(grid.getCrossCallOperatorDataCacheEntries().empty());
        checkIndexEqualsFresh(grid, CC_B1);
        const DeltasSparseGrid fresh = freshGridOf(grid, CC_B1);
        BOOST_CHECK_EQUAL(bits(sgpp::combigrid::quadrature(func, grid)),
                          bits(sgpp::combigrid::quadrature(func, fresh)));
      }
      DimAdaptRefCriteria none;
      none.maxTensorGrids = 0;
      BOOST_CHECK_EQUAL(grid.refine(indicator, none).addedTensorGrids, 0U);
      BOOST_CHECK_EQUAL(grid.getCrossCallOperatorDataCacheEntries().size(), 1U);
    }
  }
}

BOOST_AUTO_TEST_CASE(invalid_criteria_leave_the_grid_unchanged) {
  CompleteSGGenInstr genInstr(2, 3);
  configure(genInstr, CC_B1);
  DeltasSparseGrid grid(genInstr);
  const DeltasSparseGrid fresh(genInstr);
  sgpp::combigrid::quadrature(SourceFunc(smooth), grid);
  SyntheticIndicator indicator;
  DimAdaptRefCriteria criteria;  // no bounding criterion
  BOOST_CHECK_THROW(grid.refine(indicator, criteria), std::invalid_argument);
  criteria.maxEvaluations = 100;
  criteria.bulkThreshold = 2.0;
  BOOST_CHECK_THROW(grid.refine(indicator, criteria), std::invalid_argument);
  BOOST_CHECK(grid == fresh);
  BOOST_CHECK_EQUAL(grid.getCrossCallOperatorDataCacheEntries().size(), 1U);
}

BOOST_AUTO_TEST_CASE(indicator_exception_propagates) {
  for (const int nThreads : {1, 16}) {
    const ThreadCount threads(nThreads);
    DeltasSparseGrid grid = rootGrid<DeltasSparseGrid>(4, CC_B1);
    SyntheticIndicator indicator;
    indicator.throwAt = MI{0, 2, 0, 0};
    BOOST_CHECK_THROW(grid.refine(indicator, budget(100000)), std::runtime_error);
    BOOST_CHECK_EQUAL(indicator.nEnd, 0U);
  }  // the grid may only be destroyed (ASan builds check it)
}

// Node lines never move: the delta node spans of the (dimension, level) pairs the grid keeps stay
// valid through a refinement.
BOOST_AUTO_TEST_CASE(node_spans_of_kept_levels_stay_valid) {
  const Settings nonUnit{sgpp::combigrid::ClenshawCurtisNodes(), 1, false};
  CompleteSGGenInstr genInstr(2, 3);
  configure(genInstr, nonUnit);
  DeltasSparseGrid grid(genInstr);
  std::vector<const double*> unit, domain;
  std::vector<LvlType> maxLvls;
  for (size_t k = 0; k < 3; k++) {
    maxLvls.push_back(grid.maxLvl(k));
    for (LvlType l = 0; l <= grid.maxLvl(k); l++) {
      unit.push_back(grid.getUnitNodes(k, l).data());
      domain.push_back(grid.getDomainNodes(k, l).data());
    }
  }
  SyntheticIndicator indicator;
  DimAdaptRefCriteria criteria;
  criteria.maxBulk = 4;
  criteria.maxTensorGrids = 12;
  BOOST_CHECK_GT(grid.refine(indicator, criteria).addedTensorGrids, 0U);
  size_t pos = 0;
  for (size_t k = 0; k < 3; k++) {
    for (LvlType l = 0; l <= maxLvls[k]; l++, pos++) {
      BOOST_CHECK_EQUAL(grid.getUnitNodes(k, l).data(), unit[pos]);
      BOOST_CHECK_EQUAL(grid.getDomainNodes(k, l).data(), domain[pos]);
    }
  }
  checkEqualsFreshGrid(grid, nonUnit);
}

BOOST_AUTO_TEST_CASE(refine_through_a_base_reference) {
  DeltasSparseGrid dsg = rootGrid<DeltasSparseGrid>(3, CC_B1);
  SparseGrid sg = rootGrid<SparseGrid>(3, CC_B1);
  for (sgpp::combigrid::SparseGridBase* grid :
       {static_cast<sgpp::combigrid::SparseGridBase*>(&dsg),
        static_cast<sgpp::combigrid::SparseGridBase*>(&sg)}) {
    SyntheticIndicator indicator;
    BOOST_CHECK_GT(grid->refine(indicator, budget(2000)).addedTensorGrids, 0U);
  }
  BOOST_CHECK(closureOf(dsg) == closureOf(sg));
  checkEqualsFreshGrid(dsg, CC_B1);
  checkEqualsFreshGrid(sg, CC_B1);
}

BOOST_AUTO_TEST_SUITE_END()
