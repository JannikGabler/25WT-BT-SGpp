// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <sgpp/combigrid/multiindices/mi_downwards_closure.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/active_queue.hpp>

namespace sgpp {
namespace combigrid {

namespace tools {
namespace dim_adapt_ref {

bool ActiveQueue::after(const Entry& a, const Entry& b) const noexcept {
  if (a.value != b.value) return a.value < b.value;
  return std::ranges::lexicographical_compare(closure_->getMI(b.idx), closure_->getMI(a.idx));
}

void ActiveQueue::push(const size_t idx, const double value) {
  heap_.push_back({value, idx});
  std::ranges::push_heap(heap_, [this](const Entry& a, const Entry& b) { return after(a, b); });
}

size_t ActiveQueue::pop() {
  assert(!heap_.empty());

  std::ranges::pop_heap(heap_, [this](const Entry& a, const Entry& b) { return after(a, b); });
  const size_t idx = heap_.back().idx;
  heap_.pop_back();
  return idx;
}

}  // namespace dim_adapt_ref
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
