// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file mi_record_map.hpp
 * @brief Map from level multi-indices (by content) to per-multi-index records, for the data an
 * indicator of the dimension-adaptive refinement keeps across refinement calls.
 */
#pragma once

#include <cstddef>
#include <cstdint>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/mi_key_index.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/mi_set.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <utility>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace misc {
namespace dim_adapt_ref {

/**
 * @brief Insert-only map from level multi-indices to records of type @p T, keyed by the content
 * of the multi-index (the refinement engine renumbers the multi-indices in every call).
 *
 * Uses the sparse keys and the additive hash of the engine's set (@c MISet): a lookup of a
 * multi-index of the engine's set (@ref find(const MISet&, uint32_t) const) reuses its stored hash
 * and costs O(nnz). Pointers and references to records are invalidated by @ref insert (the
 * records may move). Const member functions may be
 * called concurrently; @ref insert and @ref clear need exclusive access (e.g. compute the records
 * of a batch in parallel into a buffer, insert them serially afterwards).
 *
 * @tparam T Record type (e.g. the tensor-grid quadrature value per output).
 */
template <typename T>
class MIRecordMap {
 public:
  /// @brief Returns the number of records.
  size_t size() const noexcept { return records_.size(); }

  /// @brief Returns the record of multi-index @p idx of @p set, or @c nullptr.
  const T* find(const MISet& set, const uint32_t idx) const noexcept {
    return recordOrNull(keys_.find(set.entries(idx), set.hash(idx)));
  }

  /// @brief Returns the record of multi-index @p idx of @p set, or @c nullptr.
  T* find(const MISet& set, const uint32_t idx) noexcept {
    return recordOrNull(keys_.find(set.entries(idx), set.hash(idx)));
  }

  /// @brief Returns the record of the dense multi-index @p mi, or @c nullptr.
  const T* find(const LvlMIView mi) const noexcept { return recordOrNull(keys_.findDense(mi)); }

  /**
   * @brief Inserts or overwrites the record of multi-index @p idx of @p set.
   * @return The stored record (valid until the next insertion).
   */
  T& insert(const MISet& set, const uint32_t idx, T record) {
    const uint32_t pos = keys_.find(set.entries(idx), set.hash(idx));
    if (pos != MIKeyIndex::NONE) return records_[pos] = std::move(record);
    keys_.insert(set.entries(idx), set.hash(idx));
    records_.push_back(std::move(record));
    return records_.back();
  }

  /// @brief Removes all records.
  void clear() noexcept {
    keys_.clear();
    records_.clear();
  }

  /// @brief Returns the memory held in bytes (keys and the records' own size, not memory the
  /// records own).
  size_t memoryBytes() const noexcept {
    return keys_.memoryBytes() + records_.capacity() * sizeof(T);
  }

 private:
  const T* recordOrNull(const uint32_t pos) const noexcept {
    return pos == MIKeyIndex::NONE ? nullptr : &records_[pos];
  }
  T* recordOrNull(const uint32_t pos) noexcept {
    return pos == MIKeyIndex::NONE ? nullptr : &records_[pos];
  }

  MIKeyIndex keys_;         ///< Keys of the records (key i: record i).
  std::vector<T> records_;  ///< The records.
};

}  // namespace dim_adapt_ref
}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
