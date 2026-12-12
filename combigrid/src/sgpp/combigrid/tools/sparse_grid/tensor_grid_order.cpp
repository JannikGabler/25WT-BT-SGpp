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
using constants::sparse_grid_storage::RADIX_MAX_BUCKETS;

constexpr size_t NONE = SIZE_MAX;

/// Whether tensor grid @p a precedes @p b in sum-lex order (rows of @p lvls with @p nDim levels).
bool sumLexLess(const LvlType* const lvls, const size_t nDim, const std::span<const LvlType> sums,
                const size_t a, const size_t b) {
  if (sums[a] != sums[b]) return sums[a] < sums[b];
  return std::lexicographical_compare(lvls + a * nDim, lvls + (a + 1) * nDim, lvls + b * nDim,
                                      lvls + (b + 1) * nDim);
}

/**
 * Whether the tensor grids below the floor are in sum-lex order. Parallel over a fixed number of
 * chunks of the rows (each records its first and last such tensor grid), then the chunks are
 * chained.
 */
bool isTailSumLex(const LvlMIVecView levels, const std::span<const LvlType> sums,
                  const std::span<const size_t> nGP, const size_t floorPts) {
  const size_t n = nGP.size(), nDim = levels.nDim();
  const LvlType* const lvls = levels.data();
  const size_t nChunks =
      (n >= MIN_TG_FOR_CONCURRENCY) ? constants::sparse_grid_storage::ORDER_CHECK_PARTITIONS : 1;
  std::vector<size_t> first(nChunks, NONE), last(nChunks, NONE);
  std::vector<unsigned char> sorted(nChunks, 1);

#pragma omp parallel for schedule(static) if (nChunks > 1)
  for (size_t chunk = 0; chunk < nChunks; chunk++) {
    size_t firstOfChunk = NONE, prev = NONE;
    bool isSorted = true;
    for (size_t tg = n * chunk / nChunks; tg < n * (chunk + 1) / nChunks && isSorted; tg++) {
      if (nGP[tg] < floorPts) {
        isSorted = prev == NONE || sumLexLess(lvls, nDim, sums, prev, tg);
        if (firstOfChunk == NONE) firstOfChunk = tg;
        prev = tg;
      }
    }
    first[chunk] = firstOfChunk;
    last[chunk] = prev;
    sorted[chunk] = isSorted ? 1 : 0;
  }

  size_t prev = NONE;
  for (size_t chunk = 0; chunk < nChunks; chunk++) {
    if (!sorted[chunk]) return false;
    if (first[chunk] == NONE) continue;
    if (prev != NONE && !sumLexLess(lvls, nDim, sums, prev, first[chunk])) return false;
    prev = last[chunk];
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
                                                                const std::span<const LvlType> sums,
                                                                std::vector<size_t>& nBuckets) {
  const size_t nDim = levels.nDim();
  std::vector<size_t> ranges(nDim + 1, 1);
  for (size_t tg = 0; tg < sums.size(); tg++) {
    for (size_t dim = 0; dim < nDim; dim++) {
      ranges[dim] = std::max<size_t>(ranges[dim], levels(tg, dim) + size_t{1});
    }
    ranges[nDim] = std::max<size_t>(ranges[nDim], sums[tg] + size_t{1});
  }

  std::vector<std::vector<std::pair<size_t, size_t>>> passes;
  for (size_t k = 0; k <= nDim; k++) {
    const size_t digit = (k < nDim) ? nDim - 1 - k : nDim;

    if (ranges[digit] != 1) {
      if (passes.empty() || nBuckets.back() * ranges[digit] > RADIX_MAX_BUCKETS) {
        passes.emplace_back();
        nBuckets.push_back(1);
      }
      passes.back().emplace_back(digit, nBuckets.back());
      nBuckets.back() *= ranges[digit];
    }
  }
  return passes;
}

/**
 * The key of every tensor grid in every pass (layout [pass][tensor grid]), computed in one
 * sequential (parallel) sweep over the levels: the passes then gather 4-byte keys instead of level
 * rows (a random access per tensor grid and pass).
 */
std::vector<uint32_t> radixKeys(const LvlMIVecView levels, const std::span<const LvlType> sums,
                                const std::vector<std::vector<std::pair<size_t, size_t>>>& passes) {
  const size_t n = sums.size(), nDim = levels.nDim();
  const LvlType* const lvls = levels.data();
  std::vector<uint32_t> keys(passes.size() * n);

#pragma omp parallel for schedule(static) if (n >= MIN_TG_FOR_CONCURRENCY)
  for (size_t tg = 0; tg < n; tg++) {
    for (size_t p = 0; p < passes.size(); p++) {
      size_t key = 0;
      for (const auto& [digit, multiplier] : passes[p]) {
        key += multiplier * ((digit == nDim) ? sums[tg] : lvls[tg * nDim + digit]);
      }
      keys[p * n + tg] = static_cast<uint32_t>(key);
    }
  }
  return keys;
}

/// One stable counting pass of the radix sort: reorders @p perm by @p keys (indexed by tensor
/// grid); @p gathered and @p tmp are scratch of the size of @p perm.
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

/// Returns the tensor grids in sum-lex order (LSD radix sort).
std::vector<size_t> sumLexOrder(const LvlMIVecView levels, const std::span<const LvlType> sums) {
  const size_t n = sums.size();
  std::vector<size_t> nBuckets;
  const auto passes = radixPasses(levels, sums, nBuckets);
  const std::vector<uint32_t> keys = radixKeys(levels, sums, passes);
  std::vector<size_t> perm(n), tmp(n), counts;
  std::vector<uint32_t> gathered(n);

  std::iota(perm.begin(), perm.end(), size_t{0});

  for (size_t p = 0; p < passes.size(); p++) {
    radixPass(std::span(keys).subspan(p * n, n), nBuckets[p], perm, tmp, gathered, counts);
  }

  return perm;
}

/**
 * The tensor grids @p heads (in sum-lex order) by decreasing number of grid points, ties in
 * sum-lex order: a stable sort by size (ties keep their sum-lex order), then the runs of equal
 * size that are not in sum-lex order (none, as the input is sum-lex sorted) are sorted.
 */
void sortHeads(const LvlMIVecView levels, const std::span<const size_t> nGP,
               const std::span<const LvlType> sums, const std::span<size_t> heads) {
  std::ranges::stable_sort(heads, std::ranges::greater{},
                           [nGP](const size_t tg) { return nGP[tg]; });
  const auto sumLex = [&, lvls = levels.data(), nDim = levels.nDim()](size_t a, size_t b) {
    return sumLexLess(lvls, nDim, sums, a, b);
  };

  for (size_t begin = 0, end = 0; begin < heads.size(); begin = end) {
    while (end < heads.size() && nGP[heads[end]] == nGP[heads[begin]]) {
      end++;
    }

    const auto run = heads.subspan(begin, end - begin);

    if (!std::ranges::is_sorted(run, sumLex)) {
      std::ranges::sort(run, sumLex);
    }
  }
}

/**
 * The order from @p seq (the tensor grids in sum-lex order; @p seq(i) is the i-th): the heads (at
 * or above the floor), then the others in the order of @p seq; the heads are then sorted by size.
 * Empty if that is the identity.
 */
template <typename Seq>
std::vector<size_t> placeHeadsFirst(const LvlMIVecView levels, const std::span<const size_t> nGP,
                                    const std::span<const LvlType> sums, const size_t floorPts,
                                    const size_t nHeads, const Seq& seq) {
  std::vector<size_t> order(nGP.size());
  for (size_t i = 0, head = 0, tail = nHeads; i < order.size(); i++) {
    const size_t tg = seq(i);
    order[nGP[tg] >= floorPts ? head++ : tail++] = tg;
  }

  sortHeads(levels, nGP, sums, std::span(order).first(nHeads));

  for (size_t i = 0; i < order.size(); i++) {
    if (order[i] != i) return order;
  }
  return {};
}

}  // namespace

/**
 * Sum-lex order first (checked on the rows; radix-sorted if the tail is not), then the heads
 * (fewer than 2 * 4096) moved to the front by size.
 */
std::vector<size_t> largestFirstOrder(const LvlMIVecView levels, const std::span<const size_t> nGP,
                                      const std::span<const LvlType> lvlSums) {
  assert(nGP.size() == levels.nMI() && lvlSums.size() == levels.nMI());

  size_t totalGPCnt = 0;
  for (const size_t n : nGP) totalGPCnt += n;
  const size_t floorPts = totalGPCnt / constants::sparse_grid_storage::SMALL_TG_POINT_SHARE_DIVISOR;
  const auto nHeads = static_cast<size_t>(
      std::ranges::count_if(nGP, [floorPts](const size_t n) { return n >= floorPts; }));

  if (isTailSumLex(levels, lvlSums, nGP, floorPts)) {
    if (nHeads == 0) return {};
    return placeHeadsFirst(levels, nGP, lvlSums, floorPts, nHeads,
                           [](const size_t i) { return i; });
  }
  const std::vector<size_t> seq = sumLexOrder(levels, lvlSums);
  return placeHeadsFirst(levels, nGP, lvlSums, floorPts, nHeads,
                         [&seq](const size_t i) { return seq[i]; });
}

}  // namespace sparse_grid
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
