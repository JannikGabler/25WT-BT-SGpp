// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file mi_key_index.hpp
 * @brief Hash index of level multi-indices in sparse form (keys numbered by insertion), the
 * lookup structure of the dimension-adaptive refinement.
 */
#pragma once

#include <cstddef>
#include <cstdint>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/sparse_mi_entry.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace misc {
namespace dim_adapt_ref {

/**
 * @brief Insert-only hash index of level multi-indices, stored as sparse keys (the non-zero
 * components by increasing dimension) with their additive hash (@c componentHash).
 *
 * Key @c i is the @c i -th inserted one. Lookups cost one hash computation (O(1) for neighbours
 * of a stored key: the hash of a stored key is kept) and an O(nnz) comparison on a fingerprint
 * match; no dense multi-index is touched, so the cost does not grow with the dimensionality for
 * sparse multi-indices (refinement sets in d = 10 ... 100 have 2.5 ... 3.3 non-zero components
 * on average).
 *
 * Open addressing with linear probing (load factor at most 1/2); a slot holds the key index and
 * the upper 32 bits of its hash (fingerprint). Const member functions may be called
 * concurrently; @ref insert needs exclusive access and invalidates the spans of @ref entries.
 */
class MIKeyIndex {
 public:
  /// Returned by the lookups if the key is absent.
  static constexpr uint32_t NONE = UINT32_MAX;

  /// @brief Constructs an empty index.
  MIKeyIndex();

  /// @brief Returns the number of keys.
  size_t size() const noexcept { return hashes_.size(); }

  /// @brief Returns the hash of key @p idx.
  uint64_t hash(const uint32_t idx) const noexcept { return hashes_[idx]; }

  /// @brief Returns the non-zero components of key @p idx (by increasing dimension).
  std::span<const SparseMIEntry> entries(const uint32_t idx) const noexcept {
    return {entries_.data() + offsets_[idx], entries_.data() + offsets_[idx + 1]};
  }

  /**
   * @brief Returns the index of the key equal to @p probe, or @ref NONE.
   * @param probe Components by increasing dimension; components with level 0 are skipped.
   * @param hash  Hash of @p probe (@ref hashOf).
   */
  uint32_t find(std::span<const SparseMIEntry> probe, uint64_t hash) const noexcept;

  /// @brief Returns the index of the key equal to key @p idx with component @p dim set to
  /// @p lvl, or @ref NONE (no scratch memory: usable concurrently).
  uint32_t findNeighbour(uint32_t idx, uint32_t dim, LvlType lvl) const noexcept;

  /// @brief Returns the index of the key equal to the dense multi-index @p mi, or @ref NONE.
  uint32_t findDense(LvlMIView mi) const noexcept;

  /**
   * @brief Appends a key (must be absent).
   * @param key  Non-zero components by increasing dimension (no level 0).
   * @param hash Hash of @p key.
   * @return Index of the new key.
   */
  uint32_t insert(std::span<const SparseMIEntry> key, uint64_t hash);

  /// @brief Reserves memory for @p nKeys keys with @p nEntries components in total.
  void reserve(size_t nKeys, size_t nEntries);

  /// @brief Removes all keys.
  void clear() noexcept;

  /// @brief Returns the memory held (capacity) in bytes.
  size_t memoryBytes() const noexcept;

  /// @brief Returns the hash of @p probe (components with level 0 contribute nothing).
  static uint64_t hashOf(std::span<const SparseMIEntry> probe) noexcept;

  /// @brief Returns the hash of the dense multi-index @p mi.
  static uint64_t hashOf(LvlMIView mi) noexcept;

 private:
  /// @brief Returns the first key with hash @p hash for which @p matches(idx) holds, or NONE.
  template <typename Matches>
  uint32_t findIf(uint64_t hash, const Matches& matches) const noexcept;

  /// @brief Writes key @p idx into its slot of the table.
  void placeInTable(uint32_t idx) noexcept;

  /// @brief Rebuilds the table with @p capacity slots (a power of two).
  void rehash(size_t capacity);

  std::vector<uint64_t> hashes_;        ///< Per key: its hash.
  std::vector<uint32_t> offsets_;       ///< Per key: first entry in @ref entries_ (+ end).
  std::vector<SparseMIEntry> entries_;  ///< Components of all keys, key after key.
  std::vector<uint64_t> table_;         ///< Slots: fingerprint << 32 | key index, or empty.
  size_t mask_ = 0;                     ///< Number of slots - 1.
};

}  // namespace dim_adapt_ref
}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
