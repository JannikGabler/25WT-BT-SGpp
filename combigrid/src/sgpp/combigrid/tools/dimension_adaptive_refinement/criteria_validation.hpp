// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file criteria_validation.hpp
 * @brief Checks and normalizes the criteria of a dimension-adaptive refinement call.
 */
#pragma once

#include <cstddef>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_criteria.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace tools {
namespace dim_adapt_ref {

/**
 * @brief Throws @c std::invalid_argument if @p criteria are inconsistent: negative or NaN
 * tolerances, @c bulkThreshold outside [0, 1], @c minTensorGrids > @c maxTensorGrids,
 * @c maxSeconds negative or NaN, @c maxLevel with neither 0, 1 nor @p nDim entries, a tolerance
 * without error contributions (@p nErrorContributions = 0), no criterion that bounds the call, or
 * an empty @c outputNorm; calls the @c outputNorm once on @p nErrorContributions zeros (if any), so
 * a norm for another number of outputs throws here (whatever it throws).
 */
void validateCriteria(const DimAdaptRefCriteria& criteria, size_t nDim, size_t nErrorContributions);

/// @brief Returns the maximum level per dimension (the largest @c LvlType where unlimited).
std::vector<LvlType> maxLevelPerDim(const DimAdaptRefCriteria& criteria, size_t nDim);

/// @brief Returns @c maxBulk, or 4 times the number of OpenMP threads if it is 0.
size_t effectiveMaxBulk(const DimAdaptRefCriteria& criteria);

}  // namespace dim_adapt_ref
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
