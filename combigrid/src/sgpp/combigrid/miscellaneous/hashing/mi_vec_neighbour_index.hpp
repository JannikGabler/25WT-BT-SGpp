// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file mi_vec_neighbour_index.hpp
 * @brief Read-only hash index over the multi-indices of a view that answers whether a neighbour
 * of one of them (one component changed) is among them.
 */
#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <sgpp/combigrid/miscellaneous/hashing/mi_hash.hpp>
#include <sgpp/combigrid/miscellaneous/hashing/mi_hash_index.hpp>
#include <sgpp/combigrid/multiindices/multiindex_vector_view.hpp>

namespace sgpp {
namespace combigrid {

namespace misc {

/**
 * @brief Membership of neighbours in a set of multi-indices given as a view (duplicates allowed),
 * for the read-only multi-index utilities (downwards closedness, Pareto maxima of closed sets).
 *
 * Builds the additive hashes (@c mi_hash) of all multi-indices once (O(n d)); a neighbour lookup
 * then costs one O(1) hash update and a table probe (see @c MIDownwardsClosure, which keeps such
 * an index for its own, owned set). The view must outlive the index. Const member functions may
 * be called concurrently. Header-only template: the multi-index utilities of @c MIVec use it
 * from its header.
 *
 * @tparam T Unsigned element type of the multi-indices.
 */
template <typename T>
class MIVecNeighbourIndex {
 public:
  /// @brief Hashes the multi-indices of @p mis.
  explicit MIVecNeighbourIndex(const MIVecView<T> mis) : mis_(mis) {
    index_.reserve(mis.nMI());
    for (size_t idx = 0; idx < mis.nMI(); idx++) index_.append(mi_hash::hashOf(mis[idx]));
  }

  /// @brief Returns whether multi-index @p idx of the view with component @p dim set to @p lvl
  /// is in the view. Compares a candidate with the base outside @p dim (two contiguous ranges).
  bool containsNeighbour(const size_t idx, const size_t dim, const T lvl) const noexcept {
    const size_t nDim = mis_.nDim();
    const T* const base = mis_.data() + idx * nDim;
    const uint64_t h = mi_hash::changedHash(index_.hash(idx), dim, base[dim], lvl);

    return index_.find(h, [&](const size_t j) {
      const T* const key = mis_.data() + j * nDim;
      return key[dim] == lvl && std::memcmp(key, base, dim * sizeof(T)) == 0 &&
             std::memcmp(key + dim + 1, base + dim + 1, (nDim - dim - 1) * sizeof(T)) == 0;
    }) != MIHashIndex::NOT_FOUND;
  }

 private:
  MIVecView<T> mis_;   ///< The set.
  MIHashIndex index_;  ///< Hashes and the lookup table of @ref mis_, by index.
};

}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
