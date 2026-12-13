// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file mi_downwards_closure.hpp
 * @brief A growing downwards-closed set of level multi-indices with O(1)-hash lookups of
 * neighbours, the per-dimension maximum levels, the level sums and its maximal multi-indices.
 */
#pragma once

#include <cstddef>
#include <cstdint>
#include <sgpp/combigrid/miscellaneous/concurrency/copyable_once_flag.hpp>
#include <sgpp/combigrid/miscellaneous/hashing/mi_hash_index.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <vector>

namespace sgpp {
namespace combigrid {

/**
 * @brief A downwards-closed set of level multi-indices, numbered 0, 1, ... (by insertion, until
 * @ref permute renumbers them), stored densely (@ref getMIs): the module's type for every
 * question about a multi-index *set* (closure, closedness, lookups, maxima, maximal elements);
 * @c MIVec is the plain container of multi-index lists.
 *
 * - The set grows only through @ref insert(std::span<const LvlType>, uint64_t), the one insertion
 *   primitive (@c virtual: a derived class such as @c CTCoeffMIClosure updates its own data
 *   there), and its non-virtual wrappers; the multi-index must be absent and all its backward
 *   neighbours present (asserted), so the set stays downwards closed. @ref permute (also
 *   @c virtual) reorders it.
 * - Constructing from any multi-index list adds its downwards closure in one pass; a list that is
 *   closed already is taken over as it is (<tt>assumeDownwardsClosed</tt>, no lookups). Whether a
 *   list is closed: @c MIVecView::isDownwardsClosed (a closure always is).
 * - Views (@ref getMI, @ref operator[], @ref getMIs, @ref getLvlSums, @ref maxLvls,
 *   @ref getMaximalFlags) are valid until the next insertion or permutation. Const member functions
 * may be called concurrently; insertions and permutations need exclusive access.
 *
 * Kept up to date on every insertion: the maximum level per dimension (@ref maxLvl), the level sum
 * @f$|\vec{\ell}|_1@f$ of every multi-index (@ref getLvlSum) and whether a multi-index is maximal
 * (@ref isMaximal: no forward neighbour in the set, i.e. a Pareto maximum; an insertion visits the
 * backward neighbours of the new multi-index, which stop being maximal). Lookups hash the
 * multi-index additively (@c tools::mi::hashOf): the hash of a neighbour (one component changed) is
 * O(1) from the stored hash of its multi-index, so @ref findNeighbour costs one table probe plus an
 * O(d) comparison on a full hash match.
 *
 * <b>Lazy index.</b> The hashes, the lookup table and the maximal flags (the "index") of a set
 * taken over as closed are built at their first use (lookup, @ref hash, @ref isMaximal,
 * insertion): O(n d) hashing plus O(nnz) lookups per multi-index, once; thread-safe (concurrent
 * first lookups wait for one build). A set that is never searched (e.g. the tensor grids of a
 * sparse grid that is never refined) never pays for it. @ref permute keeps a built index (remaps
 * it, no rehash). Copies take the index as it is; copying must not run concurrently with a first
 * lookup on the source.
 *
 * @code
 * const MIDownwardsClosure closure(LvlMIVec{{2, 0}, {0, 1}});  // (2,0) (0,1) (1,0) (0,0)
 * closure.isMaximal(closure.find(LvlMI{2, 0}));                 // true
 * closure.getMIs().isDownwardsClosed();                       // true (always)
 * @endcode
 */
class MIDownwardsClosure {
 public:
  /// Returned by the lookups if the multi-index is absent.
  static constexpr size_t NOT_FOUND = misc::MIHashIndex::NOT_FOUND;

  /// @brief Constructs an empty set of @p nDim -dimensional multi-indices.
  explicit MIDownwardsClosure(size_t nDim);

  /**
   * @brief Constructs the downwards closure of @p mis: its distinct multi-indices first (in the
   * order of their first occurrence in @p mis), then the missing backward neighbours.
   *
   * The storage of @p mis becomes the storage of the set (pass an rvalue to avoid a copy).
   * - @p assumeDownwardsClosed @c false: duplicates are dropped, then the missing backward
   *   neighbours are found in one pass over the growing set (O(n d) hashing + O(nnz) lookups per
   *   multi-index; the index is built here).
   * - @p assumeDownwardsClosed @c true: @p mis must be downwards closed already (checked by an
   *   assertion) and is taken over as it is: O(n d) for the per-dimension maxima and the level
   *   sums, the index is built at its first use (see <b>Lazy index</b>). For sets that are closed
   *   by construction, such as the multi-indices of a complete sparse grid.
   *
   * @param mis                   Any multi-index list (without duplicates if
   *                              @p assumeDownwardsClosed).
   * @param assumeDownwardsClosed Whether @p mis is downwards closed already.
   */
  explicit MIDownwardsClosure(LvlMIVec mis, bool assumeDownwardsClosed = false);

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
  size_t size() const noexcept { return levels_.size(); }

  /// @brief Returns multi-index @p idx (valid until the next insertion or permutation).
  LvlMIView getMI(const size_t idx) const noexcept {
    return LvlMIView(levels_.data() + idx * nDim_, nDim_);
  }

  /// @brief Returns multi-index @p idx, as @ref getMI (the element of this set; a
  /// @c CTCoeffMIClosure returns the multi-index with its coefficient).
  LvlMIView operator[](const size_t idx) const noexcept { return getMI(idx); }

  /// @brief Returns all multi-indices, by index (valid until the next insertion or permutation).
  LvlMIVecView getMIs() const noexcept { return levels_.getView(); }

  /// @brief Returns @f$|\vec{\ell}|_1@f$ of multi-index @p idx.
  LvlType getLvlSum(const size_t idx) const noexcept { return lvlSums_[idx]; }

  /// @brief Returns @f$|\vec{\ell}|_1@f$ of every multi-index, by index (valid until the next
  /// insertion or permutation).
  std::span<const LvlType> getLvlSums() const noexcept { return lvlSums_; }

  /// @brief Returns the hash of multi-index @p idx (@c tools::mi::hashOf).
  uint64_t hash(const size_t idx) const {
    ensureIndexed();
    return index_.hash(idx);
  }

  /// @brief Returns the maximum level of dimension @p dim over the set (0 if empty).
  LvlType maxLvl(const size_t dim) const noexcept { return maxLvl_[dim]; }

  /// @brief Returns the maximum level of every dimension over the set (0 if empty).
  std::span<const LvlType> maxLvls() const noexcept { return maxLvl_; }

  /// @brief Returns whether multi-index @p idx is maximal (no forward neighbour in the set).
  bool isMaximal(const size_t idx) const {
    ensureIndexed();
    return maximal_[idx] != 0;
  }

  /// @brief Returns per multi-index 1 if it is maximal, else 0, by index (valid until the next
  /// insertion or permutation).
  std::span<const uint8_t> getMaximalFlags() const {
    ensureIndexed();
    return maximal_;
  }

  /// @brief Returns the memory held in bytes.
  virtual size_t memoryBytes() const noexcept;

  /// @brief Builds the lookup index unless it is built (see <b>Lazy index</b>), e.g. before a
  /// parallel region whose lookups must not throw.
  void ensureIndexed() const {
    if (!indexed_.isSet()) indexed_.callOnce([this]() { buildIndex(); });
  }

  /// @}

  /// @name Lookups
  /// @{

  /// @brief Returns the index of @p mi with hash @p hash, or @ref NOT_FOUND.
  size_t find(std::span<const LvlType> mi, uint64_t hash) const;

  /// @brief Returns the index of @p mi, or @ref NOT_FOUND (O(d) hash).
  size_t find(std::span<const LvlType> mi) const;

  /// @brief Returns the index of multi-index @p idx with component @p dim set to @p lvl, or
  /// @ref NOT_FOUND (O(1) hash).
  size_t findNeighbour(size_t idx, size_t dim, LvlType lvl) const;

  /// @brief Returns the index of multi-index @p idx plus the unit vector of @p dim, or
  /// @ref NOT_FOUND.
  size_t forwardNeighbour(size_t idx, size_t dim) const;

  /// @brief Returns the index of multi-index @p idx minus the unit vector of @p dim, or
  /// @ref NOT_FOUND (also at level 0).
  size_t backwardNeighbour(size_t idx, size_t dim) const;

  /// @}

  /// @name Insertion and order
  /// @{

  /**
   * @brief Adds @p mi, which must be absent and whose backward neighbours must all be present:
   * the insertion primitive. Derived classes override it to update their own data (calling this
   * one first).
   * @param mi   The multi-index (not a view of this set: it would be present).
   * @param hash Its hash (@c tools::mi::hashOf).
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

  /**
   * @brief Renumbers the multi-indices: multi-index @c i becomes the old multi-index
   * @c order[i]. The permutation primitive: derived classes override it to reorder their own
   * per-multi-index data (calling this one first). A built index is remapped (no rehash).
   * @param order A permutation of @c 0 ... @ref size() - 1 (new index -> old index).
   */
  virtual void permute(std::span<const size_t> order);

  /// @}

  /// @name Comparison
  /// @{

  /**
   * @brief Equality of the sequences: the same multi-indices with the same indices.
   *
   * Two closures of the same set compare equal if they are in the same order, e.g. a canonical
   * order such as that of the sparse grids (@ref sameSet ignores the order). O(n d).
   */
  bool operator==(const MIDownwardsClosure& other) const noexcept;

  /// @brief Returns whether @p other holds the same multi-indices, in any order (one lookup per
  /// multi-index; builds the index of @p other if needed).
  bool sameSet(const MIDownwardsClosure& other) const;

  /// @}

 private:
  /// @brief Builds the hashes, the lookup table and the maximal flags of all multi-indices.
  void buildIndex() const;

  /// @brief @ref find without @ref ensureIndexed.
  size_t lookup(std::span<const LvlType> mi, uint64_t hash) const noexcept;

  /// @brief @ref findNeighbour without @ref ensureIndexed.
  size_t lookupNeighbour(size_t idx, size_t dim, LvlType lvl) const noexcept;

  /// @brief Stores @p mi and its hash (no maxima, level sum or maximal flag). @return Its index.
  size_t appendRow(std::span<const LvlType> mi, uint64_t hash);

  /// @brief Copies multi-index @p idx with component @p dim set to @p lvl into @ref neighbour_.
  std::span<const LvlType> neighbourOf(size_t idx, size_t dim, LvlType lvl);

  /// @brief Hashes the multi-indices of @ref levels_ into the (empty) index, dropping duplicates
  /// (the first occurrence stays).
  void hashAllDroppingDuplicates();

  /// @brief Adds the missing backward neighbours of every multi-index (the set grows during the
  /// pass) and computes the maximal flags.
  void closeDownwards();

  /// @brief Computes the per-dimension maxima and the level sums of all multi-indices.
  void computeMaxLvlsAndLvlSums();

  size_t nDim_;                             ///< Dimensionality.
  LvlMIVec levels_;                         ///< The multi-indices, by index.
  std::vector<LvlType> lvlSums_;            ///< Per multi-index: its level sum.
  std::vector<LvlType> maxLvl_;             ///< Per dimension: the maximum level.
  std::vector<LvlType> neighbour_;          ///< Scratch: a neighbour being inserted.
  mutable misc::MIHashIndex index_;         ///< Hashes and the lookup table (lazy).
  mutable std::vector<uint8_t> maximal_;    ///< Per multi-index: 1 if maximal (lazy).
  mutable misc::CopyableOnceFlag indexed_;  ///< Whether the index (two members above) is built.
};

}  // namespace combigrid
}  // namespace sgpp
