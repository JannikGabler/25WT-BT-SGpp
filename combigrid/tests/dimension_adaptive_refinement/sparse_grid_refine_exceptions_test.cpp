// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file sparse_grid_refine_exceptions_test.cpp
 * @brief Boost.Test cases for the failure paths of @c SparseGrid::refine: inconsistent criteria
 * and empty-bound criteria are rejected; the grid is unchanged when the indicator throws (also
 * inside its parallel batch loop, at 1 and 16 threads), returns NaN, or the node generation
 * throws (at the start or in a later round); the indicator drops its data when the grid's core
 * attributes change.
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/tools/context.hpp>
#include <boost/test/unit_test.hpp>

#include <atomic>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_criteria.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_statistics.hpp>
#include <sgpp/combigrid/functions/level_to_grid_point_count_functions/level_to_grid_point_count_functions.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/node_families/equidistant_nodes.hpp>
#include <sgpp/combigrid/node_families/getter/clenshaw_curtis_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/getter/equidistant_nodes_getter.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "dim_adapt_ref_test_tools.hpp"

using sgpp::combigrid::CompleteSGGenInstr;
using sgpp::combigrid::DimAdaptRefStatistics;
using sgpp::combigrid::GPCntType;
using sgpp::combigrid::SparseGrid;
using namespace dim_adapt_ref_test;  // NOLINT(build/namespaces)

namespace {

/// Equidistant nodes whose generation throws for more than @c throwAbove inner nodes (0: never).
class ThrowingEquidistantNodes : public sgpp::combigrid::node_families::EquidistantNodes {
 public:
  using NodeFamily::genNodesWithoutBoundary;

  void genNodesWithoutBoundary(const GPCntType nNodes, std::span<double> out) const override {
    const GPCntType limit = throwAbove.load();
    if (limit != 0 && nNodes > limit) throw std::runtime_error("node generation failed");
    EquidistantNodes::genNodesWithoutBoundary(nNodes, out);
  }

  std::atomic<GPCntType> throwAbove{0};  ///< Inner node count above which generation throws.
};

ThrowingEquidistantNodes throwingNodes;  ///< A node family singleton (its address is its key).

/// Complete grid of level @p maxLvl in @p nDim dimensions, equidistant nodes with boundary
/// offset 0 (large tensor grids already at low levels: parallel batches).
SparseGrid completeGrid(const LvlType maxLvl, const size_t nDim, const Settings& settings) {
  CompleteSGGenInstr genInstr(maxLvl, nDim);
  configure(genInstr, settings);
  return SparseGrid(genInstr);
}

const Settings EQUI_B0{sgpp::combigrid::getEquidistantNodes(), 0, true};

/// Checks that @p grid still equals a fresh grid of the same complete instruction.
void checkUnchanged(const SparseGrid& grid, const LvlType maxLvl, const Settings& settings) {
  const SparseGrid fresh = completeGrid(maxLvl, grid.nDim(), settings);
  BOOST_CHECK(grid == fresh);
}

DimAdaptRefCriteria boundedCriteria() {
  DimAdaptRefCriteria criteria;
  criteria.maxBulk = 8;
  criteria.maxEvaluations = 200000;
  return criteria;
}

}  // namespace

BOOST_AUTO_TEST_SUITE(dim_adapt_ref_sparse_grid_refine_exceptions)

BOOST_AUTO_TEST_CASE(inconsistent_criteria_are_rejected) {
  std::vector<std::pair<std::string, DimAdaptRefCriteria>> invalid;
  DimAdaptRefCriteria c = boundedCriteria();
  c.relTolerance = -1;
  invalid.emplace_back("negative tolerance", c);
  c = boundedCriteria();
  c.absTolerance = std::numeric_limits<double>::quiet_NaN();
  invalid.emplace_back("NaN tolerance", c);
  c = boundedCriteria();
  c.bulkThreshold = 1.5;
  invalid.emplace_back("bulkThreshold", c);
  c = boundedCriteria();
  c.minTensorGrids = 10;
  c.maxTensorGrids = 5;
  invalid.emplace_back("min > max", c);
  c = boundedCriteria();
  c.maxSeconds = -1;
  invalid.emplace_back("maxSeconds", c);
  c = boundedCriteria();
  c.maxLevel = {1, 2};
  invalid.emplace_back("maxLevel size", c);
  invalid.emplace_back("unbounded", DimAdaptRefCriteria());
  for (const auto& [name, criteria] : invalid) {
    BOOST_TEST_CONTEXT(name) {
      SparseGrid grid = completeGrid(2, 3, EQUI_B0);
      SyntheticIndicator indicator;
      BOOST_CHECK_THROW(grid.refine(indicator, criteria), std::invalid_argument);
      checkUnchanged(grid, 2, EQUI_B0);
      BOOST_CHECK_EQUAL(indicator.nBegin, 0U);
    }
  }
  // A tolerance needs error contributions; budgets do not
  SparseGrid grid = completeGrid(1, 3, EQUI_B0);
  SyntheticIndicator noErrors(0);
  DimAdaptRefCriteria criteria;
  criteria.relTolerance = 1e-3;
  BOOST_CHECK_THROW(grid.refine(noErrors, criteria), std::invalid_argument);
  criteria.relTolerance = 0.0;
  criteria.maxTensorGrids = 10;
  BOOST_CHECK_NO_THROW(grid.refine(noErrors, criteria));
}

BOOST_AUTO_TEST_CASE(grid_unchanged_when_the_indicator_throws) {
  for (const int nThreads : {1, 16}) {
    const ThreadCount threads(nThreads);
    // In the initial batch (6 active multi-indices, 7290 points: a parallel batch) and in a
    // later round (forward neighbours of the root)
    for (const auto& [maxLvl, throwAt] : {std::pair<LvlType, MI>{1, {0, 0, 1, 0, 0, 0}},
                                          std::pair<LvlType, MI>{0, {0, 0, 0, 1, 0, 0}},
                                          std::pair<LvlType, MI>{1, {0, 0, 2, 0, 0, 0}}}) {
      BOOST_TEST_CONTEXT(nThreads << " threads, maxLvl " << maxLvl) {
        SparseGrid grid = completeGrid(maxLvl, 6, EQUI_B0);
        SyntheticIndicator indicator;
        indicator.throwAt = throwAt;
        try {
          grid.refine(indicator, boundedCriteria());
          BOOST_ERROR("no exception");
        } catch (const std::runtime_error& e) {
          BOOST_CHECK_EQUAL(std::string(e.what()), "synthetic indicator failure");
        }
        checkUnchanged(grid, maxLvl, EQUI_B0);
        BOOST_CHECK_EQUAL(indicator.nEnd, 0U);
        // The grid can be refined afterwards
        indicator.throwAt.reset();
        BOOST_CHECK_NO_THROW(grid.refine(indicator, boundedCriteria()));
        BOOST_CHECK_GT(grid.nTG(), 1U);
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(grid_unchanged_when_the_indicator_returns_nan) {
  SparseGrid grid = completeGrid(1, 3, EQUI_B0);
  SyntheticIndicator indicator;
  indicator.nanAt = MI{0, 2, 0};
  BOOST_CHECK_THROW(grid.refine(indicator, boundedCriteria()), std::runtime_error);
  checkUnchanged(grid, 1, EQUI_B0);
}

BOOST_AUTO_TEST_CASE(grid_unchanged_when_the_node_generation_throws) {
  const Settings throwing{&throwingNodes, 1, true};
  // Level 1 has 3 inner nodes, level 2 has 7: the nodes of the first round's new level 2 throw
  throwingNodes.throwAbove = 0;
  SparseGrid grid = completeGrid(1, 2, throwing);
  throwingNodes.throwAbove = 3;
  SyntheticIndicator indicator;
  BOOST_CHECK_THROW(grid.refine(indicator, boundedCriteria()), std::runtime_error);
  BOOST_CHECK_EQUAL(indicator.nBegin, 1U);
  BOOST_CHECK_EQUAL(indicator.nEnd, 0U);
  throwingNodes.throwAbove = 0;
  checkUnchanged(grid, 1, throwing);

  // A root-only grid: level 1 fits, the nodes of the second round's new level 2 throw
  throwingNodes.throwAbove = 0;
  SparseGrid root = completeGrid(0, 2, throwing);
  throwingNodes.throwAbove = 3;
  SyntheticIndicator rootIndicator;
  BOOST_CHECK_THROW(root.refine(rootIndicator, boundedCriteria()), std::runtime_error);
  BOOST_CHECK_EQUAL(rootIndicator.nBegin, 1U);
  BOOST_CHECK_EQUAL(rootIndicator.nEnd, 0U);
  throwingNodes.throwAbove = 0;
  checkUnchanged(root, 0, throwing);
}

BOOST_AUTO_TEST_CASE(indicator_drops_its_data_when_the_core_attributes_change) {
  SyntheticIndicator indicator;
  SparseGrid unit = completeGrid(1, 3, EQUI_B0);
  DimAdaptRefStatistics stats = unit.refine(indicator, boundedCriteria());
  BOOST_CHECK(!stats.indicatorReset);  // first call
  SparseGrid sameAttributes = completeGrid(1, 3, EQUI_B0);
  stats = sameAttributes.refine(indicator, boundedCriteria());
  BOOST_CHECK(!stats.indicatorReset);
  BOOST_CHECK_EQUAL(indicator.nClears, 0U);

  const Settings shifted{sgpp::combigrid::getEquidistantNodes(), 0, false};
  SparseGrid other = completeGrid(1, 3, shifted);
  const size_t computedBefore = indicator.nComputed;
  stats = other.refine(indicator, boundedCriteria());
  BOOST_CHECK(stats.indicatorReset);
  BOOST_CHECK_EQUAL(indicator.nClears, 1U);
  BOOST_CHECK_EQUAL(indicator.nComputed - computedBefore,
                    stats.initialBatchSize + stats.addedTensorGrids);
}

BOOST_AUTO_TEST_SUITE_END()
