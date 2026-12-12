// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file mi_downwards_closure_maxima_test.cpp
 * @brief Boost.Test cases for the maxima of a multi-index list through its downwards closure: the
 * per-dimension maxima (@c MIDownwardsClosure::maxLvls) and the Pareto maxima (the maximal
 * multi-indices of the closure, @c MIDownwardsClosure::isMaximal) against brute force.
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/unit_test.hpp>

#include <algorithm>
#include <cstddef>
#include <set>
#include <sgpp/base/tools/RandomNumberGenerator.hpp>
#include <sgpp/combigrid/multiindices/mi_downwards_closure.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <string>
#include <vector>

#include "mi_closure_test_tools.hpp"

using sgpp::combigrid::MIDownwardsClosure;
using namespace mi_closure_test;  // NOLINT(build/namespaces)

namespace {

/// The multi-indices of @p input that no other (distinct) multi-index of @p input dominates.
std::set<MI> naiveParetoMaxima(const LvlMIVec& input) {
  std::set<MI> maxima;
  for (size_t i = 0; i < input.size(); i++) {
    bool dominated = false;
    for (size_t j = 0; j < input.size() && !dominated; j++) {
      dominated = !(input[j] == input[i]) && input[j] >= input[i];
    }
    if (!dominated) maxima.insert(toMI(input[i]));
  }
  return maxima;
}

/// Checks that the maximal multi-indices of the closure of @p input are its Pareto maxima.
void checkParetoMaxima(const LvlMIVec& input) {
  const MIDownwardsClosure closure(input);
  std::set<MI> maximal;
  for (size_t idx = 0; idx < closure.size(); idx++) {
    if (closure.isMaximal(idx)) maximal.insert(toMI(closure[idx]));
  }
  BOOST_CHECK(maximal == naiveParetoMaxima(input));
}

/// Random multi-indices with entries in [0, maxVal].
LvlMIVec randomMIVec(const size_t nDim, const size_t nMI, const size_t maxVal) {
  sgpp::base::RandomNumberGenerator& randGen = sgpp::base::RandomNumberGenerator::getInstance();
  LvlMIVec mis(nDim, nMI);
  for (size_t miIdx = 0; miIdx < nMI; miIdx++) {
    for (size_t dim = 0; dim < nDim; dim++) {
      mis(miIdx, dim) = static_cast<LvlType>(randGen.getUniformIndexRN(maxVal + 1));
    }
  }
  return mis;
}

}  // namespace

BOOST_AUTO_TEST_SUITE(mi_downwards_closure_max_lvls)

BOOST_AUTO_TEST_CASE(Basic) {
  const MIDownwardsClosure closure2(LvlMIVec{{1, 3}, {4, 2}, {0, 5}});
  BOOST_CHECK(closure2.maxLvls()[0] == 4 && closure2.maxLvls()[1] == 5);
  const MIDownwardsClosure closure3(LvlMIVec{{1, 0, 2}, {0, 3, 1}, {2, 1, 0}});
  BOOST_CHECK(closure3.maxLvl(0) == 2 && closure3.maxLvl(1) == 3 && closure3.maxLvl(2) == 2);
  const MIDownwardsClosure single(LvlMIVec{{7, 0, 9}});
  BOOST_CHECK(single.maxLvl(0) == 7 && single.maxLvl(1) == 0 && single.maxLvl(2) == 9);
}

BOOST_AUTO_TEST_CASE(OrderIndependence) {
  const MIDownwardsClosure a(LvlMIVec{{1, 3}, {4, 2}});
  const MIDownwardsClosure b(LvlMIVec{{4, 2}, {1, 3}});
  BOOST_CHECK(std::ranges::equal(a.maxLvls(), b.maxLvls()));
  BOOST_CHECK(a.sameSet(b));
  BOOST_CHECK(!(a == b));  // different sequences
}

BOOST_AUTO_TEST_CASE(LargeLevels) {
  const MIDownwardsClosure closure(LvlMIVec{{1000, 1}, {2, 999}});
  BOOST_CHECK_EQUAL(closure.maxLvl(0), 1000U);
  BOOST_CHECK_EQUAL(closure.maxLvl(1), 999U);
}

BOOST_AUTO_TEST_SUITE_END()

BOOST_AUTO_TEST_SUITE(mi_downwards_closure_pareto_maxima)

BOOST_AUTO_TEST_CASE(Staircase) {
  checkParetoMaxima(LvlMIVec{{1, 6}, {2, 5}, {3, 5}, {4, 5}, {4, 4}, {5, 3}, {5, 2}, {6, 1}});
}

BOOST_AUTO_TEST_CASE(Duplicates) {
  checkParetoMaxima(LvlMIVec{{1, 6}, {2, 5}, {4, 4}, {4, 5}, {4, 4}, {5, 3}, {5, 2}, {6, 1}});
}

BOOST_AUTO_TEST_CASE(ClosedSet) {
  checkParetoMaxima(LvlMIVec{{0, 0}, {1, 0}, {0, 1}, {2, 0}, {1, 1}});
}

BOOST_AUTO_TEST_CASE(Random) {
  sgpp::base::RandomNumberGenerator& randGen = sgpp::base::RandomNumberGenerator::getInstance();
  randGen.setSeed();
  BOOST_TEST_CONTEXT("Seed: " + std::to_string(randGen.getSeed())) {
    for (const size_t nDim : {1, 2, 4}) {
      checkParetoMaxima(randomMIVec(nDim, 20, nDim == 4 ? 3 : 9));
    }
    checkParetoMaxima(randomMIVec(2, 2000, 60));  // many dominated multi-indices
  }
}

BOOST_AUTO_TEST_SUITE_END()
