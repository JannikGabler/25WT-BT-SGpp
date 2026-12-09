// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file mi_downwards_closure.hpp
 * @brief A growing downwards-closed set of level multi-indices with O(1)-hash lookups of
 * neighbours, the per-dimension maximum levels and its maximal multi-indices.
 */
#pragma once

#include <cstddef>
#include <cstdint>
#include <sgpp/combigrid/miscellaneous/hashing/mi_hash_index.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <vector>

namespace sgpp {
namespace combigrid {

/**
 * @brief A downwards-closed set of level multi-indices, numbered 0, 1, ... by insertion, stored
 * densely (the levels of multi-index @c i are @c nDim() consecutive entries).
 *
 * - The set grows only through @ref insert(std::span<const LvlType>, uint64_t), the one insertion
 * primitive
 *   (@c virtual: a derived class such as @c CTCoeffMIClosure updates its own data there), and
 *   its non-virtual wrappers; the multi-index must be absent and all its backward neighbours
 *   present (asserted), so the set stays downwards closed.
 * - Constructing from any multi-index set adds its downwards closure in one pass.
 * - Views (@ref operator[]) are valid until the next insertion. Const member functions may be
 * called concurrently; insertions need exclusive access.
 *
 * Lookups hash the multi-index additively (@c misc::mi_hash): the hash of a neighbour (one
 * component changed) is O(1) from the stored hash of its multi-index, so @ref findNeighbour costs
 * one table probe plus an O(d) comparison on a full hash match. Kept up to date on every insertion:
 * the maximum level per dimension (@ref maxLvl) and whether a multi-index is maximal (@ref
 * isMaximal: no forward neighbour in the set; an insertion visits the backward neighbours of the
 * new multi-index, which stop being maximal).
 */
class MIDownwardsClosure {
 public:
  /// Returned by the lookups if the multi-index is absent.
  static constexpr size_t NOT_FOUND = misc::MIHashIndex::NOT_FOUND;

  /// @brief Constructs an empty set of @p nDim -dimensional multi-indices.
  explicit MIDownwardsClosure(size_t nDim);

  /**
   * @brief Constructs the downwards closure of @p mis: its multi-indices first (indices
   * 0 ... @c mis.size() - 1, in the order of @p mis), then the missing backward neighbours, found
   * in one pass over the growing set.
   * @param mis Any multi-index set (no duplicates).
   */
  explicit MIDownwardsClosure(const LvlMIVec& mis);

  virtual ~MIDownwardsClosure() = default;
  MIDownwardsClosure(const MIDownwardsClosure&) = default;
  MIDownwardsClosure(MIDownwardsClosure&&) noexcept = default;
  MIDownwardsClosure& operator=(const MIDownwardsClosure&) = default;
  MIDownwardsClosure& operator=(MIDownwardsClosure&&) noexcept = default;

  /// @name Getters
  /// @{

  /// @brief Returns the dimensionality.
  size_t nDim() const noexcept { return nDim_; }

  /// @brief Returns the number of multi-indices.
  size_t size() const noexcept { return index_.size(); }

  /// @brief Returns multi-index @p idx (valid until the next insertion).
  LvlMIView operator[](const size_t idx) const noexcept {
    return LvlMIView(levels_.data() + idx * nDim_, nDim_);
  }

  /// @brief Returns the hash of multi-index @p idx (@c misc::mi_hash::hashOf).
  uint64_t hash(const size_t idx) const noexcept { return index_.hash(idx); }

  /// @brief Returns the maximum level of dimension @p dim over the set (0 if empty).
  LvlType maxLvl(const size_t dim) const noexcept { return maxLvl_[dim]; }

  /// @brief Returns whether multi-index @p idx is maximal (no forward neighbour in the set).
  bool isMaximal(const size_t idx) const noexcept { return maximal_[idx] != 0; }

  /// @brief Returns the memory held in bytes.
  virtual size_t memoryBytes() const noexcept;

  /// @}

  /// @name Lookups
  /// @{

  /// @brief Returns the index of @p mi with hash @p hash, or @ref NOT_FOUND.
  size_t find(std::span<const LvlType> mi, uint64_t hash) const noexcept;

  /// @brief Returns the index of @p mi, or @ref NOT_FOUND (O(d) hash).
  size_t find(std::span<const LvlType> mi) const noexcept;

  /// @brief Returns the index of multi-index @p idx with component @p dim set to @p lvl, or
  /// @ref NOT_FOUND (O(1) hash).
  size_t findNeighbour(size_t idx, size_t dim, LvlType lvl) const noexcept;

  /// @brief Returns the index of multi-index @p idx plus the unit vector of @p dim, or
  /// @ref NOT_FOUND.
  size_t forwardNeighbour(size_t idx, size_t dim) const noexcept;

  /// @brief Returns the index of multi-index @p idx minus the unit vector of @p dim, or
  /// @ref NOT_FOUND (also at level 0).
  size_t backwardNeighbour(size_t idx, size_t dim) const noexcept;

  /// @}

  /// @name Insertion
  /// @{

  /**
   * @brief Adds @p mi, which must be absent and whose backward neighbours must all be present:
   * the insertion primitive. Derived classes override it to update their own data (calling this
   * one first).
   * @param mi   The multi-index (not a view of this set: it would be present).
   * @param hash Its hash (@c misc::mi_hash::hashOf).
   * @return Its index (@ref size() - 1).
   */
  virtual size_t insert(std::span<const LvlType> mi, uint64_t hash);

  /// @brief Adds @p mi (see @ref insert(std::span<const LvlType>, uint64_t)).
  size_t insert(std::span<const LvlType> mi);

  /// @brief Adds multi-index @p idx with component @p dim set to @p lvl (e.g. a forward
  /// neighbour; see @ref insert(std::span<const LvlType>, uint64_t)). O(1) hash.
  size_t insertNeighbour(size_t idx, size_t dim, LvlType lvl);

  /// @brief Reserves memory for @p nMI multi-indices.
  void reserve(size_t nMI);

  /// @}

 private:
  /// @brief Stores @p mi without the closure bookkeeping; updates the per-dimension maxima.
  /// @return Its index.
  size_t append(std::span<const LvlType> mi, uint64_t hash);

  /// @brief Copies multi-index @p idx with component @p dim set to @p lvl into @ref neighbour_.
  std::span<const LvlType> neighbourOf(size_t idx, size_t dim, LvlType lvl);

  /// @brief Adds the missing backward neighbours of every multi-index (the set grows during the
  /// pass) and computes the maximal flags.
  void closeDownwards();

  size_t nDim_;                     ///< Dimensionality.
  std::vector<LvlType> levels_;     ///< Levels, multi-index after multi-index.
  misc::MIHashIndex index_;         ///< Hashes and the lookup table.
  std::vector<LvlType> maxLvl_;     ///< Per dimension: the maximum level.
  std::vector<uint8_t> maximal_;    ///< Per multi-index: 1 if maximal.
  std::vector<LvlType> neighbour_;  ///< Scratch: a neighbour being inserted.
};

}  // namespace combigrid
}  // namespace sgpp
