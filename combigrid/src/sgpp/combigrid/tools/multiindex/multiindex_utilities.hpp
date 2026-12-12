/**
 * @file multiindex_utilities.hpp
 * @brief Combinatorial utilities related to multi-index sets.
 */
#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <sgpp/combigrid/miscellaneous/hashing/mi_hash_index.hpp>
#include <sgpp/combigrid/tools/math/binomial.hpp>

namespace sgpp {
namespace combigrid {

namespace tools {
namespace mi {

/**
 * @brief Number of multi-indices @f$\vec\ell \in \mathbb{N}_0^d@f$ whose
 * components sum to @p sumOfComponents.
 *
 * Equals the well-known stars-and-bars count
 * @f$\binom{s + d - 1}{d - 1}@f$ where @f$s@f$ is the requested sum and
 * @f$d@f$ is @p nDim.
 *
 * @tparam T              Type of the per-component sum.
 * @param nDim            Dimensionality.
 * @param sumOfComponents Required component sum.
 * @return Number of multi-indices with that component sum.
 */
template <typename T>
size_t numberOfMIWithComponentSum(const size_t nDim, const T sumOfComponents) {
  return binomial(sumOfComponents + nDim - 1, nDim - 1);  // nDim = 0 should work fine
}

// TODO: Move functionality directly into MultiIndex as a member function? (better usability)

/**
 * @brief Returns the hash term of the component (@p dim, @p lvl): 0 for level 0, else a
 * well-mixed 64-bit value (splitmix64 finalizer of (dimension, level)).
 *
 * The hash of a multi-index is the sum (mod 2^64) of the terms of its components: zero
 * components contribute nothing, and changing one component changes the hash by the difference of
 * two terms (@ref changedHash). Inline: called for every neighbour lookup. Levels are taken as
 * 64-bit values (any unsigned level type gives the same hash; the header needs no type aliases).
 */
inline uint64_t componentHash(const size_t dim, const uint64_t lvl) noexcept {
  if (lvl == 0) return 0;
  uint64_t x = (static_cast<uint64_t>(dim) << 32) ^ lvl ^ 0x9e3779b97f4a7c15ULL;
  x ^= x >> 30;
  x *= 0xbf58476d1ce4e5b9ULL;
  x ^= x >> 27;
  x *= 0x94d049bb133111ebULL;
  x ^= x >> 31;
  return x;
}

/// @brief Returns the hash of a multi-index whose component @p dim changes from @p oldLvl to
/// @p newLvl, given its hash @p hash before the change.
inline uint64_t changedHash(const uint64_t hash, const size_t dim, const uint64_t oldLvl,
                            const uint64_t newLvl) noexcept {
  return hash - componentHash(dim, oldLvl) + componentHash(dim, newLvl);
}

/// @brief Returns the hash of the multi-index @p mi (O(d); any range with @c size() and
/// @c operator[] of unsigned levels, e.g. a @c std::span, @c std::vector or @c MIView).
template <typename MI>
uint64_t hashOf(const MI& mi) noexcept {
  uint64_t hash = 0;

  for (size_t dim = 0; dim < mi.size(); dim++) {
    hash += componentHash(dim, mi[dim]);
  }

  return hash;
}

/**
 * @brief Returns the index of the row of @p rows that equals row @p idx with component @p dim set
 * to @p lvl, or @c MIHashIndex::NOT_FOUND.
 *
 * The rows (@p nDim entries each) are hashed into @p index (entry @c i = row @c i, additive
 * @ref hashOf), so the neighbour's hash is an O(1) update of the stored hash of row @p idx; a
 * candidate is compared with the base row outside @p dim (two contiguous ranges). The one
 * neighbour lookup of @c MIDownwardsClosure and of the closedness check of multi-index lists.
 * Inline (template): the hot path of the closure's lookups and insertions.
 *
 * @tparam T Unsigned element type of the multi-indices.
 */
template <typename T>
size_t findNeighbourRow(const misc::MIHashIndex& index, const T* const rows, const size_t nDim,
                        const size_t idx, const size_t dim, const T lvl) noexcept {
  const T* const base = rows + idx * nDim;
  const uint64_t h = changedHash(index.hash(idx), dim, base[dim], lvl);

  return index.find(h, [&](const size_t j) {
    const T* const key = rows + j * nDim;
    return key[dim] == lvl && std::memcmp(key, base, dim * sizeof(T)) == 0 &&
           std::memcmp(key + dim + 1, base + dim + 1, (nDim - dim - 1) * sizeof(T)) == 0;
  });
}

}  // namespace mi
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
