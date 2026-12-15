// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file mi_closure_order_test.cpp
 * @brief Boost.Test cases for the order and the lazy index of the downwards closures (the storage
 * of the sparse grids): a set taken over as closed (@c MIDownwardsClosure with @c
 * assumeDownwardsClosed) builds its index at the first use and then equals a closure constructed
 * with lookups (find, hashes, maximal flags), also under concurrent first lookups; @c permute keeps
 * levels, hashes, the table, the maximal flags and the coefficients together (built and unbuilt
 * index);
 * @c CTCoeffMIClosure::sortLargestFirst puts the non-zero coefficients first, each part in the
 * canonical order, independent of the input order, and a sorted closure grown by insertions sorts
 * into the order of a full sort of its set (coefficients turning zero / non-zero, tensor grids
 * crossing the floor of their part, copies, permuted closures); equality of sequences; insertion
 * after a permutation.
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/tools/context.hpp>
#include <boost/test/unit_test.hpp>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <ctime>
#include <numeric>
#include <random>
#include <set>
#include <sgpp/combigrid/constants.hpp>
#include <sgpp/combigrid/multiindices/ct_coeff_mi_closure.hpp>
#include <sgpp/combigrid/multiindices/mi_downwards_closure.hpp>
#include <sgpp/combigrid/tools/multiindex/multiindex_utilities.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <utility>
#include <vector>

#include "ct_coeff_test_oracle.hpp"

#include "mi_closure_test_tools.hpp"

using sgpp::combigrid::CTCoeffMIClosure;
using sgpp::combigrid::CTCoeffType;
using sgpp::combigrid::MIDownwardsClosure;
using namespace mi_closure_test;  // NOLINT(build/namespaces)

namespace {

constexpr size_t NOT_FOUND = MIDownwardsClosure::NOT_FOUND;

/// A random downwards-closed set of @p nMI multi-indices in random order.
LvlMIVec randomClosedSet(const size_t nDim, const size_t nMI, std::mt19937& rng) {
  std::vector<MI> order = randomAdmissibleSequence(nDim, nMI, rng);
  std::ranges::shuffle(order, rng);
  return prefixOf(order, order.size());
}

/// Checks that @p closure has the index of @p reference (same set): every lookup, hash and
/// maximal flag agrees (indices mapped by multi-index).
void checkIndexMatches(const MIDownwardsClosure& closure, const MIDownwardsClosure& reference) {
  BOOST_REQUIRE_EQUAL(closure.size(), reference.size());
  for (size_t idx = 0; idx < closure.size(); idx++) {
    const LvlMIView mi = closure.getMI(idx);
    BOOST_CHECK_EQUAL(closure.find(mi), idx);
    BOOST_CHECK_EQUAL(closure.hash(idx), sgpp::combigrid::tools::mi::hashOf(mi));
    const size_t ref = reference.find(mi);
    BOOST_REQUIRE(ref != NOT_FOUND);
    BOOST_CHECK_EQUAL(closure.isMaximal(idx), reference.isMaximal(ref));
    for (size_t k = 0; k < closure.nDim(); k++) {
      const size_t fwd = closure.forwardNeighbour(idx, k);
      const size_t refFwd = reference.forwardNeighbour(ref, k);
      BOOST_CHECK_EQUAL(fwd == NOT_FOUND, refFwd == NOT_FOUND);
      if (fwd != NOT_FOUND) BOOST_CHECK(closure.getMI(fwd) == reference[refFwd]);
    }
  }
  for (size_t k = 0; k < closure.nDim(); k++) {
    BOOST_CHECK_EQUAL(closure.maxLvl(k), reference.maxLvl(k));
  }
}

/// The coefficients of @p closure by multi-index.
std::vector<std::pair<MI, CTCoeffType>> pairsOf(const CTCoeffMIClosure& closure) {
  std::vector<std::pair<MI, CTCoeffType>> pairs;
  for (size_t idx = 0; idx < closure.size(); idx++) {
    pairs.emplace_back(toMI(closure.getMI(idx)), closure.getCoefficient(idx));
  }
  std::ranges::sort(pairs);
  return pairs;
}

/// Point counts (2^{|l|_1}, ties frequent) of @p closure, by index.
std::vector<size_t> pointsOf(const MIDownwardsClosure& c) {
  std::vector<size_t> nGP(c.size());
  for (size_t idx = 0; idx < c.size(); idx++) {
    const LvlMIView mi = c[idx];
    nGP[idx] = size_t{1} << std::accumulate(mi.begin(), mi.end(), size_t{0});
  }
  return nGP;
}

/**
 * Point counts of @p c, by index, from a function of the multi-index (the same multi-index gets
 * the same count in every closure): @p seed 0 gives 2^{min(|l|_1, 40)}; otherwise 2^e with e a
 * hash of the multi-index and @p seed in 0 ... 23 (a heavy tail: about a fifth of the tensor grids
 * are at or above the floor of the largest-first order, and another @p seed moves many of them
 * across it).
 */
std::vector<size_t> pointsOf(const MIDownwardsClosure& c, const uint64_t seed) {
  std::vector<size_t> nGP(c.size());
  for (size_t idx = 0; idx < c.size(); idx++) {
    if (seed == 0) {
      nGP[idx] = size_t{1} << std::min<size_t>(c.getLvlSum(idx), 40);
      continue;
    }
    uint64_t h = seed * 0x9E3779B97F4A7C15ULL;
    for (const LvlType lvl : c.getMI(idx)) h = (h ^ lvl) * 0x100000001B3ULL + 0x632BE59BD9B4E019ULL;
    nGP[idx] = size_t{1} << ((h >> 29) % 24);
  }
  return nGP;
}

/// Per multi-index of @p c: whether it is at or above the floor of its part (the multi-indices
/// with a non-zero coefficient resp. those with coefficient 0; any order).
std::vector<uint8_t> headFlags(const CTCoeffMIClosure& c, const std::vector<size_t>& nGP) {
  std::array<size_t, 2> totals{0, 0};
  for (size_t idx = 0; idx < c.size(); idx++) totals[c.getCoefficient(idx) != 0] += nGP[idx];
  std::vector<uint8_t> flags(c.size());
  for (size_t idx = 0; idx < c.size(); idx++) {
    const size_t floorPts =
        totals[c.getCoefficient(idx) != 0] /
        sgpp::combigrid::constants::sparse_grid_storage::SMALL_TG_POINT_SHARE_DIVISOR;
    flags[idx] = nGP[idx] >= floorPts ? 1 : 0;
  }
  return flags;
}

/// The closure of the multi-indices of @p c in a shuffled order, sorted with the counts of
/// @p seed (a full sort of the set: the reference of an incremental one).
CTCoeffMIClosure freshlySorted(const CTCoeffMIClosure& c, const uint64_t seed, std::mt19937& rng,
                               size_t& nNonZero) {
  std::vector<size_t> perm(c.size());
  std::iota(perm.begin(), perm.end(), size_t{0});
  std::ranges::shuffle(perm, rng);
  LvlMIVec mis(c.nDim(), 0);
  for (const size_t i : perm) mis.push_back(c.getMI(i));
  CTCoeffMIClosure fresh(std::move(mis), /*assumeDownwardsClosed=*/true);
  std::vector<size_t> nGP = pointsOf(fresh, seed);
  nNonZero = fresh.sortLargestFirst(nGP);
  return fresh;
}

/// Counts of the moves an incremental sort has to handle (summed over all steps of a test).
struct Moves {
  size_t partChanges = 0;     ///< Multi-indices whose coefficient turned zero or non-zero.
  size_t floorCrossings = 0;  ///< Multi-indices that crossed the floor of their part.
};

/**
 * Grows @p closure (sorted) by the multi-indices @p seq[from, to), sorts it with the counts of
 * @p seed and checks it against a full sort of the same set; counts the moves.
 */
void growSortAndCheck(CTCoeffMIClosure& closure, const std::vector<MI>& seq, const size_t from,
                      const size_t to, const uint64_t seed, std::mt19937& rng, Moves& moves) {
  std::vector<size_t> nGP = pointsOf(closure, seed);
  const std::vector<uint8_t> wasHead = headFlags(closure, nGP);
  std::vector<uint8_t> wasNonZero(closure.size());
  for (size_t idx = 0; idx < closure.size(); idx++) {
    wasNonZero[idx] = closure.getCoefficient(idx) != 0 ? 1 : 0;
  }
  const LvlMIVec old(closure.getMIs());
  for (size_t i = from; i < to; i++) closure.insert(seq[i]);

  nGP = pointsOf(closure, seed);
  const size_t nNonZero = closure.sortLargestFirst(nGP);
  size_t nNonZeroFresh = 0;
  BOOST_CHECK(closure == freshlySorted(closure, seed, rng, nNonZeroFresh));
  BOOST_CHECK_EQUAL(nNonZero, nNonZeroFresh);
  BOOST_CHECK_EQUAL(closure.nNonZeroPrefix(), nNonZero);

  nGP = pointsOf(closure, seed);
  const std::vector<uint8_t> isHead = headFlags(closure, nGP);
  for (size_t i = 0; i < old.size(); i++) {
    const size_t idx = closure.find(old[i]);
    moves.partChanges += wasNonZero[i] != (closure.getCoefficient(idx) != 0 ? 1 : 0);
    moves.floorCrossings += wasHead[i] != isHead[idx];
  }
}

}  // namespace

BOOST_AUTO_TEST_SUITE(mi_closure_order)

// A sorted closure grown by insertions (as a refinement step grows a grid) and sorted again equals
// the full sort of its set: steps of 0, 1, a few and many multi-indices, coefficients turning zero
// and non-zero, tensor grids crossing the floor of their part (other counts per step), d = 1,
// a copy of a grown closure, a permuted closure.
BOOST_AUTO_TEST_CASE(sort_after_insertions_equals_full_sort) {
  std::mt19937 rng(static_cast<unsigned>(std::time(nullptr)));
  Moves moves;
  for (const size_t nDim : {1, 2, 5, 12}) {
    for (const bool varyCounts : {false, true}) {
      BOOST_TEST_CONTEXT("d = " << nDim << ", counts vary " << varyCounts) {
        const std::vector<MI> seq = randomAdmissibleSequence(nDim, 1500, rng);
        CTCoeffMIClosure closure(nDim);
        size_t pos = 0;
        for (const size_t step : {1, 0, 1, 3, 40, 1, 0, 7, 300, 2, 600, 1, 5, 539}) {
          const uint64_t seed = varyCounts ? 1 + rng() % 1000 : 0;
          growSortAndCheck(closure, seq, pos, pos + step, seed, rng, moves);
          pos += step;
        }
        BOOST_REQUIRE_EQUAL(pos, seq.size());
      }
    }
  }
  BOOST_CHECK_GT(moves.partChanges, 100U);
  BOOST_CHECK_GT(moves.floorCrossings, 100U);

  // A copy keeps the sorted state of its source; a permuted closure is sorted again from scratch
  const std::vector<MI> seq = randomAdmissibleSequence(4, 600, rng);
  CTCoeffMIClosure closure(4);
  growSortAndCheck(closure, seq, 0, 200, 0, rng, moves);
  CTCoeffMIClosure copy = closure;
  growSortAndCheck(copy, seq, 200, 400, 0, rng, moves);
  std::vector<size_t> order(copy.size());
  std::iota(order.begin(), order.end(), size_t{0});
  std::ranges::shuffle(order, rng);
  copy.permute(order);
  growSortAndCheck(copy, seq, 400, 600, 0, rng, moves);
}

// Large closures (above the thresholds of the parallel passes of the sort), grown in a few steps.
BOOST_AUTO_TEST_CASE(sort_after_insertions_equals_full_sort_large) {
  std::mt19937 rng(static_cast<unsigned>(std::time(nullptr)));
  const std::vector<MI> seq = randomAdmissibleSequence(6, 24000, rng);
  Moves moves;
  for (const bool varyCounts : {false, true}) {
    BOOST_TEST_CONTEXT("counts vary " << varyCounts) {
      CTCoeffMIClosure closure(6);
      size_t pos = 0;
      for (const size_t step : {12000, 1, 3000, 8999}) {
        growSortAndCheck(closure, seq, pos, pos + step, varyCounts ? 7 + pos : 0, rng, moves);
        pos += step;
      }
    }
  }
  BOOST_CHECK_GT(moves.partChanges, 0U);
  BOOST_CHECK_GT(moves.floorCrossings, 0U);
}

BOOST_AUTO_TEST_CASE(closed_set_builds_its_index_lazily) {
  std::mt19937 rng(static_cast<unsigned>(std::time(nullptr)));
  for (const size_t nDim : {1, 2, 3, 6, 20}) {
    BOOST_TEST_CONTEXT("d = " << nDim) {
      const LvlMIVec set = randomClosedSet(nDim, 200, rng);
      const MIDownwardsClosure reference(set);
      const MIDownwardsClosure lazy(set, /*assumeDownwardsClosed=*/true);
      BOOST_CHECK(lazy.getMIs() == set.getView());  // taken over in its order
      checkIndexMatches(lazy, reference);
      // A copy of an unbuilt closure builds its own index
      const MIDownwardsClosure unbuilt(set, /*assumeDownwardsClosed=*/true);
      const MIDownwardsClosure copy = unbuilt;
      checkIndexMatches(copy, reference);
      checkIndexMatches(unbuilt, reference);
    }
  }
}

BOOST_AUTO_TEST_CASE(concurrent_first_lookups) {
  std::mt19937 rng(static_cast<unsigned>(std::time(nullptr)));
  const LvlMIVec set = randomClosedSet(8, 3000, rng);
  const MIDownwardsClosure lazy(set, /*assumeDownwardsClosed=*/true);
  std::vector<size_t> found(set.size(), NOT_FOUND);
#pragma omp parallel for schedule(dynamic, 1) num_threads(16)
  for (size_t i = 0; i < set.size(); i++) found[i] = lazy.find(set[i]);
  for (size_t i = 0; i < set.size(); i++) BOOST_CHECK_EQUAL(found[i], i);
}

BOOST_AUTO_TEST_CASE(permute_keeps_everything_together) {
  std::mt19937 rng(static_cast<unsigned>(std::time(nullptr)));
  for (const bool indexBuilt : {true, false}) {
    for (const size_t nDim : {1, 3, 10}) {
      BOOST_TEST_CONTEXT("d = " << nDim << ", index built " << indexBuilt) {
        const LvlMIVec set = randomClosedSet(nDim, 300, rng);
        CTCoeffMIClosure closure(set, /*assumeDownwardsClosed=*/!indexBuilt);
        const auto before = pairsOf(CTCoeffMIClosure(set));
        std::vector<size_t> order(closure.size());
        std::iota(order.begin(), order.end(), size_t{0});
        std::ranges::shuffle(order, rng);
        const CTCoeffMIClosure old = closure;
        closure.permute(order);
        for (size_t idx = 0; idx < closure.size(); idx++) {
          BOOST_CHECK(closure.getMI(idx) == old.getMI(order[idx]));
          BOOST_CHECK_EQUAL(closure.getCoefficient(idx), old.getCoefficient(order[idx]));
        }
        checkIndexMatches(closure, MIDownwardsClosure(set));
        BOOST_CHECK(pairsOf(closure) == before);
        // Insertion after the permutation keeps the coefficients right: (maxLvl(0) + 1, 0, ...)
        // is admissible in every closed set
        MI next(nDim, 0);
        next[0] = closure.maxLvl(0) + 1;
        closure.insert(next);
        BOOST_CHECK(std::ranges::equal(closure.getCoefficients(),
                                       ct_coeff_test_oracle::ctCoeffsOf(closure.getMIs())));
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(sort_puts_non_zero_coefficients_first) {
  std::mt19937 rng(static_cast<unsigned>(std::time(nullptr)));
  for (const size_t nDim : {1, 2, 4, 12}) {
    BOOST_TEST_CONTEXT("d = " << nDim) {
      const LvlMIVec set = randomClosedSet(nDim, 400, rng);
      CTCoeffMIClosure closure(set);
      const auto before = pairsOf(closure);
      std::vector<size_t> nGP = pointsOf(closure);
      const size_t nNonZero = closure.sortLargestFirst(nGP);
      BOOST_CHECK(pairsOf(closure) == before);
      for (size_t idx = 0; idx < closure.size(); idx++) {
        BOOST_CHECK_EQUAL(closure.getCoefficient(idx) != 0, idx < nNonZero);
      }
      // Independent of the input order: the same sequence from another order
      const LvlMIVec shuffled(closure.getMIs());
      std::vector<size_t> order(shuffled.size());
      std::iota(order.begin(), order.end(), size_t{0});
      std::ranges::shuffle(order, rng);
      LvlMIVec other(nDim, 0);
      for (const size_t i : order) other.push_back(shuffled[i]);
      CTCoeffMIClosure second(other, /*assumeDownwardsClosed=*/true);
      std::vector<size_t> nGP2 = pointsOf(second);
      BOOST_CHECK_EQUAL(second.sortLargestFirst(nGP2), nNonZero);
      BOOST_CHECK(second == closure);
      // Sorting a sorted closure keeps it
      const CTCoeffMIClosure sorted = closure;
      std::vector<size_t> nGP3 = pointsOf(closure);
      closure.sortLargestFirst(nGP3);
      BOOST_CHECK(closure == sorted);
    }
  }
}

BOOST_AUTO_TEST_CASE(equality_of_sequences) {
  const LvlMIVec set{{0, 0}, {1, 0}, {0, 1}, {1, 1}};
  const CTCoeffMIClosure a(set), b(set, /*assumeDownwardsClosed=*/true);
  BOOST_CHECK(a == b);
  CTCoeffMIClosure c = a;
  c.permute(std::vector<size_t>{0, 2, 1, 3});
  BOOST_CHECK(!(c == a));                                   // other order
  BOOST_CHECK(!(CTCoeffMIClosure(LvlMIVec{{0, 0}}) == a));  // other set
  BOOST_CHECK(CTCoeffMIClosure(2) == CTCoeffMIClosure(2));
  BOOST_CHECK(!(MIDownwardsClosure(2) == MIDownwardsClosure(3)));
}

BOOST_AUTO_TEST_SUITE_END()
