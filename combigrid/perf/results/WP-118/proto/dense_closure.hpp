// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file dense_closure.hpp
 * @brief WP-118 prototype: a growing downwards-closed multi-index set with dense keys only
 * (contiguous levels, numbered by insertion), the additive hash of misc::dim_adapt_ref and an
 * open-addressing index; CT coefficients are NOT part of the type (free function below).
 *
 * Candidate replacement for SparseMIEntry + MIKeyIndex + MISet (sparse keys + dense copy).
 */
#pragma once

#include <algorithm>
#include <bit>
#include <cassert>
#include <cstdint>
#include <cstring>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/mi_hash.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <stdexcept>
#include <vector>

namespace wp118 {

using sgpp::combigrid::CTCoeffType;
using sgpp::combigrid::LvlMIVec;
using sgpp::combigrid::LvlMIView;
using sgpp::combigrid::LvlType;
using sgpp::combigrid::misc::dim_adapt_ref::changedHash;
using sgpp::combigrid::misc::dim_adapt_ref::componentHash;

class DenseClosure {
 public:
  static constexpr uint32_t NONE = UINT32_MAX;

  explicit DenseClosure(size_t nDim) : nDim_(nDim), maxLvl_(nDim, 0) { rehash(64); }

  size_t nDim() const noexcept { return nDim_; }
  size_t size() const noexcept { return hashes_.size(); }
  const LvlType* data(uint32_t i) const noexcept { return levels_.data() + size_t{i} * nDim_; }
  LvlMIView levels(uint32_t i) const noexcept { return LvlMIView(data(i), nDim_); }
  uint64_t hash(uint32_t i) const noexcept { return hashes_[i]; }
  LvlType maxLvl(size_t dim) const noexcept { return maxLvl_[dim]; }

  static uint64_t hashOf(const LvlType* mi, size_t nDim) noexcept {
    uint64_t h = 0;
    for (size_t k = 0; k < nDim; k++) h += componentHash(k, mi[k]);
    return h;
  }

  /// Index of the dense multi-index @p mi (hash @p h), or NONE.
  uint32_t find(const LvlType* mi, uint64_t h) const noexcept {
    return findIf(h, [&](uint32_t j) {
      return std::memcmp(data(j), mi, nDim_ * sizeof(LvlType)) == 0;
    });
  }

  /// Index of multi-index @p i with component @p dim set to @p lvl, or NONE. O(1) hash.
  uint32_t findNeighbour(uint32_t i, size_t dim, LvlType lvl) const noexcept {
    const LvlType* base = data(i);
    const uint64_t h = changedHash(hashes_[i], dim, base[dim], lvl);
    return findIf(h, [&](uint32_t j) {
      const LvlType* key = data(j);
      return key[dim] == lvl && std::memcmp(key, base, dim * sizeof(LvlType)) == 0 &&
             std::memcmp(key + dim + 1, base + dim + 1, (nDim_ - dim - 1) * sizeof(LvlType)) == 0;
    });
  }

  /// Appends @p mi (absent) with hash @p h.
  uint32_t insert(const LvlType* mi, uint64_t h) {
    const auto idx = static_cast<uint32_t>(size());
    const size_t old = levels_.size();
    levels_.resize(old + nDim_);
    std::memcpy(levels_.data() + old, mi, nDim_ * sizeof(LvlType));
    finishInsert(idx, h);
    return idx;
  }

  /// Appends multi-index @p i with component @p dim set to @p lvl (absent).
  uint32_t insertNeighbour(uint32_t i, size_t dim, LvlType lvl) {
    const uint64_t h = changedHash(hashes_[i], dim, data(i)[dim], lvl);
    const auto idx = static_cast<uint32_t>(size());
    const size_t old = levels_.size();
    levels_.resize(old + nDim_);  // may move: copy by offset afterwards
    std::memcpy(levels_.data() + old, levels_.data() + size_t{i} * nDim_,
                nDim_ * sizeof(LvlType));
    levels_[old + dim] = lvl;
    finishInsert(idx, h);
    return idx;
  }

  void reserve(size_t n) {
    levels_.reserve(n * nDim_);
    hashes_.reserve(n);
    if (2 * n > table_.size()) rehash(std::bit_ceil(2 * n));
  }

  size_t memoryBytes() const noexcept {
    return levels_.capacity() * sizeof(LvlType) + hashes_.capacity() * 8 + table_.capacity() * 8;
  }

 private:
  static constexpr uint64_t EMPTY = UINT64_MAX;

  template <typename M>
  uint32_t findIf(uint64_t h, const M& matches) const noexcept {
    const uint64_t fp = h >> 32;
    for (size_t pos = h & mask_;; pos = (pos + 1) & mask_) {
      const uint64_t slot = table_[pos];
      if (slot == EMPTY) return NONE;
      const auto j = static_cast<uint32_t>(slot);
      if ((slot >> 32) == fp && hashes_[j] == h && matches(j)) return j;
    }
  }

  void finishInsert(uint32_t idx, uint64_t h) {
    hashes_.push_back(h);
    const LvlType* mi = data(idx);
    for (size_t k = 0; k < nDim_; k++) maxLvl_[k] = std::max(maxLvl_[k], mi[k]);
    if (2 * size() > table_.size()) {
      rehash(2 * table_.size());
    } else {
      place(idx);
    }
  }

  void place(uint32_t idx) noexcept {
    size_t pos = hashes_[idx] & mask_;
    while (table_[pos] != EMPTY) pos = (pos + 1) & mask_;
    table_[pos] = ((hashes_[idx] >> 32) << 32) | idx;
  }

  void rehash(size_t cap) {
    table_.assign(cap, EMPTY);
    mask_ = cap - 1;
    for (uint32_t i = 0; i < size(); i++) place(i);
  }

  size_t nDim_;
  std::vector<LvlType> levels_;
  std::vector<uint64_t> hashes_;
  std::vector<uint64_t> table_;
  size_t mask_ = 0;
  std::vector<LvlType> maxLvl_;
};

/**
 * Incremental CT coefficients by composition: after @p idx was inserted (all backward neighbours
 * present), c[l - z] += (-1)^|z| over the backward box (Gray-code walk, O(1) hash per step).
 * @p coeffs must already have an entry for @p idx (set to 0 by the caller).
 */
inline void addCTIncrement(const DenseClosure& set, uint32_t idx, std::vector<CTCoeffType>& coeffs,
                           std::vector<LvlType>& probe, std::vector<uint32_t>& supp) {
  const LvlType* mi = set.data(idx);
  probe.assign(mi, mi + set.nDim());
  supp.clear();
  for (uint32_t k = 0; k < set.nDim(); k++)
    if (mi[k] != 0) supp.push_back(k);
  if (supp.size() >= 63) throw std::length_error("too many components");
  coeffs[idx] += 1;
  uint64_t h = set.hash(idx);
  CTCoeffType parity = 1;
  const uint64_t n = uint64_t{1} << supp.size();
  for (uint64_t g = 1; g < n; g++) {
    const auto bit = static_cast<size_t>(std::countr_zero(g));
    const bool on = (((g ^ (g >> 1)) >> bit) & 1) != 0;
    const uint32_t k = supp[bit];
    const LvlType newLvl = on ? probe[k] - 1 : probe[k] + 1;
    h = changedHash(h, k, probe[k], newLvl);
    probe[k] = newLvl;
    parity = -parity;
    const uint32_t j = set.find(probe.data(), h);
    assert(j != DenseClosure::NONE);
    coeffs[j] += parity;
  }
}

/**
 * Closure of @p mis (any set, e.g. a SparseGrid's non-zero MIs) in one pass + maximal flags:
 * every backward neighbour of every member is looked up, inserted if absent, marked not maximal.
 * Coefficients: @p coeffsIn for the given MIs, 0 for added ones.
 */
inline void closureOf(const LvlMIVec& mis, std::span<const CTCoeffType> coeffsIn, DenseClosure& set,
                      std::vector<CTCoeffType>& coeffs, std::vector<uint8_t>& isMaximal) {
  const size_t d = mis.nDim();
  for (size_t i = 0; i < mis.size(); i++) {
    const LvlType* mi = mis.data() + i * d;
    set.insert(mi, DenseClosure::hashOf(mi, d));
  }
  coeffs.assign(coeffsIn.begin(), coeffsIn.end());
  isMaximal.assign(set.size(), 1);
  for (uint32_t idx = 0; idx < set.size(); idx++) {
    for (size_t k = 0; k < d; k++) {
      const LvlType l = set.data(idx)[k];
      if (l == 0) continue;
      uint32_t j = set.findNeighbour(idx, k, l - 1);
      if (j == DenseClosure::NONE) {
        j = set.insertNeighbour(idx, k, l - 1);
        coeffs.push_back(0);
        isMaximal.push_back(1);
      }
      isMaximal[j] = 0;
    }
  }
}

}  // namespace wp118
