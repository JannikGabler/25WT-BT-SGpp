// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file interp_gain_tools.hpp
 * @brief The hierarchical increments of the global interpolation at fixed points
 * (@c DimAdaptRefInterpGainIndicator): the points and the row loop over one tensor grid.
 */
#pragma once

#include <cstddef>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/functions/source_functions/source_function.hpp>
#include <sgpp/combigrid/functions/source_functions/vector_source_function.hpp>
#include <sgpp/combigrid/grids/tensor_grid_view.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/increment_weight_table.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/interp_gain_scratch.hpp>
#include <span>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace tools {
namespace dim_adapt_ref {

/// @brief Returns @p nPoints pseudo-random points, uniformly distributed on @f$[0,1)^d@f$: always
/// the same ones, bitwise, on every platform (SplitMix64 with a fixed seed).
std::vector<base::DataVector> uniformUnitPoints(size_t nPoints, size_t nDim);

/**
 * @brief Computes @f$\max_x |\Delta_{\vec{\ell}} f(x)|@f$ over the points x of @p table for the
 * multi-index of @p tg (increment: see @c misc::dim_adapt_ref::IncrementWeightTable). NaN if one
 * of the increments is NaN; 0 for a tensor grid without grid points.
 *
 * Evaluates @p sourceFunc once per grid point of @p tg, row by row as the quadrature does, and adds
 * the value times P weights: O(P) operations per grid point.
 *
 * @param sourceFunc Source function.
 * @param tg         Tensor grid with domain nodes.
 * @param table      The 1D weights; has all levels of @p tg.
 * @param scratch    Scratch of the calling thread.
 */
double maxIncrement(const SourceFunc& sourceFunc, TensorGridView tg,
                    const misc::dim_adapt_ref::IncrementWeightTable& table,
                    misc::dim_adapt_ref::InterpGainScratch& scratch);

/// @brief @ref maxIncrement for every output of a vector-valued function; writes the m values to
/// @p out.
void maxIncrements(const VectorSourceFunc& sourceFunc, TensorGridView tg,
                   const misc::dim_adapt_ref::IncrementWeightTable& table,
                   misc::dim_adapt_ref::InterpGainScratch& scratch, std::span<double> out);

}  // namespace dim_adapt_ref
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
