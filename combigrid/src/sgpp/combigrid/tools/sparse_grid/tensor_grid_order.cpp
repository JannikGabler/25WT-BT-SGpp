// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <numeric>
#include <sgpp/combigrid/constants.hpp>
#include <sgpp/combigrid/tools/sparse_grid/tensor_grid_order.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <utility>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace tools {
namespace sparse_grid {

namespace {

using constants::sparse_grid_storage::MIN_TG_FOR_CONCURRENCY;

constexpr size_t NONE = SIZE_MAX;

/// Whether tensor grid @p a precedes @p b in sum-lex order (rows of @p lvls with @p nDim levels).
bool sumLexLess(const LvlType* const lvls, const size_t nDim, const std::span<const size_t> sums,
                const size_t a, const size_t b) {
  if (sums[a] != sums[b]) return sums[a] < sums[b];
  return std::lexicographical_compare(lvls + a * nDim, lvls + (a + 1) * nDim, lvls + b * nDim,
                                      lvls + (b + 1) * nDim);
}

/**
 * Whether the tensor grids of @p seq below the floor are in sum-lex order. Parallel over a fixed
 * number of partitions (each records its first and last such tensor grid), then the partitions are
 * chained.
 */
bool isTailSumLex(const LvlMIVecView levels, const std::span<const size_t> sums,
                  const std::span<const size_t> nGP, const std::span<const size_t> seq,
                  const size_t floorPts) {
  const size_t n = seq.size(), nDim = levels.nDim();
  const LvlType* const lvls = levels.data();
  const size_t nParts =
      (n >= MIN_TG_FOR_CONCURRENCY) ? constants::sparse_grid_storage::ORDER_CHECK_PARTITIONS : 1;
  std::vector<size_t> first(nParts, NONE), last(nParts, NONE);
  std::vector<unsigned char> sorted(nParts, 1);

#pragma omp parallel for schedule(static) if (nParts > 1)
  for (size_t part = 0; part < nParts; part++) {
    size_t prev = NONE;
    for (size_t i = n * part / nParts; i < n * (part + 1) / nParts && sorted[part]; i++) {
      const size_t tg = seq[i];
      if (nGP[tg] >= floorPts) continue;
      if (prev != NONE && !sumLexLess(lvls, nDim, sums, prev, tg)) sorted[part] = 0;
      if (first[part] == NONE) first[part] = tg;
      prev = tg;
    }
    last[part] = prev;
  }

  size_t prev = NONE;
  for (size_t part = 0; part < nParts; part++) {
    if (!sorted[part]) return false;
    if (first[part] == NONE) continue;
    if (prev != NONE && !sumLexLess(lvls, nDim, sums, prev, first[part])) return false;
    prev = last[part];
  }
  return true;
}

/**
 * Digits of the sum-lex key in passes of an LSD radix sort, least significant first: the
 * dimensions nDim - 1, ..., 0, then the level sum (digit nDim). Consecutive digits share a pass
 * while the product of their ranges stays within RADIX_MAX_BUCKETS; digits with a single value are
 * skipped. Returns per pass the (digit, multiplier) pairs and appends its bucket count to
 * @p nBuckets.
 */
std::vector<std::vector<std::pair<size_t, size_t>>> radixPasses(const LvlMIVecView levels,
                                                                const std::span<const size_t> sums,
                                                                const std::span<const size_t> seq,
                                                                std::vector<size_t>& nBuckets) {
  const size_t nDim = levels.nDim();
  std::vector<size_t> ranges(nDim + 1, 1);
  for (const size_t tg : seq) {
    for (size_t dim = 0; dim < nDim; dim++) {
      ranges[dim] = std::max<size_t>(ranges[dim], levels(tg, dim) + size_t{1});
    }
    ranges[nDim] = std::max(ranges[nDim], sums[tg] + 1);
  }

  std::vector<std::vector<std::pair<size_t, size_t>>> passes;
  for (size_t k = 0; k <= nDim; k++) {
    const size_t digit = (k < nDim) ? nDim - 1 - k : nDim;
    if (ranges[digit] == 1) continue;
    if (passes.empty() ||
        nBuckets.back() * ranges[digit] > constants::sparse_grid_storage::RADIX_MAX_BUCKETS) {
      passes.emplace_back();
      nBuckets.push_back(1);
    }
    passes.back().emplace_back(digit, nBuckets.back());
    nBuckets.back() *= ranges[digit];
  }
  return passes;
}

/**
 * The key of every tensor grid of @p seq in every pass (layout [pass][position in seq]), computed
 * in one sequential (parallel) sweep over the levels: the passes then gather 4-byte keys instead
 * of level rows (a random access per tensor grid and pass).
 */
std::vector<uint32_t> radixKeys(const LvlMIVecView levels, const std::span<const size_t> sums,
                                const std::span<const size_t> seq,
                                const std::vector<std::vector<std::pair<size_t, size_t>>>& passes) {
  const size_t n = seq.size(), nDim = levels.nDim();
  const LvlType* const lvls = levels.data();
  std::vector<uint32_t> keys(passes.size() * n);

#pragma omp parallel for schedule(static) if (n >= MIN_TG_FOR_CONCURRENCY)
  for (size_t i = 0; i < n; i++) {
    const size_t tg = seq[i];
    for (size_t p = 0; p < passes.size(); p++) {
      size_t key = 0;
      for (const auto& [digit, multiplier] : passes[p]) {
        key += multiplier * ((digit == nDim) ? sums[tg] : lvls[tg * nDim + digit]);
      }
      keys[p * n + i] = static_cast<uint32_t>(key);
    }
  }
  return keys;
}

/// One stable counting pass of the radix sort: reorders @p perm (positions) by @p keys (indexed
/// by position); @p gathered and @p tmp are scratch of the size of @p perm.
void radixPass(const std::span<const uint32_t> keys, const size_t nBuckets,
               std::vector<size_t>& perm, std::vector<size_t>& tmp, std::vector<uint32_t>& gathered,
               std::vector<size_t>& counts) {
  const size_t n = perm.size();
  counts.assign(nBuckets + 1, 0);
  for (size_t i = 0; i < n; i++) {
    gathered[i] = keys[perm[i]];
    counts[gathered[i] + 1]++;
  }
  std::partial_sum(counts.begin(), counts.end(), counts.begin());
  for (size_t i = 0; i < n; i++) tmp[counts[gathered[i]]++] = perm[i];
  perm.swap(tmp);
}

/// Sorts the tensor grids @p seq into sum-lex order (LSD radix sort over their positions).
void sortSumLex(const LvlMIVecView levels, const std::span<const size_t> sums,
                std::vector<size_t>& seq) {
  const size_t n = seq.size();
  std::vector<size_t> nBuckets;
  const auto passes = radixPasses(levels, sums, seq, nBuckets);
  const std::vector<uint32_t> keys = radixKeys(levels, sums, seq, passes);
  std::vector<size_t> perm(n), tmp(n), counts;
  std::vector<uint32_t> gathered(n);
  std::iota(perm.begin(), perm.end(), size_t{0});
  for (size_t p = 0; p < passes.size(); p++) {
    radixPass(std::span(keys).subspan(p * n, n), nBuckets[p], perm, tmp, gathered, counts);
  }
  for (size_t i = 0; i < n; i++) tmp[i] = seq[perm[i]];
  seq.swap(tmp);
}

/**
 * The tensor grids @p heads (in sum-lex order) by decreasing number of grid points, ties in
 * sum-lex order: a stable sort by size (ties keep their sum-lex order), then the runs of equal
 * size that are not in sum-lex order (none, as the input is sum-lex sorted) are sorted.
 */
void sortHeads(const LvlMIVecView levels, const std::span<const size_t> nGP,
               const std::span<const size_t> sums, const std::span<size_t> heads) {
  std::ranges::stable_sort(heads, std::ranges::greater{},
                           [nGP](const size_t tg) { return nGP[tg]; });
  const auto sumLex = [&, lvls = levels.data(), nDim = levels.nDim()](size_t a, size_t b) {
    return sumLexLess(lvls, nDim, sums, a, b);
  };

  for (size_t begin = 0, end = 0; begin < heads.size(); begin = end) {
    while (end < heads.size() && nGP[heads[end]] == nGP[heads[begin]]) end++;
    const auto run = heads.subspan(begin, end - begin);
    if (!std::ranges::is_sorted(run, sumLex)) std::ranges::sort(run, sumLex);
  }
}

}  // namespace

/**
 * Sum-lex order first (checked; radix-sorted if the tail is not), then the head (the tensor grids
 * at or above the floor, fewer than 2 * 4096) moved to the front by size: a stable partition of
 * the sequence.
 */
std::vector<size_t> canonicalOrder(const LvlMIVecView levels, const std::span<const size_t> nGP,
                                   const std::span<const size_t> lvlSums,
                                   std::vector<size_t> tensorGridIndices) {
  size_t totalGPCnt = 0;
  for (const size_t tg : tensorGridIndices) totalGPCnt += nGP[tg];
  const size_t floorPts = totalGPCnt / constants::sparse_grid_storage::SMALL_TG_POINT_SHARE_DIVISOR;

  if (!isTailSumLex(levels, lvlSums, nGP, tensorGridIndices, floorPts)) {
    sortSumLex(levels, lvlSums, tensorGridIndices);
  }

  const auto isHead = [&](const size_t tg) { return nGP[tg] >= floorPts; };
  const size_t nHeads = static_cast<size_t>(std::ranges::count_if(tensorGridIndices, isHead));
  if (nHeads == 0) return tensorGridIndices;

  std::vector<size_t> order(tensorGridIndices.size());
  size_t head = 0, tail = nHeads;
  for (const size_t tg : tensorGridIndices) order[isHead(tg) ? head++ : tail++] = tg;
  sortHeads(levels, nGP, lvlSums, std::span(order).first(nHeads));
  return order;
}

}  // namespace sparse_grid
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
