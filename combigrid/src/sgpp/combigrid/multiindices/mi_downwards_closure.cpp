// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <sgpp/combigrid/constants.hpp>
#include <sgpp/combigrid/miscellaneous/hashing/mi_hash_index.hpp>
#include <sgpp/combigrid/multiindices/mi_downwards_closure.hpp>
#include <sgpp/combigrid/tools/multiindex/multiindex_utilities.hpp>
#include <sgpp/combigrid/tools/permutation/permute_rows.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <utility>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace {

/// Returns the level sum of @p row (@p nDim levels) and raises @p maxima (@p nDim entries) to
/// its levels.
LvlType lvlSumRaisingMaxima(const LvlType* const row, const size_t nDim, LvlType* const maxima) {
  LvlType sum = 0;
  for (size_t dim = 0; dim < nDim; dim++) {
    maxima[dim] = std::max(maxima[dim], row[dim]);
    sum += row[dim];
  }
  return sum;
}

}  // namespace

/// An empty set has its (empty) index.
MIDownwardsClosure::MIDownwardsClosure(const size_t nDim)
    : nDim_(nDim), levels_(nDim, 0), maxLvl_(nDim, 0), neighbour_(nDim, 0), indexed_(true) {}

/// A set taken over as closed keeps its index unbuilt (lazy); otherwise the index is built here
/// while the missing backward neighbours are appended. The maxima and level sums come from one
/// pass over the final set.
MIDownwardsClosure::MIDownwardsClosure(LvlMIVec mis, const bool assumeDownwardsClosed)
    : nDim_(mis.nDim()),
      levels_(std::move(mis)),
      maxLvl_(nDim_, 0),
      neighbour_(nDim_, 0),
      indexed_(!assumeDownwardsClosed) {
  if (!assumeDownwardsClosed) {
    hashAllDroppingDuplicates();
    closeDownwards();
  } else {
    assert(getMIs().isDownwardsClosed());
  }
  computeMaxLvlsAndLvlSums();
}

size_t MIDownwardsClosure::memoryBytes() const noexcept {
  return (levels_.size() * nDim_ + lvlSums_.capacity() + maxLvl_.capacity() +
          neighbour_.capacity()) *
             sizeof(LvlType) +
         index_.memoryBytes() + maximal_.capacity();
}

/// @name Lookups
/// @{

size_t MIDownwardsClosure::find(const std::span<const LvlType> mi, const uint64_t hash) const {
  ensureIndexed();
  return lookup(mi, hash);
}

size_t MIDownwardsClosure::find(const std::span<const LvlType> mi) const {
  return find(mi, tools::mi::hashOf(mi));
}

size_t MIDownwardsClosure::findNeighbour(const size_t idx, const size_t dim,
                                         const LvlType lvl) const {
  ensureIndexed();
  return lookupNeighbour(idx, dim, lvl);
}

size_t MIDownwardsClosure::forwardNeighbour(const size_t idx, const size_t dim) const {
  return findNeighbour(idx, dim, getMI(idx)[dim] + 1);
}

size_t MIDownwardsClosure::backwardNeighbour(const size_t idx, const size_t dim) const {
  const LvlType lvl = getMI(idx)[dim];
  return lvl == 0 ? NOT_FOUND : findNeighbour(idx, dim, lvl - 1);
}

/// @}

/// @name Insertion and order
/// @{

/// The new multi-index is maximal; its backward neighbours (present) no longer are. One pass over
/// its components updates the maxima and computes its level sum.
size_t MIDownwardsClosure::insert(const std::span<const LvlType> mi, const uint64_t hash) {
  ensureIndexed();
  assert(mi.size() == nDim_ && hash == tools::mi::hashOf(mi) && lookup(mi, hash) == NOT_FOUND);

  const size_t idx = appendRow(mi, hash);
  maximal_.push_back(1);

  LvlType lvlSum = 0;
  for (size_t dim = 0; dim < nDim_; dim++) {
    const LvlType lvl = mi[dim];
    maxLvl_[dim] = std::max(maxLvl_[dim], lvl);
    lvlSum += lvl;
    if (lvl == 0) continue;
    const size_t back = lookupNeighbour(idx, dim, lvl - 1);
    assert(back != NOT_FOUND);  // the set stays downwards closed
    maximal_[back] = 0;
  }
  lvlSums_.push_back(lvlSum);
  return idx;
}

size_t MIDownwardsClosure::insert(const std::span<const LvlType> mi) {
  return insert(mi, tools::mi::hashOf(mi));
}

size_t MIDownwardsClosure::insertNeighbour(const size_t idx, const size_t dim, const LvlType lvl) {
  const uint64_t h = tools::mi::changedHash(hash(idx), dim, getMI(idx)[dim], lvl);
  return insert(neighbourOf(idx, dim, lvl), h);
}

void MIDownwardsClosure::reserve(const size_t nMI) {
  levels_.reserve(nMI);
  lvlSums_.reserve(nMI);
  if (indexed_.isSet()) {
    index_.reserve(nMI);
    maximal_.reserve(nMI);
  }
}

/// Levels and level sums always; hashes, table and maximal flags only if built (else they are
/// built later, in the new order). The per-multi-index arrays move in one cycle walk.
void MIDownwardsClosure::permute(const std::span<const size_t> order) {
  assert(order.size() == size());

  std::vector<uint8_t> visited;
  const std::span<LvlType> levels(levels_.data(), levels_.size() * nDim_);
  if (indexed_.isSet()) {
    tools::permuteRows(order, visited, levels, std::span(lvlSums_), std::span(maximal_));
    index_.permute(order, visited);
  } else {
    tools::permuteRows(order, visited, levels, std::span(lvlSums_));
  }
}

/// @}

bool MIDownwardsClosure::operator==(const MIDownwardsClosure& other) const noexcept {
  return nDim_ == other.nDim_ && levels_ == other.levels_;
}

/// Equal sizes and every multi-index found (both sets are without duplicates).
bool MIDownwardsClosure::sameSet(const MIDownwardsClosure& other) const {
  if (nDim_ != other.nDim_ || size() != other.size()) return false;

  for (size_t idx = 0; idx < size(); idx++) {
    if (other.find(getMI(idx)) == NOT_FOUND) return false;
  }
  return true;
}

/// Hashes in index order; then each multi-index marks its backward neighbours as not maximal.
void MIDownwardsClosure::buildIndex() const {
  const size_t n = size();
  index_.clear();
  index_.reserve(n);
  for (size_t idx = 0; idx < n; idx++) index_.append(tools::mi::hashOf(getMI(idx)));

  maximal_.assign(n, 1);
  for (size_t idx = 0; idx < n; idx++) {
    const LvlMIView lvls = getMI(idx);
    for (size_t dim = 0; dim < nDim_; dim++) {
      if (lvls[dim] == 0) continue;
      const size_t back = lookupNeighbour(idx, dim, lvls[dim] - 1);
      assert(back != NOT_FOUND);  // downwards closed
      maximal_[back] = 0;
    }
  }
}

/// A duplicate is found among the rows kept so far and dropped (the rows are compacted in place).
void MIDownwardsClosure::hashAllDroppingDuplicates() {
  index_.reserve(size());
  LvlType* const lvls = levels_.data();
  size_t nKept = 0;

  for (size_t idx = 0; idx < size(); idx++) {
    const std::span<const LvlType> row(lvls + idx * nDim_, nDim_);
    const uint64_t h = tools::mi::hashOf(row);

    if (lookup(row, h) == NOT_FOUND) {
      if (nKept != idx) {
        std::copy_n(row.data(), nDim_, lvls + nKept * nDim_);
      }
      index_.append(h);
      nKept++;
    }
  }
  levels_.resize(nKept);
}

size_t MIDownwardsClosure::lookup(const std::span<const LvlType> mi,
                                  const uint64_t hash) const noexcept {
  assert(mi.size() == nDim_);

  return index_.find(hash, [&](const size_t idx) {
    return std::memcmp(levels_.data() + idx * nDim_, mi.data(), nDim_ * sizeof(LvlType)) == 0;
  });
}

size_t MIDownwardsClosure::lookupNeighbour(const size_t idx, const size_t dim,
                                           const LvlType lvl) const noexcept {
  return tools::mi::findNeighbourRow(index_, levels_.data(), nDim_, idx, dim, lvl);
}

size_t MIDownwardsClosure::appendRow(const std::span<const LvlType> mi, const uint64_t hash) {
  levels_.push_back(LvlMIView(mi.data(), nDim_));
  return index_.append(hash);
}

std::span<const LvlType> MIDownwardsClosure::neighbourOf(const size_t idx, const size_t dim,
                                                         const LvlType lvl) {
  const LvlMIView base = getMI(idx);

  std::copy(base.begin(), base.end(), neighbour_.begin());
  neighbour_[dim] = lvl;

  return neighbour_;
}

void MIDownwardsClosure::closeDownwards() {
  maximal_.assign(size(), 1);

  for (size_t idx = 0; idx < size(); idx++) {
    for (size_t dim = 0; dim < nDim_; dim++) {
      const LvlType lvl = levels_(idx, dim);
      if (lvl == 0) continue;

      size_t back = lookupNeighbour(idx, dim, lvl - 1);
      if (back == NOT_FOUND) {
        back = appendRow(neighbourOf(idx, dim, lvl - 1),
                         tools::mi::changedHash(index_.hash(idx), dim, lvl, lvl - 1));
        maximal_.push_back(1);
      }
      maximal_[back] = 0;
    }
  }
}

/// Parallel from as many multi-indices as the grids' other passes (a parallel region for a few
/// thousand multi-indices costs more than the pass), with the maxima as an array reduction:
/// private per-thread copies (shared per-partition maxima in one array were 3x slower at 16
/// threads from false sharing); exact either way.
void MIDownwardsClosure::computeMaxLvlsAndLvlSums() {
  const size_t n = size(), nDim = nDim_;
  lvlSums_.resize(n);
  if (nDim == 0) return;  // sums 0, no maxima

  const LvlType* const lvls = levels_.data();
  LvlType* const sums = lvlSums_.data();
  LvlType* const maxima = maxLvl_.data();

  if (n < constants::sparse_grid_storage::MIN_TG_FOR_CONCURRENCY) {
    for (size_t idx = 0; idx < n; idx++) {
      sums[idx] = lvlSumRaisingMaxima(lvls + idx * nDim, nDim, maxima);
    }
    return;
  }

#pragma omp parallel for schedule(static) reduction(max : maxima[ : nDim])
  for (size_t idx = 0; idx < n; idx++) {
    sums[idx] = lvlSumRaisingMaxima(lvls + idx * nDim, nDim, maxima);
  }
}

}  // namespace combigrid
}  // namespace sgpp
