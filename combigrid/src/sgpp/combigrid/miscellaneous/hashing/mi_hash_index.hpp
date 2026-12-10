// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file mi_hash_index.hpp
 * @brief Insert-only open-addressing index of entries numbered by insertion, by their 64-bit hash:
 * the lookup table of the multi-index containers (@c MIDownwardsClosure, @c MIRecordMap).
 */
#pragma once

#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace misc {

/**
 * @brief Maps 64-bit hashes to the entries 0, 1, ... of a container, which keeps the keys itself
 * and decides equality (@ref find takes a predicate).
 *
 * Entry @c i is the @c i -th appended one. Open addressing with linear probing (load factor at
 * most 1/2); a slot holds the entry index and the upper 32 bits of its hash (fingerprint), the
 * full hashes are kept per entry, so a probe compares keys only on a full hash match. At most
 * 2^32 - 1 entries. Const member functions may be called concurrently; @ref append needs exclusive
 * access.
 */
class MIHashIndex {
 public:
  /// Returned by @ref find if no entry matches.
  static constexpr size_t NOT_FOUND = std::numeric_limits<size_t>::max();

  /// @brief Constructs an empty index.
  MIHashIndex();

  /// @brief Returns the number of entries.
  size_t size() const noexcept { return hashes_.size(); }

  /// @brief Returns the hash of entry @p idx.
  uint64_t hash(const size_t idx) const noexcept { return hashes_[idx]; }

  /**
   * @brief Returns the first entry with hash @p hash for which @p matches(idx) holds, or
   * @ref NOT_FOUND. Inline (template): the hot path of every multi-index lookup.
   */
  template <typename Matches>
  size_t find(const uint64_t hash, const Matches& matches) const noexcept {
    const uint64_t fingerprint = hash >> 32;

    for (size_t pos = hash & mask_;; pos = (pos + 1) & mask_) {
      const uint64_t slot = slots_[pos];
      if (slot == EMPTY_SLOT) return NOT_FOUND;
      const size_t idx = static_cast<uint32_t>(slot);
      if ((slot >> 32) == fingerprint && hashes_[idx] == hash && matches(idx)) return idx;
    }
  }

  /**
   * @brief Appends an entry with hash @p hash (the caller keeps its key; no duplicate check).
   * @return Its index.
   * @throws std::length_error beyond 2^32 - 1 entries.
   */
  size_t append(uint64_t hash);

  /// @brief Reserves memory for @p nEntries entries.
  void reserve(size_t nEntries);

  /// @brief Removes all entries.
  void clear() noexcept;

  /**
   * @brief Renumbers the entries: entry @c i becomes the old entry @c order[i] (hashes moved, the
   * slots remapped; no rehash).
   * @param order   A permutation of the entries (new index -> old index).
   * @param visited Scratch (see @c tools::permuteRows).
   */
  void permute(std::span<const size_t> order, std::vector<uint8_t>& visited);

  /// @brief Returns the memory held (capacity) in bytes.
  size_t memoryBytes() const noexcept;

 private:
  static constexpr uint64_t EMPTY_SLOT = std::numeric_limits<uint64_t>::max();

  /// @brief Writes entry @p idx into its slot.
  void place(uint32_t idx) noexcept;

  /// @brief Rebuilds the table with @p capacity slots (a power of two).
  void rehash(size_t capacity);

  std::vector<uint64_t> hashes_;  ///< Per entry: its hash.
  std::vector<uint64_t> slots_;   ///< Fingerprint << 32 | entry index, or EMPTY_SLOT.
  size_t mask_ = 0;               ///< Number of slots - 1.
};

}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
