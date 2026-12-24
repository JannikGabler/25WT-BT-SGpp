// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file complete_sparse_grid_generation.hpp
 * @brief Helpers that build the level multi-indices and the combination coefficients of a
 * complete combination-technique sparse grid.
 *
 * A complete combination-technique sparse grid in @f$d@f$ dimensions with level @f$L@f$ is the
 * downwards-closed set of the level multi-indices @f$\vec\ell@f$ with
 * @f$\|\vec\ell\|_1 \le L@f$. The combination coefficients are the standard
 * @f$c_{\vec\ell} = (-1)^{L - \|\vec\ell\|_1}\,\binom{d-1}{L - \|\vec\ell\|_1}@f$ (0 for
 * @f$\|\vec\ell\|_1 < L - d + 1@f$).
 */
#pragma once

#include <cstddef>
#include <sgpp/combigrid/type_defs.hpp>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace tools {

/**
 * @brief Generates the level multi-indices of the complete sparse grid of level @p maxLvl: every
 * @f$\vec\ell\in\mathbb{N}^d@f$ with @f$\|\vec\ell\|_1 \le \mathrm{maxLvl}@f$ (a
 * downwards-closed set).
 *
 * Order: first those with a non-zero combination coefficient
 * (@f$\|\vec\ell\|_1 \ge \mathrm{maxLvl} - (d - 1)@f$), then those with coefficient 0; each part
 * in sum-lex order (by increasing @f$\|\vec\ell\|_1@f$, then lexicographically). This is the
 * storage order of the sparse grids up to their largest tensor grids (no partitioning needed).
 *
 * Parallel above @c constants::sg_gen_instr::CSG_MIN_MI_FOR_CONCURRENCY multi-indices; the result
 * does not depend on the number of threads.
 *
 * @param maxLvl Largest @f$\ell_1@f$ norm of any included multi-index.
 * @param nDim   Spatial dimensionality (0: no multi-index).
 * @return The multi-indices.
 */
LvlMIVec genCompleteSGMIs(LvlType maxLvl, size_t nDim);

/**
 * @brief Generates the combination coefficients of the multi-indices of @ref genCompleteSGMIs
 * (same @p maxLvl and @p nDim; coefficient @c i belongs to multi-index @c i) in closed form.
 *
 * @param maxLvl Largest @f$\ell_1@f$ norm of any included multi-index.
 * @param nDim   Spatial dimensionality.
 * @return The coefficients.
 */
std::vector<CTCoeffType> genCompleteSGCoeffs(LvlType maxLvl, size_t nDim);

}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
