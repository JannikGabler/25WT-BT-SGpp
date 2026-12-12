// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <bit>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <sgpp/combigrid/miscellaneous/hashing/mi_hash_index.hpp>
#include <sgpp/combigrid/tools/permutation/permute_rows.hpp>
#include <span>
#include <stdexcept>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace misc {

namespace {
constexpr size_t INITIAL_CAPACITY = 64;
}  // namespace

MIHashIndex::MIHashIndex() { rehash(INITIAL_CAPACITY); }

size_t MIHashIndex::append(const uint64_t hash) {
  if (size() >= std::numeric_limits<uint32_t>::max()) {
    throw std::length_error("Too many entries");
  }

  const auto idx = static_cast<uint32_t>(size());
  hashes_.push_back(hash);

  if (2 * size() > slots_.size()) {
    rehash(2 * slots_.size());
  } else {
    place(idx);
  }
  return idx;
}

void MIHashIndex::reserve(const size_t nEntries) {
  hashes_.reserve(nEntries);
  if (2 * nEntries > slots_.size()) rehash(std::bit_ceil(2 * nEntries));
}

void MIHashIndex::clear() noexcept {
  hashes_.clear();
  std::ranges::fill(slots_, EMPTY_SLOT);
}

/// The slots keep their positions (same hashes); only the entry indices in them change.
void MIHashIndex::permute(const std::span<const size_t> order, std::vector<uint8_t>& visited) {
  assert(order.size() == size());

  tools::permuteRows(order, visited, std::span(hashes_));

  std::vector<uint32_t> newIndex(order.size());
  for (size_t idx = 0; idx < order.size(); idx++) newIndex[order[idx]] = static_cast<uint32_t>(idx);

  for (uint64_t& slot : slots_) {
    if (slot == EMPTY_SLOT) continue;
    slot = ((slot >> 32) << 32) | newIndex[static_cast<uint32_t>(slot)];
  }
}

size_t MIHashIndex::memoryBytes() const noexcept {
  return (hashes_.capacity() + slots_.capacity()) * sizeof(uint64_t);
}

void MIHashIndex::place(const uint32_t idx) noexcept {
  const uint64_t hash = hashes_[idx];
  size_t pos = hash & mask_;
  while (slots_[pos] != EMPTY_SLOT) pos = (pos + 1) & mask_;
  slots_[pos] = ((hash >> 32) << 32) | idx;
}

void MIHashIndex::rehash(const size_t capacity) {
  assert(std::has_single_bit(capacity));

  slots_.assign(capacity, EMPTY_SLOT);
  mask_ = capacity - 1;

  for (uint32_t idx = 0; idx < size(); idx++) place(idx);
}

}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
