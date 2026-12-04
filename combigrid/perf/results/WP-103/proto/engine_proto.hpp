// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file engine_proto.hpp
 * @brief WP-103 prototype of the refinement engine's set: flat multi-index store, open-addressing
 * index with an additive (Zobrist-style) hash, incremental CT coefficients, admissibility.
 *
 * Not library code: evidence for the architecture study (results/WP-103/plan.md).
 */
#pragma once

#include <sgpp_combigrid.hpp>

#include <bit>
#include <cassert>
#include <cstdint>
#include <cstring>
#include <vector>

namespace proto {

using sgpp::combigrid::CTCoeffType;
using sgpp::combigrid::LvlType;

/// 64-bit mix (splitmix64 finalizer).
inline uint64_t mix(uint64_t x) {
  x ^= x >> 30;
  x *= 0xbf58476d1ce4e5b9ULL;
  x ^= x >> 27;
  x *= 0x94d049bb133111ebULL;
  x ^= x >> 31;
  return x;
}

/// Additive hash term of component (dim, lvl); h(l) = sum over dims of term(dim, l_dim) - term(dim, 0)
/// so that zero components contribute nothing (h of a sparse MI costs O(nnz)).
inline uint64_t term(const size_t dim, const LvlType lvl) {
  return lvl == 0 ? 0 : mix((static_cast<uint64_t>(dim) << 32) ^ lvl ^ 0x9e3779b97f4a7c15ULL);
}

/**
 * Downwards-closed multi-index set with CT coefficients, kept incrementally.
 * Index of a MI = insertion order. Hash of each stored MI kept, so neighbour hashes are O(1).
 */
class MISet {
 public:
  static constexpr uint32_t NONE = UINT32_MAX;

  explicit MISet(const size_t nDim) : nDim_(nDim) { rehash(1024); }

  size_t nDim() const { return nDim_; }
  size_t size() const { return coeffs_.size(); }
  const LvlType* mi(const size_t idx) const { return lvls_.data() + idx * nDim_; }
  uint64_t hashOf(const size_t idx) const { return hashes_[idx]; }
  const std::vector<CTCoeffType>& coeffs() const { return coeffs_; }
  const std::vector<LvlType>& flat() const { return lvls_; }

  static uint64_t hashMI(const LvlType* mi, const size_t nDim) {
    uint64_t h = 0;
    for (size_t k = 0; k < nDim; k++) h += term(k, mi[k]);
    return h;
  }

  /// Index of @p mi (with precomputed hash @p h) or NONE.
  uint32_t find(const LvlType* mi, const uint64_t h) const {
    for (size_t pos = h & mask_;; pos = (pos + 1) & mask_) {
      const uint32_t idx = table_[pos];
      if (idx == NONE) return NONE;
      if (hashes_[idx] == h && std::memcmp(this->mi(idx), mi, nDim_ * sizeof(LvlType)) == 0)
        return idx;
    }
  }

  /// Index of the neighbour mi(idx) + delta * e_dim (delta = +1 / -1), or NONE.
  uint32_t findNeighbour(const size_t idx, const size_t dim, const int delta,
                         std::vector<LvlType>& scratch) const {
    const LvlType old = mi(idx)[dim];
    if (delta < 0 && old == 0) return NONE;
    const LvlType neu = static_cast<LvlType>(static_cast<int>(old) + delta);
    const uint64_t h = hashes_[idx] - term(dim, old) + term(dim, neu);
    std::memcpy(scratch.data(), mi(idx), nDim_ * sizeof(LvlType));
    scratch[dim] = neu;
    return find(scratch.data(), h);
  }

  /// Appends @p mi with coefficient @p c, without touching other coefficients (reconstruction).
  uint32_t insertRaw(const LvlType* mi, const CTCoeffType c) {
    const uint32_t idx = static_cast<uint32_t>(coeffs_.size());
    lvls_.insert(lvls_.end(), mi, mi + nDim_);
    hashes_.push_back(hashMI(mi, nDim_));
    coeffs_.push_back(c);
    if (2 * (coeffs_.size()) > table_.size()) rehash(2 * table_.size());
    placeInTable(idx);
    return idx;
  }

  /// Appends @p mi (must be absent; its backward neighbours present) and updates the CT
  /// coefficients of its backward box: c_{l-z} += (-1)^{|z|}, z in {0,1}^d, z <= supp(l).
  uint32_t insert(const LvlType* mi, std::vector<LvlType>& scratch, std::vector<size_t>& supp) {
    const uint64_t h = hashMI(mi, nDim_);
    assert(find(mi, h) == NONE);
    const uint32_t idx = static_cast<uint32_t>(coeffs_.size());
    lvls_.insert(lvls_.end(), mi, mi + nDim_);
    hashes_.push_back(h);
    coeffs_.push_back(1);
    if (2 * (coeffs_.size()) > table_.size()) rehash(2 * table_.size());
    placeInTable(idx);
    updateBackwardBox(idx, scratch, supp);
    return idx;
  }

 private:
  void placeInTable(const uint32_t idx) {
    size_t pos = hashes_[idx] & mask_;
    while (table_[pos] != NONE) pos = (pos + 1) & mask_;
    table_[pos] = idx;
  }

  void rehash(const size_t cap) {
    table_.assign(cap, NONE);
    mask_ = cap - 1;
    for (uint32_t i = 0; i < coeffs_.size(); i++) placeInTable(i);
  }

  /// Gray-code walk over the subsets of supp(l): one component changes per step (O(1) hash).
  void updateBackwardBox(const uint32_t idx, std::vector<LvlType>& scratch,
                         std::vector<size_t>& supp) {
    const LvlType* l = mi(idx);
    supp.clear();
    for (size_t k = 0; k < nDim_; k++)
      if (l[k] > 0) supp.push_back(k);
    std::memcpy(scratch.data(), l, nDim_ * sizeof(LvlType));
    uint64_t h = hashes_[idx];
    int parity = 1;
    const uint64_t nSubsets = uint64_t{1} << supp.size();
    for (uint64_t g = 1; g < nSubsets; g++) {
      const size_t bit = static_cast<size_t>(std::countr_zero(g));
      const size_t k = supp[bit];
      const LvlType old = scratch[k];
      // Gray code: bit toggles; toggled on -> subtract 1, toggled off -> add 1
      const bool on = ((g ^ (g >> 1)) >> bit) & 1;
      const LvlType neu = on ? old - 1 : old + 1;
      h += term(k, neu) - term(k, old);
      scratch[k] = neu;
      parity = -parity;
      const uint32_t j = find(scratch.data(), h);
      assert(j != NONE);  // downwards closed
      coeffs_[j] += parity;
    }
  }

  size_t nDim_;
  std::vector<LvlType> lvls_;
  std::vector<uint64_t> hashes_;
  std::vector<CTCoeffType> coeffs_;
  std::vector<uint32_t> table_;
  size_t mask_ = 0;
};

}  // namespace proto
