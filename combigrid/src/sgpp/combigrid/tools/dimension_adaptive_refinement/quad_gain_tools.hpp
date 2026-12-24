// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file quad_gain_tools.hpp
 * @brief The hierarchical increments of the quadrature indicator of the dimension-adaptive
 * refinement (@c DimAdaptRefQuadGainIndicator): the alternating sum over the backward box of a
 * multi-index.
 */
#pragma once

#include <cstddef>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/quad_gain_scratch.hpp>
#include <sgpp/combigrid/multiindices/mi_downwards_closure.hpp>
#include <span>

namespace sgpp {
namespace combigrid {

namespace tools {
namespace dim_adapt_ref {

/**
 * @brief Computes the alternating sums @f$\sum_{\vec{z} \in \{0,1\}^d, \vec{\ell} - \vec{z}
 * \geq 0} (-1)^{|\vec{z}|_1} v_{\vec{\ell} - \vec{z}, k}@f$ over the backward box of multi-index
 * @p idx of @p closure for k < m = @p out.size(): the hierarchical increments
 * @f$\Delta_{\vec{\ell}}@f$ of m per-multi-index values (e.g. the tensor-grid quadrature of every
 * output; m = 1 for a scalar function).
 *
 * One walk over the box (@c tools::mi::forEachInBackwardBox) serves all outputs. Compensated
 * summation (@c tools::numerics::CompensatedSum, in the Gray-code order of the walk; each output
 * as if computed alone): the values are of similar size and the increment is small, a plain sum
 * would lose its leading digits. Cost: @f$2^{\mathrm{nnz}(\vec{\ell})}@f$ lookups.
 *
 * @param closure The set (contains the backward box of @p idx; its index is built).
 * @param idx     The multi-index.
 * @param values  Per multi-index of @p closure: its m values, multi-index after multi-index (those
 *                of the box must be set).
 * @param scratch Per-thread scratch (@c probe, @c sums with at least m entries).
 * @param out     Output: the m increments (m = @p out.size()).
 * @throws std::length_error if the multi-index has more than 62 non-zero components.
 */
void backwardBoxDifference(const MIDownwardsClosure& closure, size_t idx,
                           std::span<const double> values,
                           misc::dim_adapt_ref::QuadGainScratch& scratch, std::span<double> out);

}  // namespace dim_adapt_ref
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
