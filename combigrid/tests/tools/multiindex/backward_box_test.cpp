// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file backward_box_test.cpp
 * @brief Boost.Test cases for @c tools::mi::forEachInBackwardBox: the order and the signs of the
 * visits, every multi-index of the box exactly once, the limit of the non-zero components.
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/tools/context.hpp>
#include <boost/test/unit_test.hpp>

#include <algorithm>
#include <cstddef>
#include <map>
#include <random>
#include <sgpp/combigrid/multiindices/mi_downwards_closure.hpp>
#include <sgpp/combigrid/multiindices/multiindex_vector.hpp>
#include <sgpp/combigrid/tools/multiindex/backward_box.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <stdexcept>
#include <utility>
#include <vector>

#include "../../multiindices/mi_closure_test_tools.hpp"

using sgpp::combigrid::MIDownwardsClosure;
using sgpp::combigrid::tools::mi::forEachInBackwardBox;
using namespace mi_closure_test;  // NOLINT(build/namespaces)

namespace {

/// The visited multi-indices with their signs, in the order of the visits.
std::vector<std::pair<MI, int>> visitsOf(const MIDownwardsClosure& closure, const size_t idx) {
  std::vector<std::pair<MI, int>> visits;
  std::vector<LvlType> probe(closure.nDim());
  forEachInBackwardBox(closure, idx, probe, [&](const size_t j, const int sign) {
    visits.emplace_back(toMI(closure.getMI(j)), sign);
  });
  return visits;
}

}  // namespace

BOOST_AUTO_TEST_SUITE(backward_box)

BOOST_AUTO_TEST_CASE(gray_code_order) {
  const MIDownwardsClosure closure(LvlMIVec{{2, 0, 1, 3}});
  // One component changes per step
  const std::vector<std::pair<MI, int>> expected{
      {{2, 0, 1, 3}, 1}, {{1, 0, 1, 3}, -1}, {{1, 0, 0, 3}, 1}, {{2, 0, 0, 3}, -1},
      {{2, 0, 0, 2}, 1}, {{1, 0, 0, 2}, -1}, {{1, 0, 1, 2}, 1}, {{2, 0, 1, 2}, -1}};
  BOOST_CHECK(visitsOf(closure, closure.find(viewOf({2, 0, 1, 3}))) == expected);
  // The root: only itself
  const std::vector<std::pair<MI, int>> root{{{0, 0, 0, 0}, 1}};
  BOOST_CHECK(visitsOf(closure, closure.find(viewOf({0, 0, 0, 0}))) == root);
}

BOOST_AUTO_TEST_CASE(visits_the_box_once_with_the_signs_of_the_increment) {
  std::mt19937 rng(3);
  for (const size_t nDim : {size_t{1}, size_t{3}, size_t{6}, size_t{40}}) {
    const std::vector<MI> order = randomAdmissibleSequence(nDim, nDim == 1 ? 10 : 200, rng);
    const MIDownwardsClosure closure(prefixOf(order, order.size()));
    for (size_t idx = 0; idx < closure.size(); idx++) {
      BOOST_TEST_CONTEXT("d " << nDim << ", multi-index " << idx) {
        const MI mi = toMI(closure.getMI(idx));
        // All l - z, built dimension by dimension
        std::map<MI, int> expected{{mi, 1}};
        for (size_t dim = 0; dim < nDim; dim++) {
          if (mi[dim] == 0) continue;
          for (const auto& [upper, sign] : std::map<MI, int>(expected)) {
            MI lower = upper;
            lower[dim]--;
            expected[lower] = -sign;
          }
        }
        const std::vector<std::pair<MI, int>> visits = visitsOf(closure, idx);
        BOOST_CHECK_EQUAL(visits.size(), expected.size());
        BOOST_CHECK((std::map<MI, int>(visits.begin(), visits.end()) == expected));
      }
    }
  }
}

#ifdef NDEBUG
// A downwards-closed set cannot hold such a multi-index (at least 2^63 entries); the debug build
// checks the promise of assumeDownwardsClosed.
BOOST_AUTO_TEST_CASE(too_many_non_zero_components_throw_before_the_first_visit) {
  const MI ones(63, 1);
  const MIDownwardsClosure closure(prefixOf({ones}, 1), /*assumeDownwardsClosed=*/true);
  std::vector<LvlType> probe(ones.size());
  size_t nVisits = 0;
  BOOST_CHECK_THROW(forEachInBackwardBox(closure, 0, probe, [&](size_t, int) { nVisits++; }),
                    std::length_error);
  BOOST_CHECK_EQUAL(nVisits, 0U);
}
#endif

BOOST_AUTO_TEST_SUITE_END()
