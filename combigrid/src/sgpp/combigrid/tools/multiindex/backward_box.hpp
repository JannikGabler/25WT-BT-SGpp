// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file backward_box.hpp
 * @brief The walk over the backward box of a multi-index of a downwards closure.
 */
#pragma once

#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <sgpp/combigrid/multiindices/mi_downwards_closure.hpp>
#include <sgpp/combigrid/tools/multiindex/multiindex_utilities.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <stdexcept>

namespace sgpp {
namespace combigrid {

namespace tools {
namespace mi {

/**
 * @brief Calls @p visit(j, sign) for the index j of every multi-index @f$\vec{\ell} - \vec{z}@f$,
 * @f$\vec{z} \in \{0,1\}^d@f$, @f$\vec{z} \le \vec{\ell}@f$, where @f$\vec{\ell}@f$ is multi-index
 * @p idx of @p closure and sign = @f$(-1)^{|\vec{z}|_1}@f$ (an @c int); first @p idx itself.
 *
 * The signs are those of the hierarchical increment and of the change of the combination
 * coefficients when @f$\vec{\ell}@f$ is inserted. Cost: one lookup per visited multi-index,
 * @f$2^{\mathrm{nnz}(\vec{\ell})}@f$ in total.
 *
 * Gray-code order: step g toggles bit countr_zero(g) of z. So one component changes per step (down
 * when its bit turns on, up when it turns off), the sign alternates, and every hash follows from
 * the previous one.
 *
 * @param closure The set.
 * @param idx     The multi-index.
 * @param probe   Scratch with one entry per dimension.
 * @param visit   Callable @c (size_t, int); must not change @p closure.
 * @throws std::length_error if the multi-index has more than 62 non-zero components (before the
 * first visit).
 */
template <typename Visit>
void forEachInBackwardBox(const MIDownwardsClosure& closure, const size_t idx,
                          const std::span<LvlType> probe, const Visit& visit) {
  const LvlMIView lvls = closure.getMI(idx);
  assert(probe.size() == lvls.size());

  std::array<size_t, 62> support;  // The dimensions with a non-zero level
  size_t nnz = 0;
  for (size_t dim = 0; dim < lvls.size(); dim++) {
    if (lvls[dim] == 0) continue;
    if (nnz == support.size()) throw std::length_error("Multi-index with too many components");
    support[nnz++] = dim;
  }

  std::ranges::copy(lvls, probe.begin());
  uint64_t hash = closure.hash(idx);
  int sign = 1;
  visit(idx, sign);

  const uint64_t nSteps = uint64_t{1} << nnz;
  for (uint64_t g = 1; g < nSteps; g++) {
    const auto bit = static_cast<size_t>(std::countr_zero(g));
    const bool turnedOn = (((g ^ (g >> 1)) >> bit) & 1) != 0;
    const size_t dim = support[bit];
    const LvlType newLvl = turnedOn ? probe[dim] - 1 : probe[dim] + 1;

    hash = changedHash(hash, dim, probe[dim], newLvl);
    probe[dim] = newLvl;
    sign = -sign;
    const size_t j = closure.find(probe, hash);
    assert(j != MIDownwardsClosure::NOT_FOUND);  // Downwards closed
    visit(j, sign);
  }
}

}  // namespace mi
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
