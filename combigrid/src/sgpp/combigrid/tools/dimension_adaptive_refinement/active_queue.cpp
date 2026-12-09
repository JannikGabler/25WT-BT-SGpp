// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/mi_set.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/sparse_mi_entry.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/active_queue.hpp>
#include <span>

namespace sgpp {
namespace combigrid {

namespace tools {
namespace dim_adapt_ref {

namespace {

using misc::dim_adapt_ref::SparseMIEntry;

/**
 * Lexicographic order of two sparse keys (dimension 0 most significant): at the first dimension
 * where they differ, a key without an entry there has level 0 there.
 */
bool lexLess(const std::span<const SparseMIEntry> a, const std::span<const SparseMIEntry> b) {
  size_t i = 0;
  for (; i < a.size() && i < b.size(); i++) {
    if (a[i].dim != b[i].dim) return a[i].dim > b[i].dim;  // b is non-zero at the smaller dim
    if (a[i].lvl != b[i].lvl) return a[i].lvl < b[i].lvl;
  }
  return i == a.size() && i < b.size();
}

}  // namespace

bool ActiveQueue::after(const Entry& a, const Entry& b) const noexcept {
  if (a.value != b.value) return a.value < b.value;
  return lexLess(set_->entries(b.idx), set_->entries(a.idx));
}

void ActiveQueue::push(const uint32_t idx, const double value) {
  heap_.push_back({value, idx});
  std::ranges::push_heap(heap_, [this](const Entry& a, const Entry& b) { return after(a, b); });
}

uint32_t ActiveQueue::pop() {
  assert(!heap_.empty());
  std::ranges::pop_heap(heap_, [this](const Entry& a, const Entry& b) { return after(a, b); });
  const uint32_t idx = heap_.back().idx;
  heap_.pop_back();
  return idx;
}

}  // namespace dim_adapt_ref
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
