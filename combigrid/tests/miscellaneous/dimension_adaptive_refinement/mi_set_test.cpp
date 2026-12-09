// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file mi_set_test.cpp
 * @brief Boost.Test cases for the multi-index set of the dimension-adaptive refinement
 * (@c misc::dim_adapt_ref::MISet, @c MIKeyIndex, @c MIRecordMap): incremental coefficients ==
 * @c tools::computeCTCoeffs at every prefix of random admissible insertion sequences
 * (d = 1 ... 50), lookups (sparse probe, neighbour, dense) against a brute-force search, and the
 * record map (insert, overwrite, lookup by set index and by dense multi-index, clear).
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/tools/context.hpp>
#include <boost/test/unit_test.hpp>

#include <cstddef>
#include <cstdint>
#include <ctime>
#include <random>
#include <set>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/mi_key_index.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/mi_record_map.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/mi_set.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/sparse_mi_entry.hpp>
#include <sgpp/combigrid/multiindices/multiindex_vector.hpp>
#include <sgpp/combigrid/tools/combitech_coefficients/combitech_coefficients.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <vector>

using sgpp::combigrid::CTCoeffType;
using sgpp::combigrid::LvlMIVec;
using sgpp::combigrid::LvlMIView;
using sgpp::combigrid::LvlType;
using sgpp::combigrid::misc::dim_adapt_ref::MIKeyIndex;
using sgpp::combigrid::misc::dim_adapt_ref::MIRecordMap;
using sgpp::combigrid::misc::dim_adapt_ref::MISet;
using sgpp::combigrid::misc::dim_adapt_ref::SparseMIEntry;

namespace {

using MI = std::vector<LvlType>;

std::vector<SparseMIEntry> sparseOf(const MI& mi) {
  std::vector<SparseMIEntry> key;
  for (size_t k = 0; k < mi.size(); k++) {
    if (mi[k] != 0) key.push_back({static_cast<uint32_t>(k), mi[k]});
  }
  return key;
}

uint32_t insertMI(MISet& set, const MI& mi) {
  const std::vector<SparseMIEntry> key = sparseOf(mi);
  return set.insert(key, MIKeyIndex::hashOf(key));
}

/// Whether every backward neighbour of @p mi is in @p set.
bool admissible(const std::set<MI>& set, const MI& mi) {
  for (size_t k = 0; k < mi.size(); k++) {
    if (mi[k] == 0) continue;
    MI back = mi;
    back[k]--;
    if (!set.contains(back)) return false;
  }
  return true;
}

/// Grows a random downwards-closed set of @p nMI multi-indices from the root (each step: a random
/// member plus a random unit vector, if new and admissible), in insertion order.
std::vector<MI> randomAdmissibleSequence(const size_t nDim, const size_t nMI, std::mt19937& rng) {
  std::vector<MI> order{MI(nDim, 0)};
  std::set<MI> set{order.front()};
  std::uniform_int_distribution<size_t> dimDist(0, nDim - 1);
  while (order.size() < nMI) {
    MI next = order[std::uniform_int_distribution<size_t>(0, order.size() - 1)(rng)];
    next[dimDist(rng)]++;
    if (set.contains(next) || !admissible(set, next)) continue;
    set.insert(next);
    order.push_back(next);
  }
  return order;
}

void checkCoefficients(const MISet& set, const std::vector<MI>& order, const size_t prefix) {
  LvlMIVec vec(order.front().size(), prefix);
  for (size_t i = 0; i < prefix; i++) vec.setMI(i, order[i]);
  const std::vector<CTCoeffType> expected = sgpp::combigrid::tools::computeCTCoeffs(vec);
  for (size_t i = 0; i < prefix; i++) BOOST_CHECK_EQUAL(set.coefficient(i), expected[i]);
}

}  // namespace

BOOST_AUTO_TEST_SUITE(dim_adapt_ref_mi_set)

BOOST_AUTO_TEST_CASE(incremental_coefficients_match_computeCTCoeffs) {
  const auto seed = static_cast<unsigned>(std::time(nullptr));
  BOOST_TEST_MESSAGE("Seed: " << seed);
  std::mt19937 rng(seed);
  for (const size_t nDim : {1, 2, 3, 5, 10, 20, 50}) {
    BOOST_TEST_CONTEXT("nDim " << nDim << ", seed " << seed) {
      const size_t nMI = nDim == 1 ? 12 : 300;
      const std::vector<MI> order = randomAdmissibleSequence(nDim, nMI, rng);
      MISet set(nDim);
      for (size_t i = 0; i < order.size(); i++) {
        BOOST_REQUIRE_EQUAL(insertMI(set, order[i]), i);
        if (i % 37 == 0 || i + 1 == order.size()) checkCoefficients(set, order, i + 1);
      }
      for (size_t k = 0; k < nDim; k++) {
        LvlType maxLvl = 0;
        for (const MI& mi : order) maxLvl = std::max(maxLvl, mi[k]);
        BOOST_CHECK_EQUAL(set.maxLvl(k), maxLvl);
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(lookups_match_brute_force) {
  std::mt19937 rng(12345);
  const size_t nDim = 7;
  const std::vector<MI> order = randomAdmissibleSequence(nDim, 400, rng);
  MISet set(nDim);
  for (const MI& mi : order) insertMI(set, mi);
  const auto indexOf = [&](const MI& mi) -> uint32_t {
    for (size_t i = 0; i < order.size(); i++) {
      if (order[i] == mi) return static_cast<uint32_t>(i);
    }
    return MISet::NONE;
  };
  for (uint32_t idx = 0; idx < order.size(); idx++) {
    const MI& mi = order[idx];
    BOOST_CHECK(set.levels(idx) == LvlMIView(mi.data(), nDim));
    BOOST_CHECK_EQUAL(set.findDense(LvlMIView(mi.data(), nDim)), idx);
    BOOST_CHECK_EQUAL(set.find(sparseOf(mi), MIKeyIndex::hashOf(sparseOf(mi))), idx);
    for (uint32_t k = 0; k < nDim; k++) {
      for (const LvlType lvl : {LvlType{0}, mi[k] + 1, mi[k] > 0 ? mi[k] - 1 : 0u}) {
        MI neighbour = mi;
        neighbour[k] = lvl;
        BOOST_CHECK_EQUAL(set.findNeighbour(idx, k, lvl), indexOf(neighbour));
      }
    }
  }
  // A probe with zero components (skipped) finds the same multi-index
  const MI& some = order[order.size() / 2];
  std::vector<SparseMIEntry> probe;
  for (uint32_t k = 0; k < nDim; k++) probe.push_back({k, some[k]});
  BOOST_CHECK_EQUAL(set.find(probe, MIKeyIndex::hashOf(probe)), indexOf(some));
  const MI absent(nDim, 99);
  BOOST_CHECK_EQUAL(set.findDense(LvlMIView(absent.data(), nDim)), MISet::NONE);
}

BOOST_AUTO_TEST_CASE(record_map) {
  std::mt19937 rng(777);
  const size_t nDim = 4;
  const std::vector<MI> order = randomAdmissibleSequence(nDim, 200, rng);
  MISet set(nDim);
  for (const MI& mi : order) insertMI(set, mi);

  MIRecordMap<double> map;
  for (uint32_t idx = 0; idx < set.size(); idx += 2) map.insert(set, idx, 1.5 * idx);
  BOOST_CHECK_EQUAL(map.size(), (set.size() + 1) / 2);
  for (uint32_t idx = 0; idx < set.size(); idx++) {
    const double* record = map.find(set, idx);
    BOOST_CHECK_EQUAL(record != nullptr, idx % 2 == 0);
    if (record != nullptr) BOOST_CHECK_EQUAL(*record, 1.5 * idx);
    const double* dense = map.find(set.levels(idx));
    BOOST_CHECK_EQUAL(dense, record);
  }
  // The same multi-indices in another set (other numbering) find the same records
  MISet reversed(nDim);
  std::vector<MI> sorted(order.begin(), order.end());
  std::ranges::sort(sorted);  // lexicographic order is admissible
  for (const MI& mi : sorted) insertMI(reversed, mi);
  for (uint32_t idx = 0; idx < reversed.size(); idx++) {
    BOOST_CHECK_EQUAL(map.find(reversed, idx), map.find(reversed.levels(idx)));
  }
  map.insert(set, 0, -1.0);
  BOOST_CHECK_EQUAL(*map.find(set, 0), -1.0);
  BOOST_CHECK_EQUAL(map.size(), (set.size() + 1) / 2);
  BOOST_CHECK_GT(map.memoryBytes(), 0U);
  map.clear();
  BOOST_CHECK_EQUAL(map.size(), 0U);
  BOOST_CHECK(map.find(set, 0) == nullptr);
}

BOOST_AUTO_TEST_SUITE_END()
