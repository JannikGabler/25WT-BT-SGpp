// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <limits>
#include <sgpp/combigrid/constants.hpp>
#include <sgpp/combigrid/multiindices/multiindex_vector.hpp>
#include <sgpp/combigrid/tools/concurrency.hpp>
#include <sgpp/combigrid/tools/math/binomial.hpp>
#include <sgpp/combigrid/tools/multiindex/multiindex_utilities.hpp>
#include <sgpp/combigrid/tools/parallel/parallel_exception_capture.hpp>
#include <sgpp/combigrid/tools/sparse_grid_generation_instructions/complete_sparse_grid_generation.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <stdexcept>
#include <vector>

// TODO: Simplify (the whole tool)? -> Complete re-write
// Example: populateMIVec
namespace sgpp {
namespace combigrid {

namespace tools {

/// Part 1 (c != 0): the sums [lo, maxLvl], part 2 (c = 0): [0, lo - 1]; each part by increasing
/// sum, written at its own offset by the same (parallel) stars-and-bars enumeration.
LvlMIVec genCompleteSGMIs(const LvlType maxLvl, const size_t nDim) {
  if (nDim == 0) {
    return {0, 0};
  } else if (nDim == 1) {  // Stars and bars needs at least one bar: the level maxLvl, then 0, ...
    LvlMIVec miVec(1, static_cast<size_t>(maxLvl) + 1);
    miVec(0, 0) = maxLvl;
    for (size_t miIdx = 1; miIdx < miVec.nMI(); miIdx++) {
      miVec(miIdx, 0) = static_cast<LvlType>(miIdx - 1);
    }
    return miVec;
  }

  const LvlType lo = complete_sg_gen::minNonZeroCoeffSum(maxLvl, nDim);
  const std::vector<size_t> nonZeroCnts = complete_sg_gen::getMICnts(lo, maxLvl, nDim);
  const std::vector<size_t> zeroCnts =
      (lo > 0) ? complete_sg_gen::getMICnts(0, lo - 1, nDim) : std::vector<size_t>{0};

  LvlMIVec miVec(nDim, nonZeroCnts.back() + zeroCnts.back());
  complete_sg_gen::populateMIVec(miVec, 0, lo, maxLvl, nonZeroCnts);
  if (lo > 0) {
    complete_sg_gen::populateMIVec(miVec, nonZeroCnts.back(), 0, lo - 1, zeroCnts);
  }

  return miVec;
}

std::vector<CTCoeffType> genCompleteSGCoeffs(const LvlType maxLvl, const size_t nDim) {
  if (nDim == 0) {
    return {};
  }

  const LvlType lo = complete_sg_gen::minNonZeroCoeffSum(maxLvl, nDim);
  std::vector<CTCoeffType> coeffs = complete_sg_gen::genCoeffsOfSumRange(lo, maxLvl, nDim);
  const size_t nZero = (lo > 0) ? complete_sg_gen::getMICnts(0, lo - 1, nDim).back() : 0;

  coeffs.resize(coeffs.size() + nZero, 0);
  return coeffs;
}

/******************
Internal operations
******************/
namespace complete_sg_gen {

LvlType minNonZeroCoeffSum(const LvlType maxLvl, const size_t nDim) {
  assert(nDim >= 1);
  return maxLvl - std::min(maxLvl, static_cast<LvlType>(nDim - 1));
}

std::vector<size_t> getMICnts(const LvlType minSum, const LvlType maxSum, const size_t nDim) {
  assert(maxSum >= minSum);
  std::vector<size_t> nMIs(maxSum - minSum + 1);

  size_t acc = 0;
  for (LvlType sum = minSum; sum <= maxSum; sum++) {
    acc += mi::numberOfMIWithComponentSum(nDim, sum);
    nMIs[sum - minSum] = acc;
  }

  return nMIs;
}

void addBarPosAsMI(LvlMIVec& miVec, const size_t miIdx, const std::vector<size_t>& barPos,
                   const size_t maxBarPos) {
  assert(barPos.size() >= 1);

  miVec(miIdx, 0) = static_cast<LvlType>(barPos[0]);

  for (size_t dim = 1; dim < miVec.nDim() - 1; dim++) {
    miVec(miIdx, dim) = static_cast<LvlType>(barPos[dim] - barPos[dim - 1] - 1);
  }

  miVec(miIdx, miVec.nDim() - 1) = static_cast<LvlType>(maxBarPos - barPos[miVec.nDim() - 2]);
}

/*
nMIs: #MIs with at most sum of the idx
*/
size_t getSumIdxOfMIIdx(const size_t miIdx, const std::vector<size_t>& nMIs) {
  assert(nMIs.size() >= 1);

  for (size_t sumIdx = 0; sumIdx < nMIs.size(); sumIdx++) {
    if (miIdx < nMIs[sumIdx]) {
      return sumIdx;
    }
  }

  throw std::out_of_range("Specified mi idx is out of range (>= total number of mis)!");
}

size_t getMaxBarPos(const LvlType sum, const size_t nDim) {
  assert(sum + nDim >= 2);

  return sum + nDim - 2;
}

std::vector<size_t> initBarPos(const size_t nDim) {
  assert(nDim >= 1);

  std::vector<size_t> barPos(nDim - 1, 0);

  for (size_t dim = 0; dim < nDim - 1; dim++) {
    barPos[dim] = dim;
  }

  return barPos;
}

void incrementBarPos(std::vector<size_t>& barPos, const size_t maxBarPos) {
  for (size_t barIdx = barPos.size() - 1; barIdx != std::numeric_limits<size_t>::max(); barIdx--) {
    const size_t mostRightPos = maxBarPos - (barPos.size() - 1 - barIdx);

    if (barPos[barIdx] < mostRightPos) {
      barPos[barIdx]++;

      for (size_t rightBarIdx = barIdx + 1; rightBarIdx < barPos.size(); rightBarIdx++) {
        barPos[rightBarIdx] = barPos[rightBarIdx - 1] + 1;
      }
      return;
    }
  }
}

/*
Writes into barPos
nMIs: #MIs with at most sum of the idx
*/
std::vector<size_t> getBarPosOfMIIdx(const size_t miIdx, const std::vector<size_t>& nMIs,
                                     const size_t sumIdx, const size_t maxBarPos,
                                     const size_t nDim) {
  std::vector<size_t> barPos(nDim - 1);
  size_t miIdxLeft = miIdx - (sumIdx == 0 ? 0 : nMIs[sumIdx - 1]);

  size_t minCurBarPos = 0;
  for (size_t barIdx = 0; barIdx < barPos.size(); barIdx++) {
    const size_t barsToTheRight = barPos.size() - 1 - barIdx;
    const size_t maxCurBarPos = maxBarPos - barsToTheRight;

    for (size_t curBarPos = minCurBarPos; curBarPos <= maxCurBarPos; curBarPos++) {
      const size_t slotsLeftForTheRight = maxBarPos - curBarPos;
      const size_t nMIForCurSelection = binomial(slotsLeftForTheRight, barsToTheRight);

      if (miIdxLeft < nMIForCurSelection ||
          curBarPos == maxCurBarPos) {  // Did we find the pos of the bar with idx 'barIdx'?
        minCurBarPos = curBarPos + 1;
        barPos[barIdx] = curBarPos;
        break;
      } else {
        miIdxLeft -= nMIForCurSelection;
      }
    }
  }

  return barPos;
}

/*
Based on the mathematical stars and bars concept. The partitions go to the whole team (a
num_threads clause with fewer threads would make libgomp end the surplus threads of its pool,
which the next full-team region then creates again); each partition starts from the bar positions
of its first multi-index, so the result does not depend on the partitioning.
*/
void populateMIVec(LvlMIVec& miVec, const size_t offset, const LvlType minSum, const LvlType maxSum,
                   const std::vector<size_t>& nMIs) {
  const size_t totalNumberOfMIs = nMIs[nMIs.size() - 1];
  const std::vector<size_t> part = tools::partitionRangeForConcurrency(
      totalNumberOfMIs, constants::sg_gen_instr::CSG_MIN_MI_FOR_CONCURRENCY,
      constants::sg_gen_instr::FSG_MIN_MI_PER_THREAD);
  const size_t nPartitions = part.size() - 1;

  parallel::ParallelExceptionCapture exceptions;  // Exceptions must not leave the region

#pragma omp parallel for schedule(static) if (nPartitions > 1)
  for (size_t partIdx = 0; partIdx < nPartitions; partIdx++) {
    exceptions.run([&]() {
      populateMIVecSerial(miVec, offset, part[partIdx], part[partIdx + 1] - 1, minSum, nMIs);
    });
  }
  exceptions.rethrowIfFailed();
}

void populateMIVecSerial(LvlMIVec& miVec, const size_t offset, const size_t startIdx,
                         const size_t endIdx, const LvlType minSum,
                         const std::vector<size_t>& nMIs) {
  size_t sumIdx = getSumIdxOfMIIdx(startIdx, nMIs);
  size_t maxBarPos = getMaxBarPos(minSum + static_cast<LvlType>(sumIdx), miVec.nDim());
  std::vector<size_t> barPos = getBarPosOfMIIdx(startIdx, nMIs, sumIdx, maxBarPos, miVec.nDim());

  for (size_t miIdx = startIdx; miIdx <= endIdx; miIdx++) {
    if (miIdx >= nMIs[sumIdx]) {  // Go to the next sum
      sumIdx++;
      maxBarPos++;
      barPos = initBarPos(miVec.nDim());
    }

    addBarPosAsMI(miVec, offset + miIdx, barPos, maxBarPos);
    incrementBarPos(barPos, maxBarPos);
  }
}

std::vector<CTCoeffType> genCoeffsOfSumRange(const LvlType minSum, const LvlType maxSum,
                                             const size_t nDim) {
  const std::vector<size_t> miCnts = tools::complete_sg_gen::getMICnts(minSum, maxSum, nDim);
  const std::vector<CTCoeffType> binomials =
      complete_sg_gen::getBinomialsForCTCoeffs(minSum, maxSum, nDim);

  std::vector<CTCoeffType> coeffs(miCnts[miCnts.size() - 1]);

  for (LvlType sumIdx = 0; sumIdx <= maxSum - minSum; sumIdx++) {
    const size_t startIdx = (sumIdx == 0) ? 0 : miCnts[sumIdx - 1];
    const size_t endIdx = (sumIdx == maxSum - minSum) ? coeffs.size() : miCnts[sumIdx];

    std::fill(coeffs.data() + startIdx, coeffs.data() + endIdx, binomials[sumIdx]);
  }

  return coeffs;
}

std::vector<CTCoeffType> getBinomialsForCTCoeffs(const LvlType minSum, const LvlType maxSum,
                                                 const size_t nDim) {
  std::vector<CTCoeffType> binomials(maxSum - minSum + 1);

  for (LvlType sum = minSum; sum <= maxSum; sum++) {
    const CTCoeffType distanceToMaxSum = (CTCoeffType)(maxSum - sum);

    if (distanceToMaxSum % 2 == 0) {
      binomials[sum - minSum] = tools::binomial((CTCoeffType)(nDim - 1), distanceToMaxSum);
    } else {
      binomials[sum - minSum] = -tools::binomial((CTCoeffType)(nDim - 1), distanceToMaxSum);
    }
  }

  return binomials;
}

}  // namespace complete_sg_gen
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
