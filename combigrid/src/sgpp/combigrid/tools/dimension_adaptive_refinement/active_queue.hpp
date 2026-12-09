// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file active_queue.hpp
 * @brief Priority queue of the refinable active multi-indices of a refinement call.
 */
#pragma once

#include <cstddef>
#include <cstdint>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/mi_set.hpp>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace tools {
namespace dim_adapt_ref {

/**
 * @brief Max-heap of multi-indices of an @c MISet by ranking value; equal values are ordered by
 * the multi-index (the lexicographically smaller one first, dimension 0 most significant), so the
 * order does not depend on the numbering.
 */
class ActiveQueue {
 public:
  /// @brief Constructs an empty queue over @p set (must outlive the queue).
  explicit ActiveQueue(const misc::dim_adapt_ref::MISet& set) noexcept : set_(&set) {}

  /// @brief Returns whether the queue is empty.
  bool empty() const noexcept { return heap_.empty(); }

  /// @brief Returns the number of queued multi-indices.
  size_t size() const noexcept { return heap_.size(); }

  /// @brief Returns the largest ranking value (queue not empty).
  double topValue() const noexcept { return heap_.front().value; }

  /// @brief Adds multi-index @p idx with ranking value @p value.
  void push(uint32_t idx, double value);

  /// @brief Removes the first multi-index and returns it (queue not empty).
  uint32_t pop();

 private:
  /// One queued multi-index.
  struct Entry {
    double value;  ///< Ranking value.
    uint32_t idx;  ///< Index in the set.
  };

  /// @brief Whether @p a comes after @p b (heap order).
  bool after(const Entry& a, const Entry& b) const noexcept;

  const misc::dim_adapt_ref::MISet* set_;  ///< The multi-indices (for the tie-break).
  std::vector<Entry> heap_;                ///< Binary heap (std::push_heap order).
};

}  // namespace dim_adapt_ref
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
