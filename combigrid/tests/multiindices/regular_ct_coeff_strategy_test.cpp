// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file regular_ct_coeff_strategy_test.cpp
 * @brief Boost.Test cases for the coefficients of @c RegularCTCoeffStrategy (the batch computation
 * of a @c CTCoeffMIClosure built from a closed set) against hand-computed values and a brute-force
 * evaluation of the defining sum.
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/tools/old/interface.hpp>
#include <boost/test/unit_test.hpp>
#include <boost/test/unit_test_log.hpp>
#include <boost/test/unit_test_suite.hpp>

#include <set>
#include <sgpp/base/tools/RandomNumberGenerator.hpp>
#include <sgpp/combigrid/constants.hpp>
#include <sgpp/combigrid/multiindices/ct_coeff_mi_closure.hpp>
#include <sgpp/combigrid/tools/sparse_grid_generation_instructions/complete_sparse_grid_generation.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <vector>

using namespace sgpp::combigrid;

namespace {

/// Brute force: c_l = sum over e in {0,1}^d with l + e in the set of (-1)^|e|_1.
std::vector<int> bruteForceCTCoeffs(const LvlMIVec& miVec) {
  std::set<std::vector<LvlType>> set;
  for (size_t i = 0; i < miVec.nMI(); i++) {
    set.emplace(miVec[i].begin(), miVec[i].end());
  }
  const size_t nDim = miVec.nDim();
  std::vector<int> coeffs(miVec.nMI(), 0);
  for (size_t i = 0; i < miVec.nMI(); i++) {
    for (size_t e = 0; e < (size_t{1} << nDim); e++) {
      std::vector<LvlType> mi(miVec[i].begin(), miVec[i].end());
      int sign = 1;
      for (size_t k = 0; k < nDim; k++) {
        if ((e >> k) & 1) {
          mi[k]++;
          sign = -sign;
        }
      }
      if (set.contains(mi)) coeffs[i] += sign;
    }
  }
  return coeffs;
}

/// The coefficients of the closure taken over from the closed set @p miVec (batch computation).
std::vector<int> closureCoeffs(const LvlMIVec& miVec) {
  const CTCoeffMIClosure closure(miVec, /*assumeDownwardsClosed=*/true);
  return std::vector<int>(closure.getCoefficients().begin(), closure.getCoefficients().end());
}

}  // namespace

static sgpp::base::RandomNumberGenerator& randGen =
    sgpp::base::RandomNumberGenerator::getInstance();

BOOST_AUTO_TEST_SUITE(regular_ct_coeff_strategy)

BOOST_AUTO_TEST_CASE(Simple1DExample) {
  const LvlMIVec miVec{{0}, {1}, {2}};

  BOOST_CHECK(miVec.isDownwardsClosed());

  const std::vector<int> result1 = bruteForceCTCoeffs(miVec);
  const std::vector<int> result2 = closureCoeffs(miVec);

  const std::vector<int> expected{0, 0, 1};

  BOOST_CHECK_EQUAL_COLLECTIONS(result1.begin(), result1.end(), expected.begin(), expected.end());
  BOOST_CHECK_EQUAL_COLLECTIONS(result2.begin(), result2.end(), expected.begin(), expected.end());
}

BOOST_AUTO_TEST_CASE(Simple2DExample) {
  const LvlMIVec miVec{{0, 0}, {0, 1}, {0, 2}, {0, 3}, {1, 0},
                       {1, 1}, {1, 2}, {2, 0}, {3, 0}, {4, 0}};

  BOOST_CHECK(miVec.isDownwardsClosed());

  const std::vector<int> result1 = bruteForceCTCoeffs(miVec);
  const std::vector<int> result2 = closureCoeffs(miVec);

  const std::vector<int> expected{0, 0, -1, 1, -1, 0, 1, 0, 0, 1};

  BOOST_CHECK_EQUAL_COLLECTIONS(result1.begin(), result1.end(), expected.begin(), expected.end());
  BOOST_CHECK_EQUAL_COLLECTIONS(result2.begin(), result2.end(), expected.begin(), expected.end());
}

BOOST_AUTO_TEST_CASE(Simple3DExample) {
  const LvlMIVec miVec{{0, 0, 0}, {0, 0, 1}, {0, 0, 2}, {0, 1, 0},
                       {0, 1, 1}, {0, 1, 2}, {0, 2, 0}, {1, 0, 0}};

  BOOST_CHECK(miVec.isDownwardsClosed());

  const std::vector<int> result1 = bruteForceCTCoeffs(miVec);
  const std::vector<int> result2 = closureCoeffs(miVec);

  const std::vector<int> expected{-1, 0, 0, -1, 0, 1, 1, 1};

  BOOST_CHECK_EQUAL_COLLECTIONS(result1.begin(), result1.end(), expected.begin(), expected.end());
  BOOST_CHECK_EQUAL_COLLECTIONS(result2.begin(), result2.end(), expected.begin(), expected.end());
}

BOOST_AUTO_TEST_CASE(RandomParallelExample) {
  randGen.setSeed();
  BOOST_TEST_CONTEXT("Seed: " + std::to_string(randGen.getSeed())) {
    // d = 2, L = 44 ... 48: 1035 ... 1225 multi-indices
    const LvlType maxLvl = 44 + static_cast<LvlType>(randGen.getUniformIndexRN(5));
    const size_t nDim = 2;

    // A complete set with at least MIN_MIS_FOR_CONCURRENCY multi-indices (parallel sweeps)
    const LvlMIVec miVec = tools::genCompleteSGMIs(maxLvl, nDim);
    BOOST_REQUIRE_GE(miVec.nMI(), constants::ct_coefficients::MIN_MIS_FOR_CONCURRENCY);

    const std::vector<int> result1 = bruteForceCTCoeffs(miVec);
    const std::vector<int> result2 = closureCoeffs(miVec);

    BOOST_CHECK_EQUAL_COLLECTIONS(result1.begin(), result1.end(), result2.begin(), result2.end());
  }
}

BOOST_AUTO_TEST_SUITE_END()
