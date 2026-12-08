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
#include <sgpp/combigrid/multiindices/multiindex_vector.hpp>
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
 * Whether the tensor grids below the floor are in sum-lex order. Parallel over a fixed number of
 * partitions (each records its first and last such tensor grid), then the partitions are chained.
 */
bool isTailSumLex(const LvlMIVec& levels, const std::span<const size_t> sums,
                  const std::span<const size_t> nGP, const size_t floorPts) {
  const size_t n = nGP.size(), nDim = levels.nDim();
  const LvlType* const lvls = levels.data();
  const size_t nParts =
      (n >= MIN_TG_FOR_CONCURRENCY) ? constants::sparse_grid_storage::ORDER_CHECK_PARTITIONS : 1;
  std::vector<size_t> first(nParts, NONE), last(nParts, NONE);
  std::vector<unsigned char> sorted(nParts, 1);

#pragma omp parallel for schedule(static) if (nParts > 1)
  for (size_t part = 0; part < nParts; part++) {
    size_t prev = NONE;
    for (size_t i = n * part / nParts; i < n * (part + 1) / nParts && sorted[part]; i++) {
      if (nGP[i] >= floorPts) continue;
      if (prev != NONE && !sumLexLess(lvls, nDim, sums, prev, i)) sorted[part] = 0;
      if (first[part] == NONE) first[part] = i;
      prev = i;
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
std::vector<std::vector<std::pair<size_t, size_t>>> radixPasses(const LvlMIVec& levels,
                                                                const std::span<const size_t> sums,
                                                                std::vector<size_t>& nBuckets) {
  const size_t nDim = levels.nDim();
  std::vector<size_t> ranges(nDim + 1, 1);
  for (size_t i = 0; i < levels.nMI(); i++) {
    for (size_t dim = 0; dim < nDim; dim++) {
      ranges[dim] = std::max<size_t>(ranges[dim], levels(i, dim) + size_t{1});
    }
    ranges[nDim] = std::max(ranges[nDim], sums[i] + 1);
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
 * The key of every tensor grid in every pass (layout [pass][tensor grid]), computed in one
 * sequential (parallel) sweep over the levels: the passes then gather 4-byte keys instead of
 * level rows (a random access per tensor grid and pass).
 */
std::vector<uint32_t> radixKeys(const LvlMIVec& levels, const std::span<const size_t> sums,
                                const std::vector<std::vector<std::pair<size_t, size_t>>>& passes) {
  const size_t n = levels.nMI(), nDim = levels.nDim();
  const LvlType* const lvls = levels.data();
  std::vector<uint32_t> keys(passes.size() * n);

#pragma omp parallel for schedule(static) if (n >= MIN_TG_FOR_CONCURRENCY)
  for (size_t i = 0; i < n; i++) {
    for (size_t p = 0; p < passes.size(); p++) {
      size_t key = 0;
      for (const auto& [digit, multiplier] : passes[p]) {
        key += multiplier * ((digit == nDim) ? sums[i] : lvls[i * nDim + digit]);
      }
      keys[p * n + i] = static_cast<uint32_t>(key);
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

/// The permutation that sorts the tensor grids in sum-lex order (entry j: index of the j-th).
std::vector<size_t> sumLexPermutation(const LvlMIVec& levels, const std::span<const size_t> sums) {
  const size_t n = levels.nMI();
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

/// Applies @p perm (entry j: old index of the new j-th tensor grid) to the tensor grids, their
/// point counts and level sums in place by walking its cycles (consumes @p perm).
void applyPermutation(LvlMIVec& levels, std::vector<CTCoeffType>& coeffs,
                      const std::span<size_t> nGP, const std::span<size_t> sums,
                      std::vector<size_t>& perm) {
  const size_t nDim = levels.nDim();
  LvlType* const lvls = levels.data();
  std::vector<LvlType> row(nDim);
  for (size_t start = 0; start < perm.size(); start++) {
    if (perm[start] == start) continue;
    std::copy_n(lvls + start * nDim, nDim, row.begin());
    const CTCoeffType coeff = coeffs[start];
    const size_t points = nGP[start], sum = sums[start];
    size_t pos = start;
    for (size_t from = perm[pos]; from != start; pos = from, from = perm[pos]) {
      std::copy_n(lvls + from * nDim, nDim, lvls + pos * nDim);
      coeffs[pos] = coeffs[from];
      nGP[pos] = nGP[from];
      sums[pos] = sums[from];
      perm[pos] = pos;
    }
    std::copy_n(row.begin(), nDim, lvls + pos * nDim);
    coeffs[pos] = coeff;
    nGP[pos] = points;
    sums[pos] = sum;
    perm[pos] = pos;
  }
}

/// Positions of the tensor grids at or above the floor, ascending.
std::vector<size_t> headPositions(const std::span<const size_t> nGP, const size_t floorPts) {
  std::vector<size_t> heads;
  for (size_t i = 0; i < nGP.size(); i++) {
    if (nGP[i] >= floorPts) heads.push_back(i);
  }
  return heads;
}

/**
 * The tensor grids at the ascending positions @p heads by decreasing number of grid points, ties
 * in sum-lex order: a stable sort by size (ties keep their positions, usually already in sum-lex
 * order: the tail check or the radix sort ran before), then the runs of equal size that are not in
 * sum-lex order are sorted.
 */
std::vector<size_t> headOrder(const LvlMIVec& levels, const std::span<const size_t> nGP,
                              const std::span<const size_t> sums,
                              const std::vector<size_t>& heads) {
  std::vector<std::pair<size_t, size_t>> bySize;  // (points, position)
  bySize.reserve(heads.size());
  for (const size_t pos : heads) bySize.emplace_back(nGP[pos], pos);
  std::ranges::stable_sort(bySize, std::ranges::greater{}, &std::pair<size_t, size_t>::first);

  std::vector<size_t> order(heads.size());
  std::ranges::transform(bySize, order.begin(), &std::pair<size_t, size_t>::second);
  const auto sumLex = [&, lvls = levels.data(), nDim = levels.nDim()](size_t a, size_t b) {
    return sumLexLess(lvls, nDim, sums, a, b);
  };

  for (size_t begin = 0, end = 0; begin < order.size(); begin = end) {
    while (end < order.size() && bySize[end].first == bySize[begin].first) end++;
    const auto run = std::span(order).subspan(begin, end - begin);
    if (!std::ranges::is_sorted(run, sumLex)) std::ranges::sort(run, sumLex);
  }

  return order;
}

/**
 * Moves the rows (@p width entries each) at the ascending positions @p heads to the end of each
 * other's gaps: every other row moves back by the number of @p heads after it (in order, segment
 * by segment from the end), then the rows of @p order (head indices in their new order, copied
 * before) are written to the front.
 */
template <typename T>
void moveRowsToFront(T* const data, const size_t width, const size_t n,
                     const std::vector<size_t>& heads, const std::vector<size_t>& order) {
  std::vector<T> headRows(order.size() * width);
  
  for (size_t h = 0; h < order.size(); h++) {
    std::copy_n(data + order[h] * width, width, headRows.data() + h * width);
  }

  const size_t nHeads = heads.size();
  for (size_t seg = nHeads; seg-- > 0;) {  // Segment after head seg, before head seg + 1
    const size_t begin = heads[seg] + 1, end = (seg + 1 < nHeads) ? heads[seg + 1] : n;
    std::copy_backward(data + begin * width, data + end * width,
                       data + (end + nHeads - seg - 1) * width);
  }

  std::copy_backward(data, data + heads.front() * width, data + (heads.front() + nHeads) * width);
  std::copy(headRows.begin(), headRows.end(), data);
}

}  // namespace

void sortTensorGrids(LvlMIVec& levels, std::vector<CTCoeffType>& coeffs,
                     const std::span<size_t> nGP, const std::span<size_t> lvlSums,
                     const size_t totalGPCnt) {
  assert(levels.nMI() == coeffs.size() && nGP.size() == coeffs.size());
  assert(lvlSums.size() == coeffs.size());
  
  const size_t floorPts = totalGPCnt / constants::sparse_grid_storage::SMALL_TG_POINT_SHARE_DIVISOR;

  if (!isTailSumLex(levels, lvlSums, nGP, floorPts)) {
    std::vector<size_t> perm = sumLexPermutation(levels, lvlSums);
    applyPermutation(levels, coeffs, nGP, lvlSums, perm);
  }

  const std::vector<size_t> heads = headPositions(nGP, floorPts);

  if (heads.empty()) return;

  const std::vector<size_t> order = headOrder(levels, nGP, lvlSums, heads);
  moveRowsToFront(levels.data(), levels.nDim(), levels.nMI(), heads, order);
  moveRowsToFront(coeffs.data(), 1, coeffs.size(), heads, order);
}

}  // namespace sparse_grid
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
