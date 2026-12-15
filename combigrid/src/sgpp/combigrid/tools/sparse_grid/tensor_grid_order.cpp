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
#include <optional>
#include <ranges>
#include <sgpp/combigrid/constants.hpp>
#include <sgpp/combigrid/tools/sparse_grid/tensor_grid_order.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <utility>
#include <vector>

// TODO: Extract radix sort and make it a general utility?
namespace sgpp {
namespace combigrid {

namespace tools {
namespace sparse_grid {

namespace {

using constants::sparse_grid_storage::MIN_TG_FOR_CONCURRENCY;
using constants::sparse_grid_storage::RADIX_MAX_BUCKETS;
using constants::sparse_grid_storage::SMALL_TG_POINT_SHARE_DIVISOR;

constexpr size_t NONE = SIZE_MAX;

/// Whether tensor grid @p a precedes @p b in sum-lex order (rows of @p lvls with @p nDim levels).
bool sumLexLess(const LvlType* const lvls, const size_t nDim, const std::span<const LvlType> sums,
                const size_t a, const size_t b) {
  if (sums[a] != sums[b]) {
    return sums[a] < sums[b];
  }

  return std::lexicographical_compare(lvls + a * nDim, lvls + (a + 1) * nDim, lvls + b * nDim,
                                      lvls + (b + 1) * nDim);
}

/**
 * Whether the tensor grids @p tgOf(0), ..., @p tgOf(n - 1) (NONE: none at that position) are in
 * sum-lex order. Parallel over a fixed number of chunks of the positions (each records its first
 * and last tensor grid), then the chunks are chained.
 */
template <typename TGOf>
bool isSumLex(const LvlMIVecView mis, const std::span<const LvlType> sums, const size_t n,
              const TGOf& tgOf) {
  const size_t nDim = mis.nDim();
  const LvlType* const lvls = mis.data();
  const size_t nChunks =
      (n >= MIN_TG_FOR_CONCURRENCY) ? constants::sparse_grid_storage::ORDER_CHECK_PARTITIONS : 1;
  std::vector<size_t> first(nChunks, NONE), last(nChunks, NONE);
  std::vector<unsigned char> sorted(nChunks, 1);

#pragma omp parallel for schedule(static) if (nChunks > 1)
  for (size_t chunk = 0; chunk < nChunks; chunk++) {
    size_t firstOfChunk = NONE, prev = NONE;
    bool isSorted = true;
    for (size_t pos = n * chunk / nChunks; pos < n * (chunk + 1) / nChunks && isSorted; pos++) {
      const size_t tg = tgOf(pos);
      if (tg == NONE) continue;
      isSorted = prev == NONE || sumLexLess(lvls, nDim, sums, prev, tg);
      if (firstOfChunk == NONE) firstOfChunk = tg;
      prev = tg;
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

/// The order of the heads: decreasing number of grid points, ties in sum-lex order.
auto headLess(const LvlMIVecView mis, const std::span<const size_t> nGP,
              const std::span<const LvlType> sums) {
  return [lvls = mis.data(), nDim = mis.nDim(), nGP, sums](size_t a, size_t b) {
    if (nGP[a] != nGP[b]) {
      return nGP[a] > nGP[b];
    } else {
      return sumLexLess(lvls, nDim, sums, a, b);
    }
  };
}

/**
 * Digits of the sum-lex key in passes of an LSD radix sort, least significant first: the
 * dimensions nDim - 1, ..., 0, then the level sum (digit nDim). Consecutive digits share a pass
 * while the product of their ranges (over the tensor grids @p rows) stays within
 * RADIX_MAX_BUCKETS; digits with a single value are skipped. Returns per pass the
 * (digit, multiplier) pairs and appends its bucket count to @p nBuckets.
 */
std::vector<std::vector<std::pair<size_t, size_t>>> radixPasses(const LvlMIVecView mis,
                                                                const std::span<const LvlType> sums,
                                                                const std::span<const size_t> rows,
                                                                std::vector<size_t>& nBuckets) {
  const size_t nDim = mis.nDim();
  std::vector<size_t> ranges(nDim + 1, 1);

  for (const size_t tg : rows) {
    for (size_t dim = 0; dim < nDim; dim++) {
      ranges[dim] = std::max<size_t>(ranges[dim], mis(tg, dim) + size_t{1});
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
 * The key of every tensor grid of @p rows in every pass (layout [pass][position in @p rows]),
 * computed in one sweep over their levels (parallel for many): the passes then gather 4-byte keys
 * instead of level rows (a random access per tensor grid and pass).
 */
std::vector<uint32_t> radixKeys(const LvlMIVecView mis, const std::span<const LvlType> sums,
                                const std::span<const size_t> rows,
                                const std::vector<std::vector<std::pair<size_t, size_t>>>& passes) {
  const size_t n = rows.size(), nDim = mis.nDim();
  const LvlType* const lvls = mis.data();
  std::vector<uint32_t> keys(passes.size() * n);

#pragma omp parallel for schedule(static) if (n >= MIN_TG_FOR_CONCURRENCY)
  for (size_t pos = 0; pos < n; pos++) {
    const size_t tg = rows[pos];
    for (size_t p = 0; p < passes.size(); p++) {
      size_t key = 0;
      for (const auto& [digit, multiplier] : passes[p]) {
        key += multiplier * ((digit == nDim) ? sums[tg] : lvls[tg * nDim + digit]);
      }
      keys[p * n + pos] = static_cast<uint32_t>(key);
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

/// Sorts the tensor grids @p rows into sum-lex order (LSD radix sort over their positions) unless
/// they are.
void sortSumLex(const LvlMIVecView mis, const std::span<const LvlType> sums,
                const std::span<size_t> rows) {
  if (isSumLex(mis, sums, rows.size(), [rows](const size_t pos) { return rows[pos]; })) {
    return;
  }

  const size_t n = rows.size();
  std::vector<size_t> nBuckets;
  const auto passes = radixPasses(mis, sums, rows, nBuckets);
  const std::vector<uint32_t> keys = radixKeys(mis, sums, rows, passes);
  std::vector<size_t> perm(n), tmp(n), counts;
  std::vector<uint32_t> gathered(n);
  std::iota(perm.begin(), perm.end(), size_t{0});

  for (size_t p = 0; p < passes.size(); p++) {
    radixPass(std::span(keys).subspan(p * n, n), nBuckets[p], perm, tmp, gathered, counts);
  }
  for (size_t i = 0; i < n; i++) {
    tmp[i] = rows[perm[i]];
  }
  std::ranges::copy(tmp, rows.begin());
}

/// Whether tensor grid @p tg lies in @p ranges[range], after advancing @p range past the ranges
/// that end before it (@p tg ascending over the calls).
bool inRange(const std::span<const std::pair<size_t, size_t>> ranges, size_t& range,
             const size_t tg) {
  while (range < ranges.size() && ranges[range].second <= tg) {
    range++;
  }

  return range < ranges.size() && ranges[range].first <= tg;
}

/**
 * Moves the tensor grids of @p part (ascending) that lie in one of @p ranges to the front, in
 * their order, and the others behind them; returns the bounds of the segments of the front (one
 * per range: 0, ..., the number of those tensor grids). Nothing moves if no tensor grid lies in a
 * range.
 */
std::vector<size_t> separateRanges(const std::span<const std::pair<size_t, size_t>> ranges,
                                   const std::span<size_t> part) {
  std::vector<size_t> bounds{0};
  if (std::ranges::all_of(ranges, [](const auto& range) { return range.first == range.second; })) {
    return bounds;
  }

  size_t nLoose = 0;
  for (size_t i = 0, range = 0; i < part.size(); i++) {
    nLoose += inRange(ranges, range, part[i]) ? 0 : 1;
  }
  if (nLoose == part.size()) {
    return bounds;
  }

  std::vector<size_t> loose;
  loose.reserve(nLoose);
  size_t nInRanges = 0;

  for (size_t i = 0, range = 0, segment = NONE; i < part.size(); i++) {
    const size_t tg = part[i];  // part[nInRanges] with nInRanges <= i: read before

    if (inRange(ranges, range, tg)) {
      if (range != segment && nInRanges > 0) {
        bounds.push_back(nInRanges);
      }
      segment = range;
      part[nInRanges++] = tg;
    } else {
      loose.push_back(tg);
    }
  }

  bounds.push_back(nInRanges);
  std::ranges::copy(loose, part.begin() + static_cast<ptrdiff_t>(nInRanges));
  return bounds;
}

/// Puts @p part into sum-lex order: the segments of the ranges (@p bounds, see
/// @ref separateRanges) and the sorted others are merged one after the other.
void mergeIntoSumLex(const LvlMIVecView mis, const std::span<const LvlType> sums,
                     std::vector<size_t> bounds, const std::span<size_t> part) {
  sortSumLex(mis, sums, part.subspan(bounds.back()));
  bounds.push_back(part.size());

  const auto sumLex = [lvls = mis.data(), nDim = mis.nDim(), sums](size_t a, size_t b) {
    return sumLexLess(lvls, nDim, sums, a, b);
  };
  const auto at = [part](const size_t pos) { return part.begin() + static_cast<ptrdiff_t>(pos); };

  for (size_t s = 2; s < bounds.size(); s++) {
    std::inplace_merge(at(0), at(bounds[s - 1]), at(bounds[s]), sumLex);
  }
}

/**
 * Moves the heads (at or above @p floorPts) of @p part (in sum-lex order) to the front, keeping
 * the order of the tails, and sorts them by decreasing size (stable: ties stay in sum-lex order).
 * Returns their number.
 */
size_t placeHeadsFirst(const std::span<const size_t> nGP, const size_t floorPts,
                       const std::span<size_t> part) {
  std::vector<size_t> heads;

  // Backwards: a tail moves to a position at or behind its own; the heads end up in front
  for (size_t i = part.size(), tail = part.size(); i-- > 0;) {
    const size_t tg = part[i];
    if (nGP[tg] >= floorPts) {
      heads.push_back(tg);
    } else {
      part[--tail] = tg;
    }
  }

  std::ranges::reverse_copy(heads, part.begin());
  std::ranges::stable_sort(part.first(heads.size()), std::ranges::greater{},
                           [nGP](const size_t tg) { return nGP[tg]; });

  return heads.size();
}

}  // namespace

/// Heads at the front in their order, the tail sum-lex (the parallel check of the rows).
std::optional<size_t> headCountIfLargestFirst(const LvlMIVecView mis,
                                              const std::span<const size_t> nGP,
                                              const std::span<const LvlType> lvlSums) {
  assert(nGP.size() == mis.nMI() && lvlSums.size() == mis.nMI());

  const size_t floorPts =
      std::accumulate(nGP.begin(), nGP.end(), size_t{0}) / SMALL_TG_POINT_SHARE_DIVISOR;
  const auto isHead = [floorPts](const size_t n) { return n >= floorPts; };
  const auto nHeads = static_cast<size_t>(std::ranges::count_if(nGP, isHead));
  const auto heads = std::views::iota(size_t{0}, nHeads);

  if (!std::ranges::all_of(nGP.first(nHeads), isHead) ||
      !std::ranges::is_sorted(heads, headLess(mis, nGP, lvlSums)) ||
      !isSumLex(mis, lvlSums, nGP.size(),
                [nGP, floorPts](const size_t tg) { return nGP[tg] < floorPts ? tg : NONE; })) {
    return std::nullopt;
  }
  return nHeads;
}

/**
 * Sum-lex order first (the tensor grids of the ranges keep their order, the others are sorted and
 * merged in), then the heads moved to the front and sorted by size, as for an input in sum-lex
 * order.
 */
size_t largestFirstOrder(const LvlMIVecView mis, const std::span<const size_t> nGP,
                         const std::span<const LvlType> lvlSums,
                         const std::span<const std::pair<size_t, size_t>> sumLexRanges,
                         const std::span<size_t> part) {
  assert(std::ranges::is_sorted(part));

  size_t total = 0;
  for (const size_t tg : part) total += nGP[tg];

  mergeIntoSumLex(mis, lvlSums, separateRanges(sumLexRanges, part), part);
  return placeHeadsFirst(nGP, total / SMALL_TG_POINT_SHARE_DIVISOR, part);
}

}  // namespace sparse_grid
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
