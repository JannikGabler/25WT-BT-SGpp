// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <omp.h>

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <sgpp/combigrid/constants.hpp>
#include <sgpp/combigrid/tools/math/binomial.hpp>
#include <sgpp/combigrid/tools/multiindex/multiindex_utilities.hpp>
#include <sgpp/combigrid/tools/sparse_grid_generation_instructions/complete_sparse_grid_generation.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace tools {

namespace {

// The multi-indices of a complete sparse grid (d >= 1) as blocks of equal level sum: the sums in
// storage order (first those with a non-zero coefficient, L - (d - 1) ... L, then the smaller
// ones) and the position of the first multi-index of every block (+ the total number).
struct SumBlocks {
  std::vector<LvlType> sums;
  std::vector<size_t> starts{0};

  SumBlocks(const LvlType maxLvl, const size_t nDim) {
    const LvlType lo = maxLvl - static_cast<LvlType>(std::min<size_t>(maxLvl, nDim - 1));
    for (LvlType sum = lo; sum <= maxLvl; sum++) sums.push_back(sum);
    for (LvlType sum = 0; sum < lo; sum++) sums.push_back(sum);

    for (const LvlType sum : sums) {
      starts.push_back(starts.back() + mi::numberOfMIWithComponentSum(nDim, sum));
    }
  }
};

// Writes the multi-index at position @p pos of the lexicographic order of all multi-indices with
// level sum @p sum: per dimension, skips the multi-indices with a smaller level there.
void writeMIAt(size_t pos, LvlType sum, const std::span<LvlType> out) {
  for (size_t dim = 0; dim + 1 < out.size(); dim++) {
    LvlType lvl = 0;
    for (;; lvl++) {
      const size_t nMI = mi::numberOfMIWithComponentSum(out.size() - 1 - dim, sum - lvl);
      if (pos < nMI) break;
      pos -= nMI;
    }
    out[dim] = lvl;
    sum -= lvl;
  }
  out.back() = sum;
}

// Writes the lexicographic successor of @p mi among the multi-indices with the same level sum (it
// must exist): one level moves from the last non-zero component to the one before it, the rest of
// that component moves to the last one, e.g. (0, 1, 3, 0) -> (0, 2, 0, 2).
void writeSuccessor(const LvlType* const mi, const size_t nDim, LvlType* const out) {
  size_t last = nDim - 1;
  while (mi[last] == 0) last--;
  assert(last > 0);

  std::copy_n(mi, nDim, out);
  out[last] = 0;
  out[last - 1]++;
  out[nDim - 1] = mi[last] - 1;
}

// Writes the multi-indices with the positions [begin, end) of the storage order.
void writeMIs(const SumBlocks& blocks, const size_t begin, const size_t end, LvlMIVec& mis) {
  const size_t nDim = mis.nDim();
  size_t block =
      static_cast<size_t>(std::ranges::upper_bound(blocks.starts, begin) - blocks.starts.begin()) -
      1;

  for (size_t idx = begin; idx < end; idx++) {
    if (idx == blocks.starts[block + 1]) block++;

    LvlType* const row = mis.data() + idx * nDim;
    if (idx == begin || idx == blocks.starts[block]) {
      writeMIAt(idx - blocks.starts[block], blocks.sums[block], std::span(row, nDim));
    } else {
      writeSuccessor(row - nDim, nDim, row);
    }
  }
}

}  // namespace

// Partitions of consecutive multi-indices, at most one per thread. Nothing in the region throws:
// no allocations, and every binomial is at most the total number computed before.
LvlMIVec genCompleteSGMIs(const LvlType maxLvl, const size_t nDim) {
  if (nDim == 0) return {0, 0};

  const SumBlocks blocks(maxLvl, nDim);
  const size_t nMI = blocks.starts.back();
  LvlMIVec mis(nDim, nMI);

  const size_t nParts =
      nMI < constants::sg_gen_instr::CSG_MIN_MI_FOR_CONCURRENCY
          ? 1
          : std::clamp<size_t>(nMI / constants::sg_gen_instr::FSG_MIN_MI_PER_THREAD, 1,
                               static_cast<size_t>(omp_get_max_threads()));
#pragma omp parallel for schedule(static) if (nParts > 1)
  for (size_t part = 0; part < nParts; part++) {
    writeMIs(blocks, nMI * part / nParts, nMI * (part + 1) / nParts, mis);
  }
  return mis;
}

std::vector<CTCoeffType> genCompleteSGCoeffs(const LvlType maxLvl, const size_t nDim) {
  if (nDim == 0) return {};

  const SumBlocks blocks(maxLvl, nDim);
  std::vector<CTCoeffType> coeffs;
  coeffs.reserve(blocks.starts.back());
  for (size_t block = 0; block < blocks.sums.size(); block++) {
    const auto q = static_cast<CTCoeffType>(maxLvl - blocks.sums[block]);
    const CTCoeffType c = binomial(static_cast<CTCoeffType>(nDim - 1), q);  // 0 for q >= d
    coeffs.insert(coeffs.end(), blocks.starts[block + 1] - blocks.starts[block],
                  q % 2 == 0 ? c : -c);
  }
  return coeffs;
}

}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
