// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <bit>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/mi_hash.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/mi_set.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/sparse_mi_entry.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <stdexcept>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace misc {
namespace dim_adapt_ref {

MISet::MISet(const size_t nDim) : nDim_(nDim), maxLvl_(nDim, 0) {}

size_t MISet::memoryBytes() const noexcept {
  return keys_.memoryBytes() + levels_.capacity() * sizeof(LvlType) +
         coefficients_.capacity() * sizeof(CTCoeffType) + maxLvl_.capacity() * sizeof(LvlType) +
         probe_.capacity() * sizeof(SparseMIEntry);
}

uint32_t MISet::insertWithCoefficient(const std::span<const SparseMIEntry> key, const uint64_t hash,
                                      const CTCoeffType coefficient) {
  const uint32_t idx = keys_.insert(key, hash);
  levels_.resize(levels_.size() + nDim_, 0);
  LvlType* const dense = levels_.data() + static_cast<size_t>(idx) * nDim_;
  for (const SparseMIEntry& e : key) {
    assert(e.dim < nDim_);
    dense[e.dim] = e.lvl;
    maxLvl_[e.dim] = std::max(maxLvl_[e.dim], e.lvl);
  }
  coefficients_.push_back(coefficient);
  return idx;
}

uint32_t MISet::insert(const std::span<const SparseMIEntry> key, const uint64_t hash) {
  const uint32_t idx = insertWithCoefficient(key, hash, 1);
  addToBackwardBox(idx);
  return idx;
}

void MISet::reserve(const size_t nMI, const size_t nEntries) {
  keys_.reserve(nMI, nEntries);
  levels_.reserve(nMI * nDim_);
  coefficients_.reserve(nMI);
}

/**
 * Gray-code walk over the subsets z of supp(l): step g toggles bit ctz(g) (component supp[bit]
 * goes down by one when the bit turns on, up when it turns off), the parity alternates, and the
 * probe's hash follows from the previous one. Components that drop to level 0 stay in the probe
 * (the lookup skips them).
 */
void MISet::addToBackwardBox(const uint32_t idx) {
  const std::span<const SparseMIEntry> key = keys_.entries(idx);
  if (key.size() >= 63) throw std::length_error("MISet: multi-index with too many components");
  probe_.assign(key.begin(), key.end());
  uint64_t h = keys_.hash(idx);
  CTCoeffType parity = 1;
  const uint64_t nSubsets = uint64_t{1} << key.size();
  for (uint64_t g = 1; g < nSubsets; g++) {
    const auto bit = static_cast<size_t>(std::countr_zero(g));
    const bool on = (((g ^ (g >> 1)) >> bit) & 1) != 0;
    SparseMIEntry& e = probe_[bit];
    const LvlType newLvl = on ? e.lvl - 1 : e.lvl + 1;
    h = changedHash(h, e.dim, e.lvl, newLvl);
    e.lvl = newLvl;
    parity = -parity;
    const uint32_t j = keys_.find(probe_, h);
    assert(j != NONE);  // downwards closed
    coefficients_[j] += parity;
  }
}

}  // namespace dim_adapt_ref
}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
