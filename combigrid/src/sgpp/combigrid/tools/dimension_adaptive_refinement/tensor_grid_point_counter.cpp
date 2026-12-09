// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <cassert>
#include <cstddef>
#include <limits>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/sparse_mi_entry.hpp>
#include <sgpp/combigrid/miscellaneous/sparse_grid_nodes/sparse_grid_nodes_handler.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/tensor_grid_point_counter.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace tools {
namespace dim_adapt_ref {

namespace {
constexpr size_t SATURATED = std::numeric_limits<size_t>::max();
}  // namespace

size_t saturatingMultiply(const size_t a, const size_t b) noexcept {
  if (a != 0 && b > SATURATED / a) return SATURATED;
  return a * b;
}

size_t saturatingAdd(const size_t a, const size_t b) noexcept {
  return (b > SATURATED - a) ? SATURATED : a + b;
}

TensorGridPointCounter::TensorGridPointCounter(const misc::SGNodesHandler& nodes)
    : counts_(nodes.nDim()) {
  for (size_t dim = 0; dim < nodes.nDim(); dim++) {
    for (LvlType lvl = 0; lvl <= nodes.maxLvl(dim); lvl++) {
      counts_[dim].push_back(nodes.nNodes(dim, lvl));
    }
    const size_t lvl0 = counts_[dim][0];
    lvl0ProductExact_ = lvl0ProductExact_ && lvl0 != 0 && lvl0Product_ <= SATURATED / lvl0;
    lvl0Product_ = saturatingMultiply(lvl0Product_, lvl0);
  }
}

/**
 * Fast path: the level-0 product divided by the level-0 counts of the non-zero components is the
 * exact product over the zero components; it is multiplied by the counts of the non-zero ones.
 */
size_t TensorGridPointCounter::count(
    const std::span<const misc::dim_adapt_ref::SparseMIEntry> key) const noexcept {
  if (lvl0ProductExact_) {
    size_t product = lvl0Product_;
    for (const auto& e : key) product /= counts_[e.dim][0];
    for (const auto& e : key) product = saturatingMultiply(product, counts_[e.dim][e.lvl]);
    return product;
  }
  size_t product = 1;
  size_t pos = 0;
  for (size_t dim = 0; dim < counts_.size(); dim++) {
    const bool nonZero = pos < key.size() && key[pos].dim == dim;
    product = saturatingMultiply(product, counts_[dim][nonZero ? key[pos].lvl : 0]);
    pos += nonZero;
  }
  return product;
}

}  // namespace dim_adapt_ref
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
