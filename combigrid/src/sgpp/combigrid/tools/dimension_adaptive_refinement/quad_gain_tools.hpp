// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file quad_gain_tools.hpp
 * @brief Kernels of the quadrature indicator of the dimension-adaptive refinement
 * (@c DimAdaptRefQuadGainIndicator): the quadrature on one tensor grid and the alternating sum over
 * the backward box of a multi-index.
 */
#pragma once

#include <cstddef>
#include <sgpp/combigrid/functions/source_functions/source_function.hpp>
#include <sgpp/combigrid/grids/tensor_grid_view.hpp>
#include <sgpp/combigrid/miscellaneous/data_scratches/weighted_sum_scratch.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/quad_gain_scratch.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/quad_weights_per_level.hpp>
#include <sgpp/combigrid/multiindices/mi_downwards_closure.hpp>
#include <span>

// TODO: Simplify / unify code with the regular quadrature operator code?
namespace sgpp {
namespace combigrid {

namespace tools {
namespace dim_adapt_ref {

/**
 * @brief Tensor-product quadrature on the tensor grid @p tg, as the quadrature operator on a
 * @c SparseGrid computes it per tensor grid (the same kernel, @c tools::weighted_sum::sumOverRows,
 * and the same 1D weights): on the unit hypercube, without the domain volume.
 *
 * @param sourceFunc Source function (evaluated at the domain nodes of @p tg).
 * @param tg         Tensor grid with domain nodes (at least one grid point).
 * @param weights    1D weights of the levels of @p tg.
 * @param scratch    Per-thread scratch of the row loop.
 */
double tensorGridQuadrature(const SourceFunc& sourceFunc, TensorGridView tg,
                            const misc::dim_adapt_ref::QuadWeightsPerLevel& weights,
                            misc::WeightedSumScratch& scratch);

/**
 * @brief Returns the alternating sum @f$\sum_{\vec{z} \in \{0,1\}^d, \vec{\ell} - \vec{z} \geq 0}
 * (-1)^{|\vec{z}|_1} v_{\vec{\ell} - \vec{z}}@f$ over the backward box of multi-index @p idx of
 * @p closure: the hierarchical increment @f$\Delta_{\vec{\ell}}@f$ of a per-multi-index value v
 * (e.g. the tensor-grid quadrature).
 *
 * Compensated summation (@c tools::numerics::CompensatedSum, in the Gray-code order of the walk):
 * the values are of similar size and the increment is small, a plain sum would lose its leading
 * digits. Cost: @f$2^{\mathrm{nnz}(\vec{\ell})}@f$ lookups.
 *
 * @param closure The set (contains the backward box of @p idx; its index is built).
 * @param idx     The multi-index.
 * @param values  Per multi-index of @p closure: its value (those of the box must be set).
 * @param scratch Per-thread scratch (@c probe, @c support).
 * @throws std::length_error if the multi-index has more than 62 non-zero components.
 */
double backwardBoxDifference(const MIDownwardsClosure& closure, size_t idx,
                             std::span<const double> values,
                             misc::dim_adapt_ref::QuadGainScratch& scratch);

}  // namespace dim_adapt_ref
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
