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
#include <sgpp/combigrid/miscellaneous/hashing/mi_hash.hpp>
#include <sgpp/combigrid/multiindices/mi_downwards_closure.hpp>
#include <sgpp/combigrid/tools/multiindex_vector/multiindex_vector_component_wise_max.hpp>
#include <sgpp/combigrid/tools/permutation/permute_rows.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <utility>
#include <vector>

namespace sgpp {
namespace combigrid {

/// An empty set has its (empty) index.
MIDownwardsClosure::MIDownwardsClosure(const size_t nDim)
    : nDim_(nDim), levels_(nDim, 0), maxLvl_(nDim, 0), neighbour_(nDim, 0), indexed_(true) {}

/// A set taken over as closed keeps its index unbuilt (lazy); otherwise the index is built here
/// while the missing backward neighbours are appended (they do not raise the maxima).
MIDownwardsClosure::MIDownwardsClosure(LvlMIVec mis, const bool assumeDownwardsClosed)
    : nDim_(mis.nDim()),
      levels_(std::move(mis)),
      maxLvl_(nDim_, 0),
      neighbour_(nDim_, 0),
      indexed_(!assumeDownwardsClosed) {
  // Parallel from as many multi-indices as the grids' other passes (a parallel region for a few
  // thousand multi-indices costs more than the pass)
  const LvlMI maxima = size() >= constants::sparse_grid_storage::MIN_TG_FOR_CONCURRENCY
                           ? tools::computeComponentWiseMaxParallel(levels_)
                           : tools::computeComponentWiseMaxSerial(levels_);
  std::copy(maxima.begin(), maxima.end(), maxLvl_.begin());

  if (!assumeDownwardsClosed) {
    hashAllDroppingDuplicates();
    closeDownwards();
  } else {
    assert(isDownwardsClosed());
  }
}

size_t MIDownwardsClosure::memoryBytes() const noexcept {
  return (levels_.size() * nDim_ + maxLvl_.capacity() + neighbour_.capacity()) * sizeof(LvlType) +
         index_.memoryBytes() + maximal_.capacity();
}

/// @name Lookups
/// @{

size_t MIDownwardsClosure::find(const std::span<const LvlType> mi, const uint64_t hash) const {
  ensureIndexed();
  return lookup(mi, hash);
}

size_t MIDownwardsClosure::find(const std::span<const LvlType> mi) const {
  return find(mi, misc::mi_hash::hashOf(mi));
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

/// The new multi-index is maximal; its backward neighbours (present) no longer are.
size_t MIDownwardsClosure::insert(const std::span<const LvlType> mi, const uint64_t hash) {
  ensureIndexed();
  assert(mi.size() == nDim_ && hash == misc::mi_hash::hashOf(mi) && lookup(mi, hash) == NOT_FOUND);

  const size_t idx = append(mi, hash);
  maximal_.push_back(1);

  for (size_t dim = 0; dim < nDim_; dim++) {
    const LvlType lvl = mi[dim];
    if (lvl == 0) continue;
    const size_t back = lookupNeighbour(idx, dim, lvl - 1);
    assert(back != NOT_FOUND);  // the set stays downwards closed
    maximal_[back] = 0;
  }
  return idx;
}

size_t MIDownwardsClosure::insert(const std::span<const LvlType> mi) {
  return insert(mi, misc::mi_hash::hashOf(mi));
}

size_t MIDownwardsClosure::insertNeighbour(const size_t idx, const size_t dim, const LvlType lvl) {
  const uint64_t h = misc::mi_hash::changedHash(hash(idx), dim, getMI(idx)[dim], lvl);
  return insert(neighbourOf(idx, dim, lvl), h);
}

void MIDownwardsClosure::reserve(const size_t nMI) {
  levels_.reserve(nMI);
  if (indexed_.isSet()) {
    index_.reserve(nMI);
    maximal_.reserve(nMI);
  }
}

/// Levels always; hashes, table and maximal flags only if built (else they are built later, in
/// the new order).
void MIDownwardsClosure::permute(const std::span<const size_t> order) {
  assert(order.size() == size());

  std::vector<uint8_t> visited;
  tools::permuteRows(std::span(levels_.data(), levels_.size() * nDim_), order, visited);
  if (indexed_.isSet()) {
    index_.permute(order, visited);
    tools::permuteRows(std::span(maximal_), order, visited);
  }
}

/// @}

bool MIDownwardsClosure::operator==(const MIDownwardsClosure& other) const noexcept {
  return nDim_ == other.nDim_ && levels_ == other.levels_;
}

/// Hashes in index order; then each multi-index marks its backward neighbours as not maximal.
void MIDownwardsClosure::buildIndex() const {
  const size_t n = size();
  index_.clear();
  index_.reserve(n);
  for (size_t idx = 0; idx < n; idx++) index_.append(misc::mi_hash::hashOf(getMI(idx)));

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
    const uint64_t h = misc::mi_hash::hashOf(row);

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

bool MIDownwardsClosure::isDownwardsClosed() const {
  return MIDownwardsClosure(levels_).size() == size();
}

size_t MIDownwardsClosure::lookup(const std::span<const LvlType> mi,
                                  const uint64_t hash) const noexcept {
  assert(mi.size() == nDim_);

  return index_.find(hash, [&](const size_t idx) {
    return std::memcmp(levels_.data() + idx * nDim_, mi.data(), nDim_ * sizeof(LvlType)) == 0;
  });
}

/// Compares a candidate with the base multi-index outside @p dim (two contiguous ranges).
size_t MIDownwardsClosure::lookupNeighbour(const size_t idx, const size_t dim,
                                           const LvlType lvl) const noexcept {
  const LvlType* const base = levels_.data() + idx * nDim_;
  const uint64_t h = misc::mi_hash::changedHash(index_.hash(idx), dim, base[dim], lvl);

  return index_.find(h, [&](const size_t j) {
    const LvlType* const key = levels_.data() + j * nDim_;
    return key[dim] == lvl && std::memcmp(key, base, dim * sizeof(LvlType)) == 0 &&
           std::memcmp(key + dim + 1, base + dim + 1, (nDim_ - dim - 1) * sizeof(LvlType)) == 0;
  });
}

size_t MIDownwardsClosure::append(const std::span<const LvlType> mi, const uint64_t hash) {
  levels_.push_back(LvlMIView(mi.data(), nDim_));

  for (size_t dim = 0; dim < nDim_; dim++) {
    maxLvl_[dim] = std::max(maxLvl_[dim], mi[dim]);
  }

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
        back = append(neighbourOf(idx, dim, lvl - 1),
                      misc::mi_hash::changedHash(index_.hash(idx), dim, lvl, lvl - 1));
        maximal_.push_back(1);
      }
      maximal_[back] = 0;
    }
  }
}

}  // namespace combigrid
}  // namespace sgpp
