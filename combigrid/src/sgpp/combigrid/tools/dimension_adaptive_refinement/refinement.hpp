// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file refinement.hpp
 * @brief Entry point of the dimension-adaptive refinement engine, shared by the grid types.
 */
#pragma once

#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_criteria.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_indicator.hpp>
#include <sgpp/combigrid/grids/sparse_grid_base.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/refinement_result.hpp>

namespace sgpp {
namespace combigrid {

namespace tools {
namespace dim_adapt_ref {

/**
 * @brief Runs one refinement call on the tensor grids of @p grid without changing it: returns
 * the tensor grids of the refined grid (for its @c assignTensorGrids) and the statistics.
 *
 * Independent of the grid type: @p storesZeroCoeffs says whether the grid keeps its whole
 * downwards-closed set (a @c DeltasSparseGrid; the result then has every multi-index of the
 * refined set) or only the multi-indices with a non-zero coefficient (a @c SparseGrid; the
 * engine works on their closure, and the result has only the non-zero coefficients). The
 * multi-indices are in no particular order. Everything that can throw (criteria, engine,
 * indicator) runs here, before the grid is changed.
 *
 * @throws std::invalid_argument for inconsistent criteria or an empty grid; whatever the
 * indicator throws; @c std::runtime_error if it returns a negative or NaN value.
 */
RefinementResult refine(const SparseGridBase& grid, bool storesZeroCoeffs,
                        DimAdaptRefIndicator& indicator, const DimAdaptRefCriteria& criteria);

}  // namespace dim_adapt_ref
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
