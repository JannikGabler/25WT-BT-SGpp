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

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <iterator>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_context.hpp>
#include <sgpp/combigrid/miscellaneous/hashing/mi_hash_index.hpp>
#include <sgpp/combigrid/tools/multiindex/multiindex_utilities.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <utility>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace misc {
namespace dim_adapt_ref {

/**
 * @brief Insert-only map from level multi-indices to records of type @p T, keyed by the content
 * of the multi-index (the refinement engine numbers the multi-indices anew in every call).
 *
 * A record is one @p T, or a fixed number of them (the record width, e.g. one value per output of
 * a vector-valued function; set at construction): the records lie contiguously, key after key, and
 * a lookup returns a pointer to the first value of the record.
 *
 * Keys are stored densely with their additive hash (@c tools::mi::hashOf) in a @c MIHashIndex (the
 * keys of different calls and grids are not downwards closed together, so this is not a closure): a
 * lookup of a multi-index of a refinement call (@ref find(const DimAdaptRefContext&, size_t) const)
 * reuses the hash the call's closure stores and costs one table probe plus an O(d) comparison.
 * The dimensionality is fixed by the first insertion (until @ref clear). Pointers and references
 * to records are invalidated by @ref insert (the records may move). Const member functions may be
 * called concurrently; @ref insert and @ref clear need exclusive access (e.g. compute the records
 * of a batch in parallel into a buffer, insert them serially afterwards).
 *
 * @tparam T Record type (e.g. the tensor-grid quadrature value).
 */
template <typename T>
class MIRecordMap {
 public:
  /// @brief Creates an empty map with @p recordWidth values of @p T per key (at least 1).
  explicit MIRecordMap(const size_t recordWidth = 1) : width_(recordWidth) {
    assert(recordWidth > 0);  // TODO: Change to an exception?
  }

  /// @brief Returns the number of records (keys).
  size_t size() const noexcept { return records_.size() / width_; }

  /// @brief Returns the number of values of @p T per record.
  size_t recordWidth() const noexcept { return width_; }

  /// @brief Returns the record of multi-index @p idx of @p context, or @c nullptr.
  const T* find(const DimAdaptRefContext& context, const size_t idx) const noexcept {
    return recordOrNull(findKey(context.closure.getMI(idx), hashOf(context, idx)));
  }

  /// @brief Returns the record of multi-index @p idx of @p context, or @c nullptr.
  T* find(const DimAdaptRefContext& context, const size_t idx) noexcept {
    return recordOrNull(findKey(context.closure.getMI(idx), hashOf(context, idx)));
  }

  /// @brief Returns the record of the multi-index @p mi, or @c nullptr.
  const T* find(const std::span<const LvlType> mi) const noexcept {
    return recordOrNull(findKey(mi, tools::mi::hashOf(mi)));
  }

  /**
   * @brief Inserts or overwrites the record of multi-index @p idx of @p context (record width 1).
   * @return The stored record (valid until the next insertion).
   */
  T& insert(const DimAdaptRefContext& context, const size_t idx, T record) {
    assert(width_ == 1);
    return *insertKey(context.closure.getMI(idx), hashOf(context, idx), std::span(&record, 1));
  }

  /**
   * @brief Inserts or overwrites the record of multi-index @p idx of @p context: copies the
   * @ref recordWidth values of @p record.
   * @return The first value of the stored record (valid until the next insertion).
   */
  T* insert(const DimAdaptRefContext& context, const size_t idx, const std::span<const T> record) {
    return insertKey(context.closure.getMI(idx), hashOf(context, idx), record);
  }

  /// @brief Inserts or overwrites the record of the multi-index @p mi (record width 1).
  T& insert(const std::span<const LvlType> mi, T record) {
    assert(width_ == 1);
    return *insertKey(mi, tools::mi::hashOf(mi), std::span(&record, 1));
  }

  /// @brief Removes all records (the record width stays).
  void clear() noexcept {
    nDim_ = 0;
    keys_.clear();
    index_.clear();
    records_.clear();
  }

  /// @brief Returns the memory held in bytes (keys and the records' own size, not memory the
  /// records own).
  size_t memoryBytes() const noexcept {
    return keys_.capacity() * sizeof(LvlType) + index_.memoryBytes() +
           records_.capacity() * sizeof(T);
  }

 private:
  static uint64_t hashOf(const DimAdaptRefContext& context, const size_t idx) noexcept {
    return context.closure.hash(idx);
  }

  size_t findKey(const std::span<const LvlType> mi, const uint64_t hash) const noexcept {
    if (mi.size() != nDim_) return MIHashIndex::NOT_FOUND;
    return index_.find(hash, [&](const size_t pos) {
      return std::memcmp(keys_.data() + pos * nDim_, mi.data(), nDim_ * sizeof(LvlType)) == 0;
    });
  }

  /// Moves the values of @p record into the record of @p mi (@p U = const T: copies them).
  template <typename U>
  T* insertKey(const std::span<const LvlType> mi, const uint64_t hash, const std::span<U> record) {
    assert(record.size() == width_);
    const size_t pos = findKey(mi, hash);
    if (pos != MIHashIndex::NOT_FOUND) {
      std::move(record.begin(), record.end(), records_.begin() + pos * width_);
      return &records_[pos * width_];
    }
    if (records_.empty()) nDim_ = mi.size();
    assert(mi.size() == nDim_);
    keys_.insert(keys_.end(), mi.begin(), mi.end());
    index_.append(hash);
    records_.insert(records_.end(), std::make_move_iterator(record.begin()),
                    std::make_move_iterator(record.end()));
    return &records_[records_.size() - width_];
  }

  const T* recordOrNull(const size_t pos) const noexcept {
    return pos == MIHashIndex::NOT_FOUND ? nullptr : &records_[pos * width_];
  }
  T* recordOrNull(const size_t pos) noexcept {
    return pos == MIHashIndex::NOT_FOUND ? nullptr : &records_[pos * width_];
  }

  size_t width_;               ///< Values of T per record.
  size_t nDim_ = 0;            ///< Dimensionality of the keys (0 while empty).
  std::vector<LvlType> keys_;  ///< Keys, multi-index after multi-index (key i: record i).
  MIHashIndex index_;          ///< Hashes and the lookup table of the keys.
  std::vector<T> records_;     ///< The records, @ref width_ values each (key i: from i * width_).
};

}  // namespace dim_adapt_ref
}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
