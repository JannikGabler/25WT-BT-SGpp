// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file mi_hash.hpp
 * @brief Additive (Zobrist-style) hash of level multi-indices: the sum of one mixed term per
 * non-zero component, so that a neighbour's hash is O(1) from the hash of its multi-index.
 */
#pragma once

#include <cstddef>
#include <cstdint>

namespace sgpp {
namespace combigrid {

namespace misc {
namespace mi_hash {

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

}  // namespace mi_hash
}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
