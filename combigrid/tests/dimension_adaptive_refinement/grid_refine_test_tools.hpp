// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file grid_refine_test_tools.hpp
 * @brief Helpers of the refine tests shared by both grid types (@c SparseGrid,
 * @c DeltasSparseGrid): a root grid, the check against a fresh grid of the same set (sequence,
 * nodes, operator results bitwise), the comparison of one refine call with the naive reference
 * and the criteria variants.
 */
#pragma once

#include <boost/test/unit_test.hpp>

#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <set>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_criteria.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_statistics.hpp>
#include <sgpp/combigrid/functions/source_functions/source_function.hpp>
#include <sgpp/combigrid/grids/deltas_sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/node_families/clenshaw_curtis_nodes.hpp>
#include <sgpp/combigrid/operators/global_interpolation/deltas_sparse_grid_global_interpolation.hpp>
#include <sgpp/combigrid/operators/global_interpolation/global_interpolation.hpp>
#include <sgpp/combigrid/operators/linear_interpolation/deltas_sparse_grid_linear_interpolation.hpp>
#include <sgpp/combigrid/operators/linear_interpolation/linear_interpolation.hpp>
#include <sgpp/combigrid/operators/quadrature/deltas_sparse_grid_quadrature.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/multiindex_vector_sparse_grid_generation_instruction.hpp>
#include <string>
#include <utility>
#include <vector>

#include "dim_adapt_ref_test_tools.hpp"

namespace dim_adapt_ref_test {

using sgpp::combigrid::DimAdaptRefStatistics;

/// Clenshaw-Curtis nodes, boundary level offset 1, unit domain.
inline const Settings CC_B1{sgpp::combigrid::ClenshawCurtisNodes(), 1, true};

inline double testFunc(const sgpp::base::DataVector& x) {
  double value = 1.0;
  for (size_t k = 0; k < x.size(); k++) value *= std::exp(0.3 * x[k]) + 0.2 * x[k] * x[k];
  return value;
}

inline uint64_t bits(const double value) { return std::bit_cast<uint64_t>(value); }

/// Bit patterns of quadrature, global and (up to d = 10: its corners grow as 2^d) multilinear
/// interpolation on @p grid.
template <typename Grid>
std::vector<uint64_t> operatorResults(const Grid& grid) {
  const sgpp::combigrid::SourceFunc func(testFunc);
  sgpp::base::DataVector point(grid.nDim());
  for (size_t k = 0; k < grid.nDim(); k++) {
    point[k] = grid.getDomainNodes(k, 0).front() + 0.07 * static_cast<double>(k + 1) + 0.03;
  }
  std::vector<uint64_t> results{bits(sgpp::combigrid::quadrature(func, grid)),
                                bits(sgpp::combigrid::interpolate(func, point, grid))};
  if (grid.nDim() <= 10) {
    results.push_back(bits(sgpp::combigrid::interpolateLinear(func, point, grid)));
  }
  return results;
}

/// A grid with only the root multi-index.
template <typename Grid>
Grid rootGrid(const size_t nDim, const Settings& settings) {
  sgpp::combigrid::CompleteSGGenInstr genInstr(0, nDim);
  configure(genInstr, settings);
  return Grid(genInstr);
}

/// A fresh grid of the same type built from the closure of @p grid.
template <typename Grid>
Grid freshGridOf(const Grid& grid, const Settings& settings) {
  sgpp::combigrid::MIVecSGGenInstr genInstr(toMIVec(closureOf(grid), grid.nDim()));
  configure(genInstr, settings);
  return Grid(genInstr);
}

/// Checks that @p grid equals a fresh grid of its closure (sequence, nodes, operators bitwise).
template <typename Grid>
void checkEqualsFreshGrid(const Grid& grid, const Settings& settings) {
  const Grid fresh = freshGridOf(grid, settings);
  BOOST_CHECK(grid == fresh);
  BOOST_CHECK(std::ranges::equal(grid.getCoefficients(), fresh.getCoefficients()));
  BOOST_CHECK(operatorResults(grid) == operatorResults(fresh));
}

/// Refines @p grid and compares everything with the reference from the same start set; the root's
/// contributions are multiplied by @p rootFactor.
template <typename Grid>
DimAdaptRefStatistics refineAndCompare(Grid& grid, const DimAdaptRefCriteria& criteria,
                                       const Settings& settings, const size_t nErr = 1,
                                       const double rootFactor = 1.0) {
  const std::set<MI> start = closureOf(grid);
  SyntheticIndicator indicator(nErr, rootFactor);
  indicator.checkContext = true;  // while the set is small
  const DimAdaptRefStatistics stats = grid.refine(indicator, criteria);
  ReferenceRefinement reference(start, criteria, criteria.maxBulk, nErr, settings.boundaryLvlOffset,
                                rootFactor);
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
  BOOST_CHECK_EQUAL(stats.relToleranceReference, expected.relToleranceReference);
  BOOST_CHECK_EQUAL(stats.addedTensorGrids, expected.set.size() - start.size());
  BOOST_CHECK_EQUAL(indicator.nBegin, 1U);
  BOOST_CHECK_EQUAL(indicator.nEnd, 1U);
  checkEqualsFreshGrid(grid, settings);
  return stats;
}

/// Criteria variants with an explicit maxBulk (thread-count independent).
inline std::vector<std::pair<std::string, DimAdaptRefCriteria>> criteriaVariants() {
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

}  // namespace dim_adapt_ref_test
