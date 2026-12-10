// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file mi_closure_order_test.cpp
 * @brief Boost.Test cases for the order and the lazy index of the downwards closures (the storage
 * of the sparse grids): a set taken over as closed (@c MIDownwardsClosure::ofDownwardsClosedSet)
 * builds its index at the first use and then equals a closure constructed with lookups (find,
 * hashes, maximal flags), also under concurrent first lookups; @c permute keeps levels, hashes,
 * the table, the maximal flags and the coefficients together (built and unbuilt index);
 * @c CTCoeffMIClosure::sortTensorGrids puts the non-zero coefficients first, each part in the
 * canonical order, independent of the input order; equality of sequences; insertion after a
 * permutation.
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/tools/context.hpp>
#include <boost/test/unit_test.hpp>

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <ctime>
#include <numeric>
#include <random>
#include <set>
#include <sgpp/combigrid/miscellaneous/hashing/mi_hash.hpp>
#include <sgpp/combigrid/multiindices/ct_coeff_mi_closure.hpp>
#include <sgpp/combigrid/multiindices/mi_downwards_closure.hpp>
#include <sgpp/combigrid/tools/combitech_coefficients/combitech_coefficients.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <utility>
#include <vector>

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
    const LvlMIView mi = closure[idx];
    BOOST_CHECK_EQUAL(closure.find(mi), idx);
    BOOST_CHECK_EQUAL(closure.hash(idx), sgpp::combigrid::misc::mi_hash::hashOf(mi));
    const size_t ref = reference.find(mi);
    BOOST_REQUIRE(ref != NOT_FOUND);
    BOOST_CHECK_EQUAL(closure.isMaximal(idx), reference.isMaximal(ref));
    for (size_t k = 0; k < closure.nDim(); k++) {
      const size_t fwd = closure.forwardNeighbour(idx, k);
      const size_t refFwd = reference.forwardNeighbour(ref, k);
      BOOST_CHECK_EQUAL(fwd == NOT_FOUND, refFwd == NOT_FOUND);
      if (fwd != NOT_FOUND) BOOST_CHECK(closure[fwd] == reference[refFwd]);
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
    pairs.emplace_back(toMI(closure[idx]), closure.coefficient(idx));
  }
  std::ranges::sort(pairs);
  return pairs;
}

/// Point counts (2^{|l|_1}, ties frequent) and level sums of @p closure, by index.
std::pair<std::vector<size_t>, std::vector<size_t>> pointsAndSums(const MIDownwardsClosure& c) {
  std::vector<size_t> nGP(c.size()), sums(c.size());
  for (size_t idx = 0; idx < c.size(); idx++) {
    const LvlMIView mi = c[idx];
    sums[idx] = std::accumulate(mi.begin(), mi.end(), size_t{0});
    nGP[idx] = size_t{1} << sums[idx];
  }
  return {nGP, sums};
}

}  // namespace

BOOST_AUTO_TEST_SUITE(mi_closure_order)

BOOST_AUTO_TEST_CASE(closed_set_builds_its_index_lazily) {
  std::mt19937 rng(static_cast<unsigned>(std::time(nullptr)));
  for (const size_t nDim : {1, 2, 3, 6, 20}) {
    BOOST_TEST_CONTEXT("d = " << nDim) {
      const LvlMIVec set = randomClosedSet(nDim, 200, rng);
      const MIDownwardsClosure reference(set);
      const MIDownwardsClosure lazy = MIDownwardsClosure::ofDownwardsClosedSet(set);
      BOOST_CHECK(lazy.levels() == set);  // taken over in its order
      checkIndexMatches(lazy, reference);
      // A copy of an unbuilt closure builds its own index
      const MIDownwardsClosure unbuilt = MIDownwardsClosure::ofDownwardsClosedSet(set);
      const MIDownwardsClosure copy = unbuilt;
      checkIndexMatches(copy, reference);
      checkIndexMatches(unbuilt, reference);
    }
  }
}

BOOST_AUTO_TEST_CASE(concurrent_first_lookups) {
  std::mt19937 rng(static_cast<unsigned>(std::time(nullptr)));
  const LvlMIVec set = randomClosedSet(8, 3000, rng);
  const MIDownwardsClosure lazy = MIDownwardsClosure::ofDownwardsClosedSet(set);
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
        CTCoeffMIClosure closure =
            indexBuilt ? CTCoeffMIClosure(set)
                       : CTCoeffMIClosure(MIDownwardsClosure::ofDownwardsClosedSet(set));
        const auto before = pairsOf(CTCoeffMIClosure(set));
        std::vector<size_t> order(closure.size());
        std::iota(order.begin(), order.end(), size_t{0});
        std::ranges::shuffle(order, rng);
        const CTCoeffMIClosure old = closure;
        closure.permute(order);
        for (size_t idx = 0; idx < closure.size(); idx++) {
          BOOST_CHECK(closure[idx] == old[order[idx]]);
          BOOST_CHECK_EQUAL(closure.coefficient(idx), old.coefficient(order[idx]));
        }
        checkIndexMatches(closure, MIDownwardsClosure(set));
        BOOST_CHECK(pairsOf(closure) == before);
        // Insertion after the permutation keeps the coefficients right: (maxLvl(0) + 1, 0, ...)
        // is admissible in every closed set
        MI next(nDim, 0);
        next[0] = closure.maxLvl(0) + 1;
        closure.insert(next);
        const auto [all, coefficients] = closure.tensorGrids(false);
        BOOST_CHECK(coefficients == sgpp::combigrid::tools::computeCTCoeffs(all));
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
      const auto [nGP, sums] = pointsAndSums(closure);
      const size_t nNonZero = closure.sortTensorGrids(nGP, sums);
      BOOST_CHECK(pairsOf(closure) == before);
      for (size_t idx = 0; idx < closure.size(); idx++) {
        BOOST_CHECK_EQUAL(closure.coefficient(idx) != 0, idx < nNonZero);
      }
      // Independent of the input order: the same sequence from another order
      LvlMIVec shuffled = closure.levels();
      std::vector<size_t> order(shuffled.size());
      std::iota(order.begin(), order.end(), size_t{0});
      std::ranges::shuffle(order, rng);
      LvlMIVec other(nDim, 0);
      for (const size_t i : order) other.push_back(shuffled[i]);
      CTCoeffMIClosure second(MIDownwardsClosure::ofDownwardsClosedSet(other));
      const auto [nGP2, sums2] = pointsAndSums(second);
      BOOST_CHECK_EQUAL(second.sortTensorGrids(nGP2, sums2), nNonZero);
      BOOST_CHECK(second == closure);
      // Sorting a sorted closure keeps it
      const CTCoeffMIClosure sorted = closure;
      const auto [nGP3, sums3] = pointsAndSums(closure);
      closure.sortTensorGrids(nGP3, sums3);
      BOOST_CHECK(closure == sorted);
    }
  }
}

BOOST_AUTO_TEST_CASE(equality_of_sequences) {
  const LvlMIVec set{{0, 0}, {1, 0}, {0, 1}, {1, 1}};
  const CTCoeffMIClosure a(set), b(MIDownwardsClosure::ofDownwardsClosedSet(set));
  BOOST_CHECK(a == b);
  CTCoeffMIClosure c = a;
  c.permute(std::vector<size_t>{0, 2, 1, 3});
  BOOST_CHECK(!(c == a));                                   // other order
  BOOST_CHECK(!(CTCoeffMIClosure(LvlMIVec{{0, 0}}) == a));  // other set
  BOOST_CHECK(CTCoeffMIClosure(2) == CTCoeffMIClosure(2));
  BOOST_CHECK(!(MIDownwardsClosure(2) == MIDownwardsClosure(3)));
}

BOOST_AUTO_TEST_SUITE_END()
