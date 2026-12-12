// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file full_sparse_grid_generation_test.cpp
 * @brief Boost.Test cases for the full-SG generator helpers in
 * @c tools::complete_sg_gen (multi-index enumeration, combination
 * coefficient computation).
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/tools/old/interface.hpp>
#include <boost/test/unit_test.hpp>
#include <boost/test/unit_test_suite.hpp>

#include <algorithm>
#include <sgpp/base/tools/RandomNumberGenerator.hpp>
#include <sgpp/combigrid/tools/math/binomial.hpp>
#include <sgpp/combigrid/tools/multiindex/multiindex_utilities.hpp>
#include <sgpp/combigrid/tools/sparse_grid_generation_instructions/complete_sparse_grid_generation.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <vector>

#include "../../multiindices/ct_coeff_test_oracle.hpp"

using namespace sgpp::combigrid;

static sgpp::base::RandomNumberGenerator& randGen =
    sgpp::base::RandomNumberGenerator::getInstance();

BOOST_AUTO_TEST_SUITE(Tools_getBarPosOfMIIdx)

BOOST_AUTO_TEST_CASE(Simple3DTest) {
  const std::vector<size_t> nMIs{1, 1 + 3, 1 + 3 + 6};

  // Sum = 0 (SumIdx = 0)
  std::vector<size_t> barPos = tools::complete_sg_gen::getBarPosOfMIIdx(0, nMIs, 0, 1, 3);
  std::vector<size_t> expected{0, 1};
  BOOST_CHECK_EQUAL_COLLECTIONS(barPos.begin(), barPos.end(), expected.begin(), expected.end());

  // Sum = 1 (SumIdx = 1)
  barPos = tools::complete_sg_gen::getBarPosOfMIIdx(1, nMIs, 1, 2, 3);
  expected = {0, 1};
  BOOST_CHECK_EQUAL_COLLECTIONS(barPos.begin(), barPos.end(), expected.begin(), expected.end());

  barPos = tools::complete_sg_gen::getBarPosOfMIIdx(2, nMIs, 1, 2, 3);
  expected = {0, 2};
  BOOST_CHECK_EQUAL_COLLECTIONS(barPos.begin(), barPos.end(), expected.begin(), expected.end());

  barPos = tools::complete_sg_gen::getBarPosOfMIIdx(3, nMIs, 1, 2, 3);
  expected = {1, 2};
  BOOST_CHECK_EQUAL_COLLECTIONS(barPos.begin(), barPos.end(), expected.begin(), expected.end());

  // Sum = 2 (SumIdx = 2)
  barPos = tools::complete_sg_gen::getBarPosOfMIIdx(4, nMIs, 2, 3, 3);
  expected = {0, 1};
  BOOST_CHECK_EQUAL_COLLECTIONS(barPos.begin(), barPos.end(), expected.begin(), expected.end());

  barPos = tools::complete_sg_gen::getBarPosOfMIIdx(5, nMIs, 2, 3, 3);
  expected = {0, 2};
  BOOST_CHECK_EQUAL_COLLECTIONS(barPos.begin(), barPos.end(), expected.begin(), expected.end());

  barPos = tools::complete_sg_gen::getBarPosOfMIIdx(6, nMIs, 2, 3, 3);
  expected = {0, 3};
  BOOST_CHECK_EQUAL_COLLECTIONS(barPos.begin(), barPos.end(), expected.begin(), expected.end());

  barPos = tools::complete_sg_gen::getBarPosOfMIIdx(7, nMIs, 2, 3, 3);
  expected = {1, 2};
  BOOST_CHECK_EQUAL_COLLECTIONS(barPos.begin(), barPos.end(), expected.begin(), expected.end());

  barPos = tools::complete_sg_gen::getBarPosOfMIIdx(8, nMIs, 2, 3, 3);
  expected = {1, 3};
  BOOST_CHECK_EQUAL_COLLECTIONS(barPos.begin(), barPos.end(), expected.begin(), expected.end());

  barPos = tools::complete_sg_gen::getBarPosOfMIIdx(9, nMIs, 2, 3, 3);
  expected = {2, 3};
  BOOST_CHECK_EQUAL_COLLECTIONS(barPos.begin(), barPos.end(), expected.begin(), expected.end());
}

BOOST_AUTO_TEST_CASE(RandomTest) {
  randGen.setSeed();
  BOOST_TEST_CONTEXT("Seed: " + std::to_string(randGen.getSeed())) {
    const LvlType maxLvl = (LvlType)randGen.getUniformIndexRN(10);
    const size_t nDim = 2 + randGen.getUniformIndexRN(3);  // nDim has to be at least 2

    // The sums of the non-zero coefficients: [max(0, maxLvl - (nDim - 1)), maxLvl]
    const LvlType minSum = maxLvl - std::min(maxLvl, static_cast<LvlType>(nDim - 1));
    const std::vector<size_t>& nMIs = tools::complete_sg_gen::getMICnts(minSum, maxLvl, nDim);

    size_t miIdx = 0;
    for (LvlType sum = minSum; sum <= maxLvl; sum++) {
      const size_t nMIWithSum = tools::mi::numberOfMIWithComponentSum(nDim, sum);
      const size_t maxBarPos = tools::complete_sg_gen::getMaxBarPos(sum, nDim);

      std::vector<size_t> iteratedBarPos = tools::complete_sg_gen::initBarPos(nDim);

      for (size_t i = 0; i < nMIWithSum; i++) {
        const std::vector<size_t> resolvedBarPos =
            tools::complete_sg_gen::getBarPosOfMIIdx(miIdx, nMIs, sum - minSum, maxBarPos, nDim);

        BOOST_CHECK_EQUAL_COLLECTIONS(iteratedBarPos.begin(), iteratedBarPos.end(),
                                      resolvedBarPos.begin(), resolvedBarPos.end());

        tools::complete_sg_gen::incrementBarPos(iteratedBarPos, maxBarPos);
        miIdx++;
      }
    }
  }
}

BOOST_AUTO_TEST_SUITE_END()

BOOST_AUTO_TEST_SUITE(Tools_genCoeffForFullSG)

BOOST_AUTO_TEST_CASE(RandomTest) {
  randGen.setSeed();
  BOOST_TEST_CONTEXT("Seed: " + std::to_string(randGen.getSeed())) {
    const LvlType maxLvl = (LvlType)randGen.getUniformIndexRN(14);
    const size_t nDim = randGen.getUniformIndexRN(4);

    // All multi-indices with |l|_1 <= maxLvl (a downwards-closed set), incl. coefficient 0
    const LvlMIVec miVec = tools::genCompleteSGMIs(maxLvl, nDim);
    const std::vector<CTCoeffType> coeff = tools::genCompleteSGCoeffs(maxLvl, nDim);
    const std::vector<CTCoeffType> expectedCoeff1 = ct_coeff_test_oracle::ctCoeffsOf(miVec);

    BOOST_CHECK_MESSAGE(miVec.nMI() == coeff.size(), "The number of mis differs between '"
                                                         << miVec.nMI() << "' from the MIVec and '"
                                                         << coeff.size()
                                                         << "' from the coeff vector.");

    for (size_t miIdx = 0; miIdx < coeff.size(); miIdx++) {
      const LvlType sum = miVec[miIdx].sumOfElems();
      const LvlType diffToMaxLvl = maxLvl - sum;
      CTCoeffType expectedCoeff2 =
          tools::binomial((CTCoeffType)(nDim - 1), (CTCoeffType)(diffToMaxLvl));
      if (diffToMaxLvl % 2 == 1) {
        expectedCoeff2 *= -1;
      }

      BOOST_CHECK_MESSAGE(coeff[miIdx] == expectedCoeff1[miIdx],
                          "The coefficient at index '"
                              << miIdx << "' differs. The result states a coeff of '"
                              << coeff[miIdx] << "', whereas the first expected coeff states '"
                              << expectedCoeff1[miIdx] << "'.");
      BOOST_CHECK_MESSAGE(coeff[miIdx] == expectedCoeff2,
                          "The coefficient at index '"
                              << miIdx << "' differs. The result states a coeff of '"
                              << coeff[miIdx] << "', whereas the second expected coeff states '"
                              << expectedCoeff2 << "'.");
    }
  }
}

BOOST_AUTO_TEST_SUITE_END()
BOOST_AUTO_TEST_SUITE(Tools_genCompleteSGMIs_order)

// The multi-indices with a non-zero coefficient come first, then those with coefficient 0; each
// part in strictly increasing sum-lex order; together all l with |l|_1 <= L (d = 1 ... 6, the
// zero part empty for d > L)
BOOST_AUTO_TEST_CASE(Non_Zero_Part_First_Each_Part_Sum_Lex) {
  for (size_t nDim = 1; nDim <= 6; nDim++) {
    for (LvlType maxLvl = 0; maxLvl <= 8; maxLvl++) {
      BOOST_TEST_CONTEXT("d " << nDim << ", L " << maxLvl) {
        const LvlMIVec mis = tools::genCompleteSGMIs(maxLvl, nDim);
        const std::vector<CTCoeffType> coeffs = tools::genCompleteSGCoeffs(maxLvl, nDim);
        BOOST_REQUIRE_EQUAL(mis.nMI(), coeffs.size());

        size_t expectedCount = 0;
        for (LvlType sum = 0; sum <= maxLvl; sum++) {
          expectedCount += tools::mi::numberOfMIWithComponentSum(nDim, sum);
        }
        BOOST_CHECK_EQUAL(mis.nMI(), expectedCount);

        const auto nNonZero = static_cast<size_t>(
            std::ranges::count_if(coeffs, [](const CTCoeffType c) { return c != 0; }));
        const auto key = [&](const size_t i) {
          std::vector<LvlType> k{mis[i].sumOfElems()};
          k.insert(k.end(), mis[i].begin(), mis[i].end());
          return k;
        };
        for (size_t i = 0; i < mis.nMI(); i++) {
          BOOST_CHECK_EQUAL(coeffs[i] != 0, i < nNonZero);
          BOOST_CHECK_LE(mis[i].sumOfElems(), maxLvl);
          if (i > 0 && i != nNonZero) BOOST_CHECK(key(i - 1) < key(i));
        }
      }
    }
  }
}

BOOST_AUTO_TEST_SUITE_END()
