// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file complete_sparse_grid_generation_instruction_test.cpp
 * @brief Boost.Test cases verifying that @c CompleteSGGenInstr produces the expected level
 * multi-indices with a non-zero combination coefficient (count, uniqueness, level sums).
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/tools/context.hpp>
#include <boost/test/tools/old/interface.hpp>
#include <boost/test/unit_test.hpp>
#include <boost/test/unit_test_suite.hpp>

#include <cassert>
#include <sgpp/base/tools/RandomNumberGenerator.hpp>
#include <sgpp/combigrid/constants.hpp>
#include <sgpp/combigrid/multiindices/ct_coeff_mi_closure.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/tools/math/binomial.hpp>
#include <sgpp/combigrid/tools/multiindex/multiindex_utilities.hpp>
#include <sgpp/combigrid/type_defs.hpp>

using namespace sgpp::combigrid;

static sgpp::base::RandomNumberGenerator& randGen =
    sgpp::base::RandomNumberGenerator::getInstance();

namespace {

size_t requiredNumberOfMIs(const size_t nDim, const LvlType maxLvl) {
  if (nDim == 0) {
    return 0;
  }

  LvlType minSum = 0;
  if (nDim <= maxLvl) {
    minSum = maxLvl - static_cast<LvlType>(nDim - 1);
  }

  size_t totalNumber = 0;
  for (LvlType sum = minSum; sum <= maxLvl; sum++) {
    const size_t n = tools::binomial(sum + nDim - 1, nDim - 1);
    totalNumber += n;
  }

  return totalNumber;
}

/// The multi-indices of the generated closure of @p instr with a non-zero coefficient, in order.
LvlMIVec genNonZeroMIs(const CompleteSGGenInstr& instr) {
  const CTCoeffMIClosure closure = instr.genCTCoeffMIClosure();
  LvlMIVec result(closure.nDim(), 0);
  for (size_t idx = 0; idx < closure.size(); idx++) {
    if (closure.getCoefficient(idx) != 0) result.push_back(closure.getMI(idx));
  }
  return result;
}

bool checkForDuplicates(const LvlMIVec& miVec) {
  bool foundDuplicate = false;

  // Separate parallel and for constructs: the loop of a combined 'parallel for' is implicitly
  // nowait and must not be cancelled. Cancellation only takes effect with OMP_CANCELLATION=true,
  // so the shared flag additionally lets all threads skip their remaining iterations early.
#pragma omp parallel shared(foundDuplicate)
  {
#pragma omp for schedule(guided)
    for (size_t i = 0; i < miVec.nMI(); i++) {
      bool alreadyFound;
#pragma omp atomic read
      alreadyFound = foundDuplicate;
      if (alreadyFound) {
        continue;
      }

      for (size_t j = i + 1; j < miVec.nMI(); j++) {
        if (miVec[i] == miVec[j]) {
          const LvlMI mi1 = miVec[i];
          const LvlMI mi2 = miVec[j];

#pragma omp atomic write
          foundDuplicate = true;
#pragma omp cancel for
          break;
        }
      }
#pragma omp cancellation point for
    }
  }

  return foundDuplicate;
}

}  // namespace

BOOST_AUTO_TEST_SUITE(CompleteSGGenInstr_genCompleteMIVec)

BOOST_AUTO_TEST_CASE(Random1D) {
  randGen.setSeed();
  BOOST_TEST_CONTEXT("Seed: " + std::to_string(randGen.getSeed())) {
    const LvlType maxLvl = static_cast<LvlType>(randGen.getUniformIndexRN(100));

    const CompleteSGGenInstr instr(maxLvl, 1);
    const LvlMIVec result = genNonZeroMIs(instr);

    BOOST_CHECK_MESSAGE(result.nDim() == 1, "Seed: " << randGen.getSeed());
    BOOST_CHECK_MESSAGE(result.nMI() == 1, "Seed: " << randGen.getSeed());
    BOOST_CHECK_MESSAGE(result(0, 0) == maxLvl, "Seed: " << randGen.getSeed());
  }
}

BOOST_AUTO_TEST_CASE(RandomSerial) {
  randGen.setSeed();
  BOOST_TEST_CONTEXT("Seed: " + std::to_string(randGen.getSeed())) {
    const LvlType maxLvl = static_cast<LvlType>(randGen.getUniformIndexRN(10));
    const size_t nDim = randGen.getUniformIndexRN(6);

    const CompleteSGGenInstr instr(maxLvl, nDim);
    const LvlMIVec result = genNonZeroMIs(instr);

    const size_t expectedMICnt = requiredNumberOfMIs(nDim, maxLvl);

    BOOST_CHECK(result.nDim() == nDim);
    BOOST_CHECK(result.nMI() == expectedMICnt);
    BOOST_CHECK(!checkForDuplicates(result));

    for (size_t miIdx = 0; miIdx < result.nMI(); miIdx++) {
      const LvlType componentSum = result[miIdx].sumOfElems();
      BOOST_CHECK_MESSAGE(componentSum <= maxLvl, "MI at idx '"
                                                      << miIdx << "' has a sum of '" << componentSum
                                                      << "', which is larger than the maxLvl '"
                                                      << maxLvl << "'!");

      if (componentSum > maxLvl) {
        break;
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(RandomParallel) {
  randGen.setSeed();
  BOOST_TEST_CONTEXT("Seed: " + std::to_string(randGen.getSeed())) {
    const LvlType maxLvl = 12 + static_cast<LvlType>(randGen.getUniformIndexRN(3));
    const size_t nDim = 4 + randGen.getUniformIndexRN(3);

    const CompleteSGGenInstr instr(maxLvl, nDim);
    const LvlMIVec result = genNonZeroMIs(instr);

    const size_t expectedMICnt = requiredNumberOfMIs(nDim, maxLvl);

    // Enough mis for concurrency?
    const size_t minMICntForConcurrency =
        std::max(constants::sg_gen_instr::CSG_MIN_MI_FOR_CONCURRENCY,
                 2 * constants::sg_gen_instr::FSG_MIN_MI_PER_THREAD);
    BOOST_CHECK_MESSAGE(expectedMICnt >= minMICntForConcurrency,
                        "Not enough mis for concurrency! Test will generate '"
                            << expectedMICnt << "' mis but at least '" << minMICntForConcurrency
                            << "' are required for concurrency");

    // Is result right?
    BOOST_CHECK(result.nDim() == nDim);
    BOOST_CHECK(result.nMI() == expectedMICnt);
    BOOST_CHECK(!checkForDuplicates(result));

#pragma omp parallel for schedule(static)
    for (size_t miIdx = 0; miIdx < result.nMI(); miIdx++) {
      const LvlType componentSum = result[miIdx].sumOfElems();

      if (componentSum > maxLvl) {  // Pre check (BOOST struggles with concurrency)
        BOOST_REQUIRE_MESSAGE(componentSum <= maxLvl,
                              "MI at idx '" << miIdx << "' has a sum of '" << componentSum
                                            << "', which is larger than the maxLvl '" << maxLvl
                                            << "'!");
      }
    }
  }
}

BOOST_AUTO_TEST_SUITE_END()