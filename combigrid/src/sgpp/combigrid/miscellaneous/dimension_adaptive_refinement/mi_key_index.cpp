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
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/mi_key_index.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/sparse_mi_entry.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <stdexcept>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace misc {
namespace dim_adapt_ref {

namespace {

constexpr uint64_t EMPTY_SLOT = UINT64_MAX;
constexpr size_t INITIAL_CAPACITY = 64;

uint64_t fingerprint(const uint64_t hash) noexcept { return hash >> 32; }

/// Number of components of @p probe with a non-zero level.
size_t nonZeroCount(const std::span<const SparseMIEntry> probe) noexcept {
  return static_cast<size_t>(
      std::ranges::count_if(probe, [](const SparseMIEntry& e) { return e.lvl != 0; }));
}

/// Whether @p key equals @p probe without its zero components (@p probeNnz of them are non-zero).
bool equalsProbe(const std::span<const SparseMIEntry> key,
                 const std::span<const SparseMIEntry> probe, const size_t probeNnz) noexcept {
  if (key.size() != probeNnz) return false;
  size_t k = 0;
  for (const SparseMIEntry& e : probe) {
    if (e.lvl == 0) continue;
    if (key[k] != e) return false;
    k++;
  }
  return true;
}

/**
 * Whether @p key equals @p base with component @p dim set to @p lvl: the components of the
 * modified base are produced in order and compared one by one with those of @p key.
 */
bool equalsNeighbour(const std::span<const SparseMIEntry> key,
                     const std::span<const SparseMIEntry> base, const uint32_t dim,
                     const LvlType lvl) noexcept {
  size_t k = 0;
  const auto next = [&](const SparseMIEntry e) {
    if (k == key.size() || key[k] != e) return false;
    k++;
    return true;
  };
  bool placed = false;
  for (const SparseMIEntry& e : base) {
    if (!placed && e.dim >= dim) {
      placed = true;
      if (lvl != 0 && !next({dim, lvl})) return false;
      if (e.dim == dim) continue;
    }
    if (!next(e)) return false;
  }
  if (!placed && lvl != 0 && !next({dim, lvl})) return false;
  return k == key.size();
}

}  // namespace

MIKeyIndex::MIKeyIndex() : offsets_{0} { rehash(INITIAL_CAPACITY); }

template <typename Matches>
uint32_t MIKeyIndex::findIf(const uint64_t hash, const Matches& matches) const noexcept {
  const uint64_t fp = fingerprint(hash);
  for (size_t pos = hash & mask_;; pos = (pos + 1) & mask_) {
    const uint64_t slot = table_[pos];
    if (slot == EMPTY_SLOT) return NONE;
    const auto idx = static_cast<uint32_t>(slot);
    if ((slot >> 32) == fp && hashes_[idx] == hash && matches(idx)) return idx;
  }
}

uint32_t MIKeyIndex::find(const std::span<const SparseMIEntry> probe,
                          const uint64_t hash) const noexcept {
  const size_t nnz = nonZeroCount(probe);
  return findIf(hash, [&](const uint32_t idx) { return equalsProbe(entries(idx), probe, nnz); });
}

uint32_t MIKeyIndex::findNeighbour(const uint32_t idx, const uint32_t dim,
                                   const LvlType lvl) const noexcept {
  const std::span<const SparseMIEntry> base = entries(idx);
  const auto it = std::ranges::find(base, dim, &SparseMIEntry::dim);
  const LvlType oldLvl = (it == base.end()) ? 0 : it->lvl;
  const uint64_t h = changedHash(hashes_[idx], dim, oldLvl, lvl);
  return findIf(h, [&](const uint32_t j) { return equalsNeighbour(entries(j), base, dim, lvl); });
}

uint32_t MIKeyIndex::findDense(const LvlMIView mi) const noexcept {
  size_t nnz = 0;
  for (size_t dim = 0; dim < mi.size(); dim++) nnz += (mi[dim] != 0);
  return findIf(hashOf(mi), [&](const uint32_t idx) {
    const std::span<const SparseMIEntry> key = entries(idx);
    return key.size() == nnz &&
           std::ranges::all_of(key, [&](const SparseMIEntry& e) { return mi[e.dim] == e.lvl; });
  });
}

uint32_t MIKeyIndex::insert(const std::span<const SparseMIEntry> key, const uint64_t hash) {
  assert(find(key, hash) == NONE && nonZeroCount(key) == key.size());
  if (size() >= NONE - 1) throw std::length_error("MIKeyIndex: too many multi-indices");
  const auto idx = static_cast<uint32_t>(size());
  hashes_.push_back(hash);
  entries_.insert(entries_.end(), key.begin(), key.end());
  offsets_.push_back(static_cast<uint32_t>(entries_.size()));
  if (2 * size() > table_.size()) {
    rehash(2 * table_.size());
  } else {
    placeInTable(idx);
  }
  return idx;
}

void MIKeyIndex::reserve(const size_t nKeys, const size_t nEntries) {
  hashes_.reserve(nKeys);
  offsets_.reserve(nKeys + 1);
  entries_.reserve(nEntries);
  if (2 * nKeys > table_.size()) rehash(std::bit_ceil(2 * nKeys));
}

void MIKeyIndex::clear() noexcept {
  hashes_.clear();
  offsets_.assign(1, 0);
  entries_.clear();
  std::ranges::fill(table_, EMPTY_SLOT);
}

size_t MIKeyIndex::memoryBytes() const noexcept {
  return hashes_.capacity() * sizeof(uint64_t) + offsets_.capacity() * sizeof(uint32_t) +
         entries_.capacity() * sizeof(SparseMIEntry) + table_.capacity() * sizeof(uint64_t);
}

uint64_t MIKeyIndex::hashOf(const std::span<const SparseMIEntry> probe) noexcept {
  uint64_t h = 0;
  for (const SparseMIEntry& e : probe) h += componentHash(e.dim, e.lvl);
  return h;
}

uint64_t MIKeyIndex::hashOf(const LvlMIView mi) noexcept {
  uint64_t h = 0;
  for (size_t dim = 0; dim < mi.size(); dim++) h += componentHash(dim, mi[dim]);
  return h;
}

void MIKeyIndex::placeInTable(const uint32_t idx) noexcept {
  const uint64_t hash = hashes_[idx];
  size_t pos = hash & mask_;
  while (table_[pos] != EMPTY_SLOT) pos = (pos + 1) & mask_;
  table_[pos] = (fingerprint(hash) << 32) | idx;
}

void MIKeyIndex::rehash(const size_t capacity) {
  assert(std::has_single_bit(capacity));
  table_.assign(capacity, EMPTY_SLOT);
  mask_ = capacity - 1;
  for (uint32_t idx = 0; idx < size(); idx++) placeInTable(idx);
}

}  // namespace dim_adapt_ref
}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
