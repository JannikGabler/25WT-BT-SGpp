// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file mi_downwards_closure_construction_test.cpp
 * @brief Boost.Test cases for the constructors of @c MIDownwardsClosure from a multi-index list:
 * the closure (set) against a brute-force closure, the documented order (the distinct inputs in
 * the order of their first occurrence, then the added backward neighbours), the per-dimension
 * maxima and level sums (also at several thread counts), and lists closed already.
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/unit_test.hpp>

#include <omp.h>

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <set>
#include <sgpp/base/tools/RandomNumberGenerator.hpp>
#include <sgpp/combigrid/constants.hpp>
#include <sgpp/combigrid/multiindices/mi_downwards_closure.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <string>
#include <utility>
#include <vector>

#include "mi_closure_test_tools.hpp"

using sgpp::combigrid::CompleteSGGenInstr;
using sgpp::combigrid::LvlMIVecView;
using sgpp::combigrid::MIDownwardsClosure;
using namespace mi_closure_test;  // NOLINT(build/namespaces)

namespace {

/// Deterministic pseudo-random numbers (splitmix64) for fixed, platform-independent test sets.
class SplitMix64 {
 public:
  explicit SplitMix64(const uint64_t seed) : state(seed) {}

  uint64_t next() {
    uint64_t z = (state += 0x9e3779b97f4a7c15ULL);
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
    z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
    return z ^ (z >> 31);
  }

  size_t index(const size_t n) { return static_cast<size_t>(next() % n); }

 private:
  uint64_t state;
};

/// Uniformly random MIs with entries in [0, maxVal].
LvlMIVec uniformMIs(const size_t nDim, const size_t nMI, const LvlType maxVal,
                    const uint64_t seed) {
  SplitMix64 rng(seed);
  LvlMIVec mis(nDim, nMI);
  for (size_t miIdx = 0; miIdx < nMI; miIdx++) {
    for (size_t dim = 0; dim < nDim; dim++) {
      mis(miIdx, dim) = static_cast<LvlType>(rng.index(maxVal + 1));
    }
  }
  return mis;
}

/**
 * Anisotropic, sparse MIs as in the perf suite: 1-norm at most @p maxSum, dimension k is
 * incremented with a probability that decreases with k.
 */
LvlMIVec anisotropicMIs(const size_t nDim, const size_t nMI, const LvlType maxSum,
                        const uint64_t seed) {
  SplitMix64 rng(seed);
  LvlMIVec mis(nDim, nMI);
  for (size_t miIdx = 0; miIdx < nMI; miIdx++) {
    const size_t sum = rng.index(maxSum + 1);
    for (size_t unit = 0; unit < sum; unit++) {
      size_t dim = 0;
      while (dim + 1 < nDim && rng.index(5) < 3) {
        dim += 1 + rng.index(2);
      }
      mis(miIdx, std::min(dim, nDim - 1))++;
    }
  }
  return mis;
}

/// Checks the per-dimension maxima and the level sums of @p closure against brute force.
void checkMaxLvlsAndLvlSums(const MIDownwardsClosure& closure) {
  BOOST_REQUIRE_EQUAL(closure.getLvlSums().size(), closure.size());
  std::vector<LvlType> maxLvls(closure.nDim(), 0);
  for (size_t idx = 0; idx < closure.size(); idx++) {
    LvlType sum = 0;
    for (size_t dim = 0; dim < closure.nDim(); dim++) {
      maxLvls[dim] = std::max(maxLvls[dim], closure.getMI(idx)[dim]);
      sum += closure.getMI(idx)[dim];
    }
    BOOST_CHECK_EQUAL(closure.getLvlSum(idx), sum);
  }
  BOOST_CHECK(std::ranges::equal(closure.maxLvls(), maxLvls));
}

/// Checks the closure of @p input: the set (brute force), no duplicates, its order (the distinct
/// inputs first, in the order of their first occurrence), closedness, maxima and level sums.
void checkClosure(const LvlMIVec& input) {
  const MIDownwardsClosure closure(input);
  const std::set<MI> expected = bruteForceClosure(input.getView());

  BOOST_REQUIRE_EQUAL(closure.nDim(), input.nDim());
  BOOST_REQUIRE_EQUAL(closure.size(), expected.size());
  BOOST_CHECK(toSet(closure.getMIs()) == expected);
  BOOST_CHECK(closure.getMIs().isDownwardsClosed());

  std::vector<MI> distinct;
  std::set<MI> seen;
  for (size_t i = 0; i < input.size(); i++) {
    if (seen.insert(toMI(input[i])).second) distinct.push_back(toMI(input[i]));
  }
  for (size_t i = 0; i < distinct.size(); i++) {
    BOOST_CHECK(closure.getMI(i) == viewOf(distinct[i]));
  }
  checkMaxLvlsAndLvlSums(closure);
}

/// Checks the closure of @p input against an explicitly given sequence.
void checkClosureEquals(const LvlMIVec& input, const std::vector<MI>& expected) {
  const MIDownwardsClosure closure(input);

  BOOST_REQUIRE_EQUAL(closure.size(), expected.size());
  for (size_t i = 0; i < expected.size(); i++) {
    BOOST_CHECK_MESSAGE(closure.getMI(i) == viewOf(expected[i]),
                        "Closure differs from the expected sequence at position " << i);
  }
  checkMaxLvlsAndLvlSums(closure);
}

}  // namespace

BOOST_AUTO_TEST_SUITE(mi_downwards_closure_construction)

/// The distinct inputs, then the missing backward neighbours in the order of the pass (multi-index
/// by multi-index, dimension by dimension, over the growing set).
BOOST_AUTO_TEST_CASE(ExplicitSequences) {
  checkClosureEquals(LvlMIVec{{1, 1}, {2, 0}}, {{1, 1}, {2, 0}, {0, 1}, {1, 0}, {0, 0}});
  checkClosureEquals(LvlMIVec{{3}, {1}}, {{3}, {1}, {2}, {0}});
  checkClosureEquals(LvlMIVec{{0, 2}}, {{0, 2}, {0, 1}, {0, 0}});
  checkClosureEquals(LvlMIVec{{1, 0}, {1, 0}, {0, 0}}, {{1, 0}, {0, 0}});
  checkClosureEquals(LvlMIVec{{0, 0, 0}}, {{0, 0, 0}});
}

BOOST_AUTO_TEST_CASE(EmptyInputKeepsDimensionality) {
  const MIDownwardsClosure closure{LvlMIVec(4, 0)};
  BOOST_CHECK_EQUAL(closure.nDim(), 4U);
  BOOST_CHECK_EQUAL(closure.size(), 0U);
  BOOST_CHECK(std::ranges::equal(closure.maxLvls(), std::vector<LvlType>(4, 0)));
  BOOST_CHECK(closure.getMIs().isDownwardsClosed());
}

BOOST_AUTO_TEST_CASE(SingleMIIsItsBox) {
  for (const LvlMIVec& input : {LvlMIVec{{2, 1, 3}}, LvlMIVec{{0, 4, 0, 1}}, LvlMIVec{{7}}}) {
    checkClosure(input);
  }
  BOOST_CHECK_EQUAL(MIDownwardsClosure(LvlMIVec{{2, 1, 3}}).size(), 3U * 2U * 4U);
}

BOOST_AUTO_TEST_CASE(Duplicates) {
  checkClosure(LvlMIVec{{1, 2}, {1, 2}, {2, 0}, {2, 0}, {0, 0}});
  checkClosure(LvlMIVec{{1, 0, 2}, {1, 0, 2}, {1, 0, 2}});
}

/// A closed list: closing adds nothing and keeps the order; taking it over as closed gives the
/// same sequence, maxima and level sums.
BOOST_AUTO_TEST_CASE(ClosedInputIsKept) {
  checkClosureEquals(LvlMIVec{{1, 1}, {0, 1}, {1, 0}, {0, 0}}, {{1, 1}, {0, 1}, {1, 0}, {0, 0}});

  for (size_t nDim = 1; nDim <= 4; nDim++) {
    BOOST_TEST_CONTEXT("Complete set, nDim = " << nDim) {
      const LvlMIVec complete(CompleteSGGenInstr(5, nDim).genCTCoeffMIClosure().getMIs());
      const MIDownwardsClosure closed(complete);
      const MIDownwardsClosure assumed(complete, /*assumeDownwardsClosed=*/true);
      BOOST_CHECK(closed.getMIs() == complete.getView());
      BOOST_CHECK(assumed == closed);
      BOOST_CHECK(std::ranges::equal(assumed.getLvlSums(), closed.getLvlSums()));
      BOOST_CHECK(std::ranges::equal(assumed.maxLvls(), closed.maxLvls()));
      checkClosure(complete);
    }
  }
}

BOOST_AUTO_TEST_CASE(RandomUniformSets) {
  uint64_t seed = 100;
  for (const size_t nDim : {1, 2, 3, 4}) {
    for (const size_t nMI : {1, 5, 50}) {
      BOOST_TEST_CONTEXT("nDim = " << nDim << ", nMI = " << nMI << ", seed = " << seed) {
        checkClosure(uniformMIs(nDim, nMI, 4, seed++));
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(RandomSparseHighDimSets) {
  // {nDim, maxSum, nMI}: sparse anisotropic sets like the mivec cases of the perf suite.
  const size_t configs[][3] = {{5, 12, 200}, {10, 9, 150}, {15, 7, 60}, {20, 6, 60}};
  for (const auto& config : configs) {
    BOOST_TEST_CONTEXT("nDim = " << config[0] << ", maxSum = " << config[1]
                                 << ", nMI = " << config[2]) {
      checkClosure(
          anisotropicMIs(config[0], config[2], static_cast<LvlType>(config[1]), 2000 + config[0]));
    }
  }
}

BOOST_AUTO_TEST_CASE(RandomTimeSeededSet) {
  sgpp::base::RandomNumberGenerator& randGen = sgpp::base::RandomNumberGenerator::getInstance();
  randGen.setSeed();
  BOOST_TEST_CONTEXT("Seed: " + std::to_string(randGen.getSeed())) {
    const size_t nDim = 1 + randGen.getUniformIndexRN(12);
    const size_t nMI = 1 + randGen.getUniformIndexRN(100);
    const auto maxSum = static_cast<LvlType>(randGen.getUniformIndexRN(9));
    const uint64_t seed = randGen.getUniformIndexRN(1000000);
    BOOST_TEST_CONTEXT("nDim = " << nDim << ", nMI = " << nMI << ", maxSum = " << maxSum) {
      checkClosure(anisotropicMIs(nDim, nMI, maxSum, seed));
    }
  }
}

/// The maxima and level sums of sets below and above the parallel threshold, at several thread
/// counts.
BOOST_AUTO_TEST_CASE(MaxLvlsAndLvlSumsIndependentOfThreadCount) {
  const size_t threshold = sgpp::combigrid::constants::sparse_grid_storage::MIN_TG_FOR_CONCURRENCY;
  const int maxThreads = omp_get_max_threads();
  for (const auto& [maxLvl, nDim] : {std::pair<LvlType, size_t>{4, 6}, {12, 6}}) {
    const LvlMIVec complete(CompleteSGGenInstr(maxLvl, nDim).genCTCoeffMIClosure().getMIs());
    BOOST_TEST_CONTEXT(complete.size() << " multi-indices, threshold " << threshold) {
      BOOST_CHECK((complete.size() < threshold) == (maxLvl == 4));

      omp_set_num_threads(1);
      const MIDownwardsClosure serial(complete, /*assumeDownwardsClosed=*/true);
      omp_set_num_threads(3);
      const MIDownwardsClosure three(complete, /*assumeDownwardsClosed=*/true);
      omp_set_num_threads(maxThreads);
      const MIDownwardsClosure all(complete, /*assumeDownwardsClosed=*/true);

      checkMaxLvlsAndLvlSums(serial);
      for (const MIDownwardsClosure* other : {&three, &all}) {
        BOOST_CHECK(std::ranges::equal(other->maxLvls(), serial.maxLvls()));
        BOOST_CHECK(std::ranges::equal(other->getLvlSums(), serial.getLvlSums()));
      }
    }
  }
}

BOOST_AUTO_TEST_SUITE_END()
