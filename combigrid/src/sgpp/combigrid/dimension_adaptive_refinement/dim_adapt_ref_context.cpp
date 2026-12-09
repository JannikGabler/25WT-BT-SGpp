// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <cstddef>
#include <cstdint>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_context.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/mi_set.hpp>
#include <sgpp/combigrid/type_defs.hpp>

namespace sgpp {
namespace combigrid {

namespace {

size_t toContextIdx(const uint32_t idx) noexcept {
  return idx == misc::dim_adapt_ref::MISet::NONE ? DimAdaptRefContext::NOT_FOUND : idx;
}

}  // namespace

size_t DimAdaptRefContext::find(const LvlMIView mi) const noexcept {
  return mi.size() == nDim() ? toContextIdx(set_.findDense(mi)) : NOT_FOUND;
}

size_t DimAdaptRefContext::backwardNeighbour(const size_t idx, const size_t dim) const noexcept {
  const LvlType lvl = getLevels(idx)[dim];
  if (lvl == 0) return NOT_FOUND;
  return toContextIdx(set_.findNeighbour(toIdx(idx), static_cast<uint32_t>(dim), lvl - 1));
}

size_t DimAdaptRefContext::forwardNeighbour(const size_t idx, const size_t dim) const noexcept {
  const LvlType lvl = getLevels(idx)[dim];
  return toContextIdx(set_.findNeighbour(toIdx(idx), static_cast<uint32_t>(dim), lvl + 1));
}

}  // namespace combigrid
}  // namespace sgpp
