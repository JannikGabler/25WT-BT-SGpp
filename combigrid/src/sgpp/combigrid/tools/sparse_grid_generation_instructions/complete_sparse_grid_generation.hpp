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

/******************
Internal operations
******************/

/**
 * @brief Implementation details of the complete sparse-grid generator.
 *
 * The generator enumerates multi-indices grouped by their @f$\ell_1@f$
 * sum: for a fixed sum @c s, every multi-index of @f$\mathbb N^d@f$ with
 * that sum corresponds to a unique placement of @f$d-1@f$ "bars" among
 * @c s + d - 1 positions ("stars-and-bars"). The functions in this
 * sub-namespace implement that bijection together with bookkeeping for
 * efficient parallel enumeration.
 */
namespace complete_sg_gen {

/**
 * @brief Cumulative numbers of the multi-indices by @f$\ell_1@f$ norm in the range
 * @c [minSum, maxSum].
 *
 * Entry @c k of the returned vector is the number of multi-indices with an @f$\ell_1@f$ norm in
 * @c [minSum, minSum + k].
 *
 * @param minSum Smallest considered sum.
 * @param maxSum Largest considered sum.
 * @param nDim   Spatial dimensionality.
 */
std::vector<size_t> getMICnts(LvlType minSum, LvlType maxSum, size_t nDim);

/// @brief Returns the smallest @f$\ell_1@f$ norm with a non-zero coefficient in the complete sparse
/// grid of level @p maxLvl: @f$\max(0, \mathrm{maxLvl} - (d - 1))@f$ (@p nDim >= 1).
LvlType minNonZeroCoeffSum(LvlType maxLvl, size_t nDim);

/**
 * @brief Translates a stars-and-bars bar position into the corresponding
 * multi-index slot of @p miVec.
 *
 * @param miVec     Output multi-index vector.
 * @param miIdx     Slot in @p miVec to populate.
 * @param barPos    Bar positions (size @c nDim - 1).
 * @param maxBarPos Maximum permissible bar position (= sum + d - 1).
 */
void addBarPosAsMI(LvlMIVec& miVec, size_t miIdx, const std::vector<size_t>& barPos,
                   size_t maxBarPos);

/**
 * @brief Returns the index of the @f$\ell_1@f$-sum block to which the
 * @p miIdx -th multi-index belongs.
 *
 * @param miIdx Multi-index index.
 * @param nMIs  Cumulative-count helper (entry @c k gives the count up to and
 *              including sum @c minSum + k).
 */
size_t getSumIdxOfMIIdx(size_t miIdx, const std::vector<size_t>& nMIs);

/**
 * @brief Maximum bar position for the given @f$\ell_1@f$ norm.
 * @param sum  Component sum.
 * @param nDim Dimensionality.
 */
size_t getMaxBarPos(LvlType sum, size_t nDim);

/**
 * @brief Initial bar position vector (the lexicographically smallest
 * configuration) for dimension @p nDim.
 */
std::vector<size_t> initBarPos(size_t nDim);

/**
 * @brief Advances @p barPos to the next valid configuration in
 * lexicographic order.
 * @param barPos    In/out: bar positions.
 * @param maxBarPos Maximum permissible bar position.
 */
void incrementBarPos(std::vector<size_t>& barPos, size_t maxBarPos);

/**
 * @brief Reconstructs the bar positions for the @p miIdx -th multi-index.
 * @param miIdx     Target multi-index index.
 * @param nMIs      Cumulative-count helper.
 * @param sumIdx    Block index into @p nMIs.
 * @param maxBarPos Maximum bar position for this block.
 * @param nDim      Dimensionality.
 */
std::vector<size_t> getBarPosOfMIIdx(size_t miIdx, const std::vector<size_t>& nMIs, size_t sumIdx,
                                     size_t maxBarPos, size_t nDim);

/**
 * @brief Populates @p miVec with all multi-indices whose @f$\ell_1@f$ norm
 * lies in @c [minSum, maxSum].
 *
 * @param miVec  Output vector (sized appropriately by the caller).
 * @param offset Row of @p miVec of the first multi-index of the range.
 * @param minSum Smallest considered sum.
 * @param maxSum Largest considered sum.
 * @param nMIs   Cumulative counts from @ref getMICnts.
 */
void populateMIVec(LvlMIVec& miVec, size_t offset, LvlType minSum, LvlType maxSum,
                   const std::vector<size_t>& nMIs);

/// @brief Writes the multi-indices @p startIdx ... @p endIdx of the sum range (see
/// @ref populateMIVec) to the rows @p offset + @p startIdx, ... of @p miVec.
void populateMIVecSerial(LvlMIVec& miVec, size_t offset, size_t startIdx, size_t endIdx,
                         LvlType minSum, const std::vector<size_t>& nMIs);

/**
 * @brief Generates the closed-form coefficients of the complete sparse grid of level @p maxSum for
 * the multi-indices with an @f$\ell_1@f$ norm in @c [minSum, maxSum], in the order of
 * @ref populateMIVec.
 * @param minSum Smallest considered sum.
 * @param maxSum Largest considered sum (the level of the grid).
 * @param nDim   Spatial dimensionality.
 */
std::vector<CTCoeffType> genCoeffsOfSumRange(LvlType minSum, LvlType maxSum, size_t nDim);

/**
 * @brief Precomputes the binomials needed for complete SG combination coefficients.
 *
 * Returns a vector containing @f$\binom{d-1}{k}@f$ for the values of
 * @f$k@f$ that appear in the active sum range.
 *
 * @param minSum Smallest active sum.
 * @param maxSum Largest active sum.
 * @param nDim   Dimensionality.
 */
std::vector<CTCoeffType> getBinomialsForCTCoeffs(LvlType minSum, LvlType maxSum, size_t nDim);

}  // namespace complete_sg_gen
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
