// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file mi_set.hpp
 * @brief Growing downwards-closed multi-index set with incrementally updated combination
 * coefficients: the set of the dimension-adaptive refinement engine.
 */
#pragma once

#include <cstddef>
#include <cstdint>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/mi_key_index.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/sparse_mi_entry.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace misc {
namespace dim_adapt_ref {

/**
 * @brief Level multi-indices (numbered by insertion) in sparse and dense form with their
 * combination-technique coefficients, updated incrementally as multi-indices are added.
 *
 * Adding a multi-index @f$\vec{\ell}@f$ whose backward neighbours are all in the set (@ref insert)
 * keeps the set downwards closed and changes the coefficients of its backward box:
 * @f$c_{\vec{\ell}-\vec{z}} \mathrel{+}= (-1)^{|\vec{z}|_1}@f$ for @f$\vec{z} \in \{0,1\}^d@f$,
 * @f$\vec{z} \le \mathrm{supp}(\vec{\ell})@f$ (@f$2^{\mathrm{nnz}(\vec{\ell})}@f$ entries, visited
 * in Gray-code order: one component changes per step, so every hash is O(1) from the previous one).
 * The coefficients then equal @c tools::computeCTCoeffs of the set.
 *
 * Lookups as @c MIKeyIndex (sparse keys, additive hash). The dense levels (@ref levels) are kept
 * for tensor-grid views and the result. Const member functions may be called concurrently.
 */
class MISet {
 public:
  /// Returned by the lookups if the multi-index is absent.
  static constexpr uint32_t NONE = MIKeyIndex::NONE;

  /// @brief Constructs an empty set of @p nDim -dimensional multi-indices.
  explicit MISet(size_t nDim);

  /// @name Getters
  /// @{

  /// @brief Returns the dimensionality.
  size_t nDim() const noexcept { return nDim_; }

  /// @brief Returns the number of multi-indices.
  size_t size() const noexcept { return coefficients_.size(); }

  /// @brief Returns the sparse keys and their hashes.
  const MIKeyIndex& keys() const noexcept { return keys_; }

  /// @brief Returns the non-zero components of multi-index @p idx (by increasing dimension).
  std::span<const SparseMIEntry> entries(const uint32_t idx) const noexcept {
    return keys_.entries(idx);
  }

  /// @brief Returns the hash of multi-index @p idx.
  uint64_t hash(const uint32_t idx) const noexcept { return keys_.hash(idx); }

  /// @brief Returns multi-index @p idx in dense form (valid until the next insertion).
  LvlMIView levels(const uint32_t idx) const noexcept {
    return LvlMIView(levels_.data() + static_cast<size_t>(idx) * nDim_, nDim_);
  }

  /// @brief Returns the combination coefficient of multi-index @p idx.
  CTCoeffType coefficient(const uint32_t idx) const noexcept { return coefficients_[idx]; }

  /// @brief Returns all coefficients (by index).
  std::span<const CTCoeffType> coefficients() const noexcept { return coefficients_; }

  /// @brief Returns the maximum level of dimension @p dim over the set (0 if empty).
  LvlType maxLvl(const size_t dim) const noexcept { return maxLvl_[dim]; }

  /// @brief Returns the memory held in bytes.
  size_t memoryBytes() const noexcept;

  /// @}

  /// @name Lookups (see @c MIKeyIndex)
  /// @{

  /// @brief Returns the index of the multi-index @p probe (components of level 0 skipped) with
  /// hash @p hash, or @ref NONE.
  uint32_t find(std::span<const SparseMIEntry> probe, uint64_t hash) const noexcept {
    return keys_.find(probe, hash);
  }

  /// @brief Returns the index of multi-index @p idx with component @p dim set to @p lvl, or
  /// @ref NONE.
  uint32_t findNeighbour(uint32_t idx, uint32_t dim, LvlType lvl) const noexcept {
    return keys_.findNeighbour(idx, dim, lvl);
  }

  /// @brief Returns the index of the dense multi-index @p mi, or @ref NONE.
  uint32_t findDense(LvlMIView mi) const noexcept { return keys_.findDense(mi); }

  /// @}

  /// @name Insertion
  /// @{

  /**
   * @brief Appends a multi-index with a given coefficient; other coefficients are unchanged
   * (for rebuilding a set whose coefficients are known).
   * @param key         Non-zero components by increasing dimension (must be absent).
   * @param hash        Hash of @p key.
   * @param coefficient Its coefficient.
   * @return Its index.
   */
  uint32_t insertWithCoefficient(std::span<const SparseMIEntry> key, uint64_t hash,
                                 CTCoeffType coefficient);

  /**
   * @brief Adds a multi-index whose backward neighbours are all in the set and updates the
   * coefficients of its backward box (see the class documentation).
   * @param key  Non-zero components by increasing dimension (must be absent).
   * @param hash Hash of @p key.
   * @return Its index.
   */
  uint32_t insert(std::span<const SparseMIEntry> key, uint64_t hash);

  /// @brief Reserves memory for @p nMI multi-indices with @p nEntries non-zero components.
  void reserve(size_t nMI, size_t nEntries);

  /// @}

 private:
  /// @brief Adds @f$(-1)^{|\vec{z}|_1}@f$ to the coefficients of the backward box of @p idx
  /// without @p idx itself.
  void addToBackwardBox(uint32_t idx);

  size_t nDim_;                            ///< Dimensionality.
  MIKeyIndex keys_;                        ///< Sparse keys and hashes.
  std::vector<LvlType> levels_;            ///< Dense levels, multi-index after multi-index.
  std::vector<CTCoeffType> coefficients_;  ///< Per multi-index: its coefficient.
  std::vector<LvlType> maxLvl_;            ///< Per dimension: the maximum level.
  std::vector<SparseMIEntry> probe_;       ///< Scratch of @ref addToBackwardBox.
};

}  // namespace dim_adapt_ref
}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
