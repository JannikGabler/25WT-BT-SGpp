// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file complete_sparse_grid_generation_team_size_test.cpp
 * @brief Boost.Test cases checking that the closure of a @c CompleteSGGenInstr (multi-indices with
 * coefficients) and the @c SparseGrid / @c DeltasSparseGrid built from it do not
 * depend on the OpenMP team that generates them: inside a caller's parallel region (nested
 * parallelism off or on), with inactive parallel regions (team of one thread, but the maximum
 * thread count unchanged) and at fewer threads. The reference is the generation outside any
 * parallel region with the default thread count; equality includes the order of the
 * multi-indices (the generator's order, and the grids' own canonical order of the same sets).
 *
 * The cases are portable: on a machine with one thread or without nested parallelism they compare
 * serial generations.
 */

#define BOOST_TEST_DYN_LINK

#include <omp.h>

#include <boost/test/tools/context.hpp>
#include <boost/test/unit_test.hpp>

#include <algorithm>
#include <cstddef>
#include <optional>
#include <sgpp/combigrid/functions/level_to_grid_point_count_functions/level_to_grid_point_count_functions.hpp>
#include <sgpp/combigrid/grids/deltas_sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/multiindices/ct_coeff_mi_closure.hpp>
#include <sgpp/combigrid/multiindices/multiindex_vector.hpp>
#include <sgpp/combigrid/node_families/getter/clenshaw_curtis_nodes_getter.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <utility>
#include <vector>

using namespace sgpp::combigrid;

namespace {

/// Everything a complete sparse grid generation produces, in the produced order.
struct Generated {
  CTCoeffMIClosure closure;
  LvlMIVec gridLevels;
  std::vector<CTCoeffType> gridCoeffs;
  LvlMIVec deltasGridLevels;
};

struct Config {
  LvlType maxLvl;
  size_t nDim;
};

/// Small, one-dimensional, below and above the parallelization threshold (1000 multi-indices).
const std::vector<Config> CONFIGS{{0, 1}, {7, 1},  {0, 3}, {3, 2}, {6, 4},
                                  {8, 6}, {20, 2}, {9, 5}, {12, 6}};

std::vector<CTCoeffType> toVector(const std::span<const CTCoeffType> values) {
  return {values.begin(), values.end()};
}

Generated generate(const Config& config) {
  CompleteSGGenInstr genInstr(config.maxLvl, config.nDim);
  genInstr.setNodeFamily(getClenshawCurtisNodes());
  genInstr.setLvl2GPCntFunc(doublingLvl2GPCntFunction);
  genInstr.setBoundaryLevelOffset(1);

  const SparseGrid sparseGrid(genInstr);
  const DeltasSparseGrid deltasSparseGrid(genInstr);

  return {genInstr.genCTCoeffMIClosure(), LvlMIVec(sparseGrid.getTensorGridMIs()),
          toVector(sparseGrid.getCoefficients()), LvlMIVec(deltasSparseGrid.getTensorGridMIs())};
}

/// The (multi-index, coefficient) pairs of @p levels / @p coeffs, sorted (set comparison).
std::vector<std::pair<std::vector<LvlType>, CTCoeffType>> sortedPairs(
    const LvlMIVec& levels, const std::span<const CTCoeffType> coeffs) {
  std::vector<std::pair<std::vector<LvlType>, CTCoeffType>> pairs;
  for (size_t i = 0; i < levels.nMI(); i++) {
    pairs.emplace_back(std::vector<LvlType>(levels[i].begin(), levels[i].end()), coeffs[i]);
  }
  std::ranges::sort(pairs);
  return pairs;
}

/// Bitwise comparison of the multi-indices of @p a and @p b, including their order.
bool sameMIVec(const LvlMIVec& a, const LvlMIVec& b) {
  if (a.nMI() != b.nMI() || a.nDim() != b.nDim()) return false;

  for (size_t miIdx = 0; miIdx < a.nMI(); miIdx++) {
    for (size_t dim = 0; dim < a.nDim(); dim++) {
      if (a(miIdx, dim) != b(miIdx, dim)) return false;
    }
  }

  return true;
}

void checkSame(const Generated& actual, const Generated& expected) {
  BOOST_CHECK(actual.closure == expected.closure);  // Sequence of multi-indices and coefficients
  BOOST_CHECK(sameMIVec(actual.gridLevels, expected.gridLevels));
  BOOST_CHECK(actual.gridCoeffs == expected.gridCoeffs);
  BOOST_CHECK(sameMIVec(actual.deltasGridLevels, expected.deltasGridLevels));
}

/**
 * Every thread of a team of (requested) two threads generates the grids of @p config
 * concurrently; the results are checked after the region (Boost.Test is not thread-safe).
 */
void checkGenerationInsideParallelRegion(const Config& config, const Generated& expected) {
  std::vector<std::optional<Generated>> perThread(2);

#pragma omp parallel num_threads(2)
  perThread[static_cast<size_t>(omp_get_thread_num())] = generate(config);

  BOOST_REQUIRE(perThread[0].has_value());
  for (const std::optional<Generated>& generated : perThread) {
    if (generated.has_value()) checkSame(*generated, expected);
  }
}

/// Restores the OpenMP settings this file changes when it goes out of scope.
class OmpSettingsGuard {
 public:
  OmpSettingsGuard()
      : maxThreads_(omp_get_max_threads()), maxActiveLevels_(omp_get_max_active_levels()) {}
  ~OmpSettingsGuard() {
    omp_set_num_threads(maxThreads_);
    omp_set_max_active_levels(maxActiveLevels_);
  }
  OmpSettingsGuard(const OmpSettingsGuard&) = delete;
  OmpSettingsGuard& operator=(const OmpSettingsGuard&) = delete;

 private:
  int maxThreads_;
  int maxActiveLevels_;
};

}  // namespace

BOOST_AUTO_TEST_SUITE(complete_sparse_grid_generation_team_size)

BOOST_AUTO_TEST_CASE(Grids_Hold_The_Generated_Sets) {
  // The grids sort their tensor grids (SparseGridBase): the same sets as the generator's output
  for (const Config& config : CONFIGS) {
    BOOST_TEST_CONTEXT("Max. level " << config.maxLvl << ", nDim " << config.nDim) {
      const Generated generated = generate(config);
      const CTCoeffMIClosure& closure = generated.closure;
      LvlMIVec nonZero(config.nDim, 0);
      std::vector<CTCoeffType> nonZeroCoeffs;
      for (size_t idx = 0; idx < closure.size(); idx++) {
        if (closure.getCoefficient(idx) == 0) continue;
        nonZero.push_back(closure.getMI(idx));
        nonZeroCoeffs.push_back(closure.getCoefficient(idx));
      }
      BOOST_CHECK(sortedPairs(generated.gridLevels, generated.gridCoeffs) ==
                  sortedPairs(nonZero, nonZeroCoeffs));
      const std::vector<CTCoeffType> noCoeffs(closure.size(), 0);  // Levels only
      BOOST_CHECK(sortedPairs(generated.deltasGridLevels, noCoeffs) ==
                  sortedPairs(LvlMIVec(closure.getMIs()), noCoeffs));
    }
  }
}

BOOST_AUTO_TEST_CASE(Generation_Inside_Parallel_Region_Equals_Outside) {
  const OmpSettingsGuard guard;
  omp_set_max_active_levels(1);  // Nested parallelism off: the generation's team has one thread

  for (const Config& config : CONFIGS) {
    BOOST_TEST_CONTEXT("Max. level " << config.maxLvl << ", nDim " << config.nDim) {
      checkGenerationInsideParallelRegion(config, generate(config));
    }
  }
}

BOOST_AUTO_TEST_CASE(Generation_Inside_Nested_Parallel_Region_Equals_Outside) {
  const OmpSettingsGuard guard;
  const Config config{12, 6};
  const Generated expected = generate(config);
  omp_set_max_active_levels(2);  // A nested team of up to the default thread count

  checkGenerationInsideParallelRegion(config, expected);
}

BOOST_AUTO_TEST_CASE(Generation_With_Inactive_Parallel_Regions_Equals_Default) {
  // Every parallel region gets one thread while omp_get_max_threads() stays unchanged: more
  // partitions than threads outside of any parallel region
  const OmpSettingsGuard guard;
  std::vector<Generated> expected;
  for (const Config& config : CONFIGS) expected.push_back(generate(config));

  omp_set_max_active_levels(0);

  for (size_t i = 0; i < CONFIGS.size(); i++) {
    BOOST_TEST_CONTEXT("Max. level " << CONFIGS[i].maxLvl << ", nDim " << CONFIGS[i].nDim) {
      checkSame(generate(CONFIGS[i]), expected[i]);
    }
  }
}

BOOST_AUTO_TEST_CASE(Generation_At_Fewer_Threads_Equals_Default) {
  const OmpSettingsGuard guard;
  const Config config{12, 6};
  const Generated expected = generate(config);

  for (const int nThreads : {1, 2, 3}) {
    BOOST_TEST_CONTEXT("Threads " << nThreads) {
      omp_set_num_threads(nThreads);
      checkSame(generate(config), expected);
    }
  }
}

BOOST_AUTO_TEST_SUITE_END()
