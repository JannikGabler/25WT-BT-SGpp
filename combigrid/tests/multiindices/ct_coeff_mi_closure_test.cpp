// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file ct_coeff_mi_closure_test.cpp
 * @brief Boost.Test cases for @c CTCoeffMIClosure and its strategies: the regular strategy
 * equals the test oracle (ct_coeff_test_oracle.hpp) at the prefixes of random admissible insertion
 * sequences (d = 1 ... 50; every prefix up to d = 5), batch computation equals the incremental one,
 * initialization from known coefficients, insertion through a reference to the base class keeps
 * the coefficients in sync, the (non-zero) tensor grids, deep copies (strategy cloned), and a lazy
 * test strategy computes once per burst of reads.
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/tools/context.hpp>
#include <boost/test/unit_test.hpp>

#include <algorithm>
#include <cstddef>
#include <ctime>
#include <memory>
#include <random>
#include <set>
#include <sgpp/combigrid/multiindices/ct_coeff_mi_closure.hpp>
#include <sgpp/combigrid/multiindices/ct_coeff_strategy.hpp>
#include <sgpp/combigrid/multiindices/mi_downwards_closure.hpp>
#include <sgpp/combigrid/multiindices/multiindex_vector.hpp>
#include <sgpp/combigrid/multiindices/regular_ct_coeff_strategy.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <vector>

#include "ct_coeff_test_oracle.hpp"

#include "mi_closure_test_tools.hpp"

using ct_coeff_test_oracle::ctCoeffsOf;
using sgpp::combigrid::CTCoeffMIClosure;
using sgpp::combigrid::CTCoeffStrategy;
using sgpp::combigrid::CTCoeffType;
using sgpp::combigrid::MIDownwardsClosure;
using sgpp::combigrid::RegularCTCoeffStrategy;
using namespace mi_closure_test;  // NOLINT(build/namespaces)

namespace {

/// The closure's multi-indices in index order.
LvlMIVec levelsOf(const MIDownwardsClosure& closure) {
  LvlMIVec all(closure.nDim(), closure.size());
  for (size_t idx = 0; idx < closure.size(); idx++) all.setMI(idx, toMI(closure[idx]));
  return all;
}

void checkAgainstComputeCTCoeffs(const CTCoeffMIClosure& closure) {
  BOOST_CHECK(std::ranges::equal(closure.getCoefficients(), ctCoeffsOf(levelsOf(closure))));
}

/// Inserts an admissible forward neighbour of some multi-index of @p closure (if there is one).
void growByOne(CTCoeffMIClosure& closure) {
  const std::set<MI> set = toSet(levelsOf(closure));
  for (size_t idx = 0; idx < closure.size(); idx++) {
    for (size_t k = 0; k < closure.nDim(); k++) {
      MI next = toMI(closure.getMI(idx));
      next[k]++;
      if (set.contains(next) || !admissible(set, next)) continue;
      closure.insertNeighbour(idx, k, next[k]);
      return;
    }
  }
}

/**
 * Lazy test strategy: leaves every insertion to the closure's next read (returns false), which
 * computes with the regular batch; counts its computations.
 */
class LazyCountingStrategy : public CTCoeffStrategy {
 public:
  explicit LazyCountingStrategy(size_t& nComputations) : nComputations_(nComputations) {}

  void compute(const MIDownwardsClosure& closure, std::vector<CTCoeffType>& coefficients) override {
    regular_.compute(closure, coefficients);
    nComputations_++;
  }
  bool inserted(const MIDownwardsClosure&, size_t, std::span<CTCoeffType>) override {
    return false;
  }

  size_t memoryBytes() const noexcept override { return regular_.memoryBytes(); }
  std::unique_ptr<CTCoeffStrategy> clone() const override {
    return std::make_unique<LazyCountingStrategy>(nComputations_);
  }

 private:
  RegularCTCoeffStrategy regular_;
  size_t& nComputations_;
};

}  // namespace

BOOST_AUTO_TEST_SUITE(ct_coeff_mi_closure)

BOOST_AUTO_TEST_CASE(regular_strategy_matches_the_oracle) {
  const auto seed = static_cast<unsigned>(std::time(nullptr));
  BOOST_TEST_MESSAGE("Seed: " << seed);
  std::mt19937 rng(seed);
  for (const size_t nDim : {1, 2, 3, 5, 10, 20, 50}) {
    BOOST_TEST_CONTEXT("nDim " << nDim << ", seed " << seed) {
      const size_t nMI = nDim == 1 ? 12 : 300;
      const size_t every = nDim <= 5 ? 1 : 23;  // every prefix in low dimensions
      const std::vector<MI> order = randomAdmissibleSequence(nDim, nMI, rng);
      CTCoeffMIClosure closure(nDim);
      for (size_t i = 0; i < order.size(); i++) {
        BOOST_REQUIRE_EQUAL(closure.insert(viewOf(order[i])), i);
        if (i % every == 0 || i + 1 == order.size()) {
          BOOST_CHECK(
              std::ranges::equal(closure.getCoefficients(), ctCoeffsOf(prefixOf(order, i + 1))));
        }
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(batch_and_known_coefficients_equal_incremental) {
  std::mt19937 rng(31337);
  for (const size_t nDim : {1, 2, 4, 9, 30}) {
    BOOST_TEST_CONTEXT("nDim " << nDim) {
      // Closure of an arbitrary set: batch computation
      const LvlMIVec mis = randomMIs(nDim, nDim == 1 ? 3 : 50, 4, 3, rng);
      const CTCoeffMIClosure batch(mis);
      checkAgainstComputeCTCoeffs(batch);
      // The same set inserted incrementally (the colex order of the closure is admissible)
      const LvlMIVec closed = mis.downwardsClosure();
      CTCoeffMIClosure incremental(nDim);
      for (size_t i = 0; i < closed.size(); i++) incremental.insert(closed[i]);
      BOOST_REQUIRE_EQUAL(incremental.size(), batch.size());
      for (size_t idx = 0; idx < batch.size(); idx++) {
        BOOST_CHECK_EQUAL(batch.getCoefficient(idx),
                          incremental.getCoefficient(incremental.find(batch.getMI(idx))));
      }
      // Known coefficients of a closed set (as of a complete sparse grid): taken over
      CTCoeffMIClosure known(
          batch.levels(),
          std::vector<CTCoeffType>(batch.getCoefficients().begin(), batch.getCoefficients().end()));
      BOOST_CHECK(known == batch);
      checkAgainstComputeCTCoeffs(known);
      growByOne(known);  // ... kept in sync as it grows
      checkAgainstComputeCTCoeffs(known);
    }
  }
}

BOOST_AUTO_TEST_CASE(insertion_through_the_base_class_keeps_coefficients) {
  std::mt19937 rng(2024);
  const size_t nDim = 6;
  const std::vector<MI> order = randomAdmissibleSequence(nDim, 200, rng);
  CTCoeffMIClosure closure(nDim);
  MIDownwardsClosure& base = closure;
  for (size_t i = 0; i < order.size(); i++) {
    const auto k = static_cast<size_t>(
        std::ranges::find_if(order[i], [](LvlType l) { return l != 0; }) - order[i].begin());
    if (i % 3 == 0 || k == nDim) {
      base.insert(viewOf(order[i]));
    } else {
      MI back = order[i];
      back[k]--;
      base.insertNeighbour(base.find(viewOf(back)), k, order[i][k]);
    }
  }
  checkAgainstComputeCTCoeffs(closure);
  BOOST_CHECK_GT(closure.memoryBytes(), base.MIDownwardsClosure::memoryBytes());
}

BOOST_AUTO_TEST_CASE(constructors) {
  // Any set: its multi-indices first, in its order, then the missing backward neighbours
  const LvlMIVec mis{{2, 0}, {0, 1}};
  const CTCoeffMIClosure closed(mis);
  BOOST_REQUIRE_EQUAL(closed.size(), 4U);
  BOOST_CHECK(closed.getMI(0) == mis[0] && closed.getMI(1) == mis[1]);
  checkAgainstComputeCTCoeffs(closed);
  // A closed set taken over as it is: the same sequence and coefficients
  const CTCoeffMIClosure assumed(closed.levels(), /*assumeDownwardsClosed=*/true);
  BOOST_CHECK(assumed == closed);
  BOOST_CHECK(CTCoeffMIClosure(closed.levels()) == closed);  // closing adds nothing
  // Known coefficients: taken over as they are (the regular strategy does not recompute)
  const CTCoeffMIClosure known(closed.levels(), std::vector<CTCoeffType>{5, 6, 7, 8});
  BOOST_CHECK(known.levels() == closed.levels());
  BOOST_CHECK(std::ranges::equal(known.getCoefficients(), std::vector<CTCoeffType>{5, 6, 7, 8}));
  // From a closure: the same sequence, its index taken over (built or not)
  const MIDownwardsClosure base(mis);  // index built while closing
  BOOST_CHECK(CTCoeffMIClosure(base) == closed);
  BOOST_CHECK(CTCoeffMIClosure(MIDownwardsClosure(closed.levels(), true)) == closed);  // lazy
  const CTCoeffMIClosure knownFromClosure(base, std::vector<CTCoeffType>{5, 6, 7, 8});
  BOOST_CHECK(knownFromClosure.levels() == closed.levels());
  BOOST_CHECK(std::ranges::equal(knownFromClosure.getCoefficients(), known.getCoefficients()));
  BOOST_CHECK_EQUAL(CTCoeffMIClosure(base).find(mis[1]), 1U);
  // Empty sets
  BOOST_CHECK_EQUAL(CTCoeffMIClosure(MIDownwardsClosure(3)).size(), 0U);
  BOOST_CHECK_EQUAL(CTCoeffMIClosure(LvlMIVec(3, 0)).size(), 0U);
  BOOST_CHECK_EQUAL(CTCoeffMIClosure(LvlMIVec(3, 0), std::vector<CTCoeffType>{}).size(), 0U);
}

BOOST_AUTO_TEST_CASE(lazy_strategy_computes_once_per_burst) {
  std::mt19937 rng(7);
  const size_t nDim = 4;
  const std::vector<MI> order = randomAdmissibleSequence(nDim, 120, rng);
  size_t nComputations = 0;
  CTCoeffMIClosure closure(nDim, std::make_unique<LazyCountingStrategy>(nComputations));
  for (size_t i = 0; i < 100; i++) closure.insert(viewOf(order[i]));
  BOOST_CHECK_EQUAL(nComputations, 0U);
  for (size_t idx = 0; idx < closure.size(); idx++) closure.getCoefficient(idx);  // one burst
  BOOST_CHECK_EQUAL(nComputations, 1U);
  checkAgainstComputeCTCoeffs(closure);
  MIDownwardsClosure& base = closure;
  for (size_t i = 100; i < order.size(); i++) base.insert(viewOf(order[i]));
  BOOST_CHECK_EQUAL(nComputations, 1U);
  checkAgainstComputeCTCoeffs(closure);
  checkAgainstComputeCTCoeffs(closure);
  BOOST_CHECK_EQUAL(nComputations, 2U);
  // Known coefficients are taken over (no computation); the first insertion makes them outdated
  CTCoeffMIClosure known(prefixOf(order, 50), ctCoeffsOf(prefixOf(order, 50)),
                         std::make_unique<LazyCountingStrategy>(nComputations));
  checkAgainstComputeCTCoeffs(known);
  BOOST_CHECK_EQUAL(nComputations, 2U);
  known.insert(viewOf(order[50]));
  checkAgainstComputeCTCoeffs(known);
  BOOST_CHECK_EQUAL(nComputations, 3U);
  // The closure of a set computes at its construction
  const CTCoeffMIClosure ofSet(prefixOf(order, 60), /*assumeDownwardsClosed=*/false,
                               std::make_unique<LazyCountingStrategy>(nComputations));
  BOOST_CHECK_EQUAL(nComputations, 4U);
  checkAgainstComputeCTCoeffs(ofSet);
  BOOST_CHECK_EQUAL(nComputations, 4U);
}

BOOST_AUTO_TEST_CASE(elements_and_non_zero_prefix) {
  // Closure of {(2, 0), (0, 2)}: c(0,0) = -1, c(1,0) = c(0,1) = 0, c(2,0) = c(0,2) = 1
  CTCoeffMIClosure closure(LvlMIVec{{2, 0}, {0, 2}});
  for (size_t idx = 0; idx < closure.size(); idx++) {
    const auto [mi, coefficient] = closure[idx];
    BOOST_CHECK(mi == closure.getMI(idx));
    BOOST_CHECK_EQUAL(coefficient, closure.getCoefficient(idx));
  }
  const size_t n = closure.size();
  std::vector<size_t> nGP(n, 1), lvlSums(n, 0);
  BOOST_CHECK_EQUAL(closure.sortTensorGrids(nGP, lvlSums), 3U);
  BOOST_CHECK_EQUAL(closure.nNonZeroPrefix(), 3U);
  for (size_t idx = 0; idx < n; idx++) {
    BOOST_CHECK_EQUAL(closure.getCoefficient(idx) != 0, idx < 3);
  }
  checkAgainstComputeCTCoeffs(closure);  // the coefficients moved with their multi-indices
  BOOST_CHECK_EQUAL(CTCoeffMIClosure(2).nNonZeroPrefix(), 0U);  // the empty set is sorted
}

BOOST_AUTO_TEST_CASE(lazy_computation_is_thread_safe) {
  std::mt19937 rng(5);
  const std::vector<MI> order = randomAdmissibleSequence(5, 400, rng);
  size_t nComputations = 0;
  CTCoeffMIClosure closure(5, std::make_unique<LazyCountingStrategy>(nComputations));
  for (const MI& mi : order) closure.insert(viewOf(mi));
  const std::vector<CTCoeffType> expected = ctCoeffsOf(levelsOf(closure));
  int nWrong = 0;
#pragma omp parallel for schedule(static) reduction(+ : nWrong)
  for (size_t idx = 0; idx < closure.size(); idx++) {
    if (closure.getCoefficient(idx) != expected[idx]) nWrong++;
  }
  BOOST_CHECK_EQUAL(nWrong, 0);
  BOOST_CHECK_EQUAL(nComputations, 1U);  // once, whatever the number of threads
}

BOOST_AUTO_TEST_CASE(copies_are_deep) {
  std::mt19937 rng(99);
  const std::vector<MI> order = randomAdmissibleSequence(5, 150, rng);
  CTCoeffMIClosure original(5);
  for (size_t i = 0; i < 100; i++) original.insert(order[i]);
  CTCoeffMIClosure copy(original);
  CTCoeffMIClosure assigned(5);
  assigned = original;
  for (size_t i = 100; i < order.size(); i++) original.insert(order[i]);  // copies unaffected
  for (const CTCoeffMIClosure* closure : {&copy, &assigned}) {
    BOOST_CHECK_EQUAL(closure->size(), 100U);
    checkAgainstComputeCTCoeffs(*closure);
  }
  checkAgainstComputeCTCoeffs(original);
  for (size_t i = 100; i < order.size(); i++) copy.insert(order[i]);  // a copy grows on its own
  BOOST_CHECK(std::ranges::equal(copy.getCoefficients(), original.getCoefficients()));
  // A lazy strategy is cloned with its state (here: outdated until the next read)
  size_t nComputations = 0;
  CTCoeffMIClosure lazy(5, std::make_unique<LazyCountingStrategy>(nComputations));
  for (size_t i = 0; i < 50; i++) lazy.insert(order[i]);
  const CTCoeffMIClosure lazyCopy = lazy;
  checkAgainstComputeCTCoeffs(lazyCopy);
  BOOST_CHECK_EQUAL(nComputations, 1U);
}

BOOST_AUTO_TEST_SUITE_END()
