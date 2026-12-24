// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file uniform_index_nesting.hpp
 * @brief Nestedness of node sets that are images of uniform grids: a condition on the counts.
 */
#pragma once

#include <optional>
#include <sgpp/combigrid/type_defs.hpp>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace tools {
namespace uniform_index_nesting {

/**
 * @brief Whether the set of @p nInner inner nodes is a subset of the set of @p nInnerFiner ones,
 * for node families whose i-th inner node (i = 1, ..., n) is @f$g(i / (n + 1))@f$ with one strictly
 * monotone function g for all counts n (equidistant nodes: the identity; second-type Chebyshev
 * nodes: @f$(1 - \cos(\pi t)) / 2@f$).
 *
 * This is the case iff @f$n + 1@f$ divides @f$n_{\mathrm{finer}} + 1@f$.
 */
bool isNested(GPCntType nInner, GPCntType nInnerFiner);

/**
 * @brief The positions of the coarser set in the finer one for the node families of @ref isNested
 * (see @c NodeFamilyBase::positionsInFinerSet): @f$(i + 1) r - 1@f$ for the 0-based index i, with
 * @f$r = (n_{\mathrm{finer}} + 1) / (n + 1)@f$; empty if the sets are not nested.
 */
std::optional<std::vector<GPCntType>> positionsInFinerSet(GPCntType nInner, GPCntType nInnerFiner);

}  // namespace uniform_index_nesting
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
