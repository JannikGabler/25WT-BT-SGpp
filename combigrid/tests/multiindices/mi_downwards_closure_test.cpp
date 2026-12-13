// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file mi_downwards_closure_test.cpp
 * @brief Boost.Test cases for @c MIDownwardsClosure: lookups (find, neighbours), the
 * per-dimension maxima and level sums against a brute-force search, the maximal-multi-index
 * meta-value against brute force while the set grows (d = 1 ... 50), construction from arbitrary
 * sets against a brute-force closure, permutation, set equality, the empty set, and the shared
 * hash index (@c misc::MIHashIndex).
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
#include <sgpp/combigrid/miscellaneous/hashing/mi_hash_index.hpp>
#include <sgpp/combigrid/multiindices/mi_downwards_closure.hpp>
#include <sgpp/combigrid/tools/multiindex/multiindex_utilities.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <vector>

#include "mi_closure_test_tools.hpp"

using sgpp::combigrid::MIDownwardsClosure;
using sgpp::combigrid::misc::MIHashIndex;
using namespace mi_closure_test;  // NOLINT(build/namespaces)

namespace {

constexpr size_t NOT_FOUND = MIDownwardsClosure::NOT_FOUND;

/// Index of @p mi in @p order, or NOT_FOUND.
size_t indexIn(const std::vector<MI>& order, const MI& mi) {
  const auto it = std::ranges::find(order, mi);
  return it == order.end() ? NOT_FOUND : static_cast<size_t>(it - order.begin());
}

/// Checks the maximal flags, the level sums and the per-dimension maxima of @p closure against
/// brute force.
void checkMetaValues(const MIDownwardsClosure& closure) {
  std::set<MI> set;
  for (size_t idx = 0; idx < closure.size(); idx++) set.insert(toMI(closure[idx]));
  BOOST_REQUIRE_EQUAL(set.size(), closure.size());
  BOOST_REQUIRE_EQUAL(closure.getLvlSums().size(), closure.size());
  BOOST_REQUIRE_EQUAL(closure.getMaximalFlags().size(), closure.size());
  for (size_t idx = 0; idx < closure.size(); idx++) {
    const MI mi = toMI(closure[idx]);
    BOOST_CHECK_EQUAL(closure.isMaximal(idx), maximal(set, mi));
    BOOST_CHECK_EQUAL(closure.getMaximalFlags()[idx] != 0, maximal(set, mi));
    BOOST_CHECK_EQUAL(closure.getLvlSum(idx), std::accumulate(mi.begin(), mi.end(), LvlType{0}));
  }
  for (size_t k = 0; k < closure.nDim(); k++) {
    LvlType maxLvl = 0;
    for (const MI& mi : set) maxLvl = std::max(maxLvl, mi[k]);
    BOOST_CHECK_EQUAL(closure.maxLvl(k), maxLvl);
  }
}

}  // namespace

BOOST_AUTO_TEST_SUITE(mi_downwards_closure)

BOOST_AUTO_TEST_CASE(lookups_match_brute_force) {
  std::mt19937 rng(12345);
  const size_t nDim = 7;
  const std::vector<MI> order = randomAdmissibleSequence(nDim, 400, rng);
  MIDownwardsClosure closure(nDim);
  for (const MI& mi : order) closure.insert(viewOf(mi));
  BOOST_REQUIRE_EQUAL(closure.size(), order.size());
  for (size_t idx = 0; idx < order.size(); idx++) {
    const MI& mi = order[idx];
    BOOST_CHECK(closure[idx] == viewOf(mi));
    BOOST_CHECK_EQUAL(closure.hash(idx), sgpp::combigrid::tools::mi::hashOf(viewOf(mi)));
    BOOST_CHECK_EQUAL(closure.find(viewOf(mi)), idx);
    for (size_t k = 0; k < nDim; k++) {
      for (const LvlType lvl : {LvlType{0}, mi[k] + 1, mi[k] > 0 ? mi[k] - 1 : 0u, mi[k] + 3}) {
        MI neighbour = mi;
        neighbour[k] = lvl;
        BOOST_CHECK_EQUAL(closure.findNeighbour(idx, k, lvl), indexIn(order, neighbour));
      }
      MI forward = mi, backward = mi;
      forward[k]++;
      backward[k]--;
      BOOST_CHECK_EQUAL(closure.forwardNeighbour(idx, k), indexIn(order, forward));
      BOOST_CHECK_EQUAL(closure.backwardNeighbour(idx, k),
                        mi[k] == 0 ? NOT_FOUND : indexIn(order, backward));
    }
  }
  const MI absent(nDim, 99);
  BOOST_CHECK_EQUAL(closure.find(viewOf(absent)), NOT_FOUND);
  checkMetaValues(closure);
  BOOST_CHECK_GT(closure.memoryBytes(), 0U);
}

BOOST_AUTO_TEST_CASE(maximal_meta_value_matches_brute_force) {
  const auto seed = static_cast<unsigned>(std::time(nullptr));
  BOOST_TEST_MESSAGE("Seed: " << seed);
  std::mt19937 rng(seed);
  for (const size_t nDim : {1, 2, 3, 5, 10, 20, 50}) {
    BOOST_TEST_CONTEXT("nDim " << nDim << ", seed " << seed) {
      const std::vector<MI> order = randomAdmissibleSequence(nDim, nDim == 1 ? 12 : 150, rng);
      MIDownwardsClosure closure(nDim);
      for (size_t i = 0; i < order.size(); i++) {
        // Every second one through the neighbour wrapper (from its first backward neighbour)
        const auto k = static_cast<size_t>(
            std::ranges::find_if(order[i], [](LvlType l) { return l != 0; }) - order[i].begin());
        if (i % 2 == 1 && k < nDim) {
          MI back = order[i];
          back[k]--;
          BOOST_REQUIRE_EQUAL(closure.insertNeighbour(closure.find(viewOf(back)), k, order[i][k]),
                              i);
        } else {
          BOOST_REQUIRE_EQUAL(closure.insert(viewOf(order[i])), i);
        }
        if (i % 17 == 0 || i + 1 == order.size()) checkMetaValues(closure);
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(construction_equals_brute_force_closure) {
  std::mt19937 rng(4242);
  for (const size_t nDim : {1, 2, 4, 9, 30}) {
    for (const size_t nnz : {size_t{1}, size_t{3}}) {
      BOOST_TEST_CONTEXT("nDim " << nDim << ", nnz " << nnz) {
        const LvlMIVec mis = randomMIs(nDim, nDim == 1 ? 3 : 40, 4, nnz, rng);
        const MIDownwardsClosure closure(mis);
        for (size_t i = 0; i < mis.size(); i++) BOOST_CHECK(closure[i] == mis[i]);
        std::set<MI> set;
        for (size_t idx = 0; idx < closure.size(); idx++) set.insert(toMI(closure[idx]));
        BOOST_CHECK(set == bruteForceClosure(mis.getView()));
        BOOST_CHECK(closure.getMIs().isDownwardsClosed());
        checkMetaValues(closure);
        for (size_t idx = 0; idx < closure.size(); idx++) {
          BOOST_CHECK_EQUAL(closure.find(closure[idx]), idx);
        }
        // A copy grows on independently: an admissible forward neighbour of a maximal one
        MIDownwardsClosure grown = closure;
        for (size_t idx = 0; idx < grown.size(); idx++) {
          MI next = toMI(grown[idx]);
          next[0]++;
          if (!grown.isMaximal(idx) || !admissible(set, next)) continue;
          const size_t added = grown.insertNeighbour(idx, 0, next[0]);
          BOOST_CHECK(grown[added] == viewOf(next));
          checkMetaValues(grown);
          BOOST_CHECK_EQUAL(closure.size() + 1, grown.size());
          break;
        }
      }
    }
  }
}

/// A permutation renumbers the multi-indices with their level sums and flags (built index and
/// lazy index); the set and the lookups stay.
BOOST_AUTO_TEST_CASE(permute_and_same_set) {
  std::mt19937 rng(777);
  const std::vector<MI> order = randomAdmissibleSequence(5, 120, rng);
  const LvlMIVec mis = prefixOf(order, order.size());
  for (const bool assumeClosed : {false, true}) {
    BOOST_TEST_CONTEXT("assumeDownwardsClosed " << assumeClosed) {
      const MIDownwardsClosure original(mis, assumeClosed);
      MIDownwardsClosure permuted = original;
      std::vector<size_t> perm(original.size());
      std::iota(perm.begin(), perm.end(), size_t{0});
      std::shuffle(perm.begin(), perm.end(), rng);
      permuted.permute(perm);
      for (size_t i = 0; i < perm.size(); i++) {
        BOOST_CHECK(permuted[i] == original[perm[i]]);
        BOOST_CHECK_EQUAL(permuted.getLvlSum(i), original.getLvlSum(perm[i]));
        BOOST_CHECK_EQUAL(permuted.find(permuted[i]), i);
      }
      checkMetaValues(permuted);
      BOOST_CHECK(permuted.sameSet(original) && original.sameSet(permuted));
      BOOST_CHECK(!(permuted == original));
      BOOST_CHECK(!MIDownwardsClosure(prefixOf(order, order.size() - 1)).sameSet(original));
    }
  }
  // Same size, different sets; different dimensionalities
  BOOST_CHECK(!MIDownwardsClosure(LvlMIVec{{1, 0}}).sameSet(MIDownwardsClosure(LvlMIVec{{0, 1}})));
  BOOST_CHECK(!MIDownwardsClosure(3).sameSet(MIDownwardsClosure(4)));
  BOOST_CHECK(MIDownwardsClosure(3).sameSet(MIDownwardsClosure(3)));
}

BOOST_AUTO_TEST_CASE(empty_and_root_only) {
  MIDownwardsClosure closure(3);
  BOOST_CHECK_EQUAL(closure.size(), 0U);
  BOOST_CHECK_EQUAL(closure.maxLvl(2), 0U);
  BOOST_CHECK_EQUAL(closure.find(viewOf(MI{0, 0, 0})), NOT_FOUND);
  BOOST_CHECK_EQUAL(closure.insert(viewOf(MI{0, 0, 0})), 0U);
  BOOST_CHECK(closure.isMaximal(0));
  BOOST_CHECK_EQUAL(closure.backwardNeighbour(0, 1), NOT_FOUND);
  BOOST_CHECK_EQUAL(closure.insertNeighbour(0, 1, 1), 1U);
  BOOST_CHECK(!closure.isMaximal(0));
  BOOST_CHECK(closure.isMaximal(1));
  BOOST_CHECK_EQUAL(closure.forwardNeighbour(0, 1), 1U);
  BOOST_CHECK_EQUAL(closure.maxLvl(1), 1U);
  const MIDownwardsClosure fromEmpty{LvlMIVec(3, 0)};
  BOOST_CHECK_EQUAL(fromEmpty.size(), 0U);
}

BOOST_AUTO_TEST_CASE(hash_index) {
  MIHashIndex index;
  std::vector<uint64_t> keys;
  std::mt19937_64 rng(99);
  for (size_t i = 0; i < 1000; i++) {
    keys.push_back(i % 7 == 0 && i > 0 ? keys[i - 1] : rng());  // some equal hashes
    BOOST_REQUIRE_EQUAL(index.append(keys.back()), i);
  }
  BOOST_CHECK_EQUAL(index.size(), keys.size());
  for (size_t i = 0; i < keys.size(); i++) {
    BOOST_CHECK_EQUAL(index.hash(i), keys[i]);
    BOOST_CHECK_EQUAL(index.find(keys[i], [&](const size_t j) { return j == i; }), i);
  }
  BOOST_CHECK_EQUAL(index.find(keys[5], [](size_t) { return false; }), MIHashIndex::NOT_FOUND);
  index.clear();
  BOOST_CHECK_EQUAL(index.size(), 0U);
  BOOST_CHECK_EQUAL(index.find(keys[5], [](size_t) { return true; }), MIHashIndex::NOT_FOUND);
}

BOOST_AUTO_TEST_SUITE_END()
