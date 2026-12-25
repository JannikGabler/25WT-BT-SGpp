// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file estimate_output_magnitudes.hpp
 * @brief Estimates the magnitude of every output of a vector-valued function, to judge its outputs
 * relative to their own size.
 */
#pragma once

#include <cstddef>
#include <sgpp/combigrid/constants.hpp>
#include <sgpp/combigrid/functions/source_functions/vector_source_function.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <vector>

namespace sgpp {
namespace combigrid {

/**
 * @brief Returns the largest absolute value of every output of @p sourceFunc at @p nPoints
 * pseudo-random points of @p domain (one value per output). Unlike the other operators it needs no
 * grid, only the domain.
 *
 * - Intended for @c relativeMaxNorm: a dimension-adaptive refinement then judges every output
 *   relative to its own size, without knowing the sizes in advance (example there).
 * - The points are always the same ones, so the result depends only on the function, the domain and
 *   @p nPoints, not on a grid or on earlier calls.
 * - It is an estimate from below: only the order of magnitude matters for a norm. With 64
 *   points it was 0.46 to 1 times the largest value at 200000 points for sums of Gaussians in 6 and
 *   30 dimensions (with 16 points down to 0.05 times for a narrow peak).
 * - An output that is 0 at all points has the magnitude 0. A value that is not finite makes the
 *   magnitude of its output infinite or NaN, which @c relativeMaxNorm rejects.
 *
 * Evaluates the function @p nPoints times, in parallel (concurrent calls as in the operators), and
 * calls @c VectorSourceFunc::finishOperatorCall once. An exception of the function is rethrown.
 *
 * @param sourceFunc Vector-valued function (a @c CachedVectorSourceFunc keeps the values).
 * @param domain     Domain, one interval per dimension (e.g. @c SGCoreAttributes::getDomain).
 * @param nPoints    Number of points (at least 1).
 * @return Per output the largest absolute value.
 * @throws std::invalid_argument if @p domain is empty or @p nPoints is 0.
 */
std::vector<double> estimateOutputMagnitudes(
    const VectorSourceFunc& sourceFunc, const HyperCubeArea& domain,
    size_t nPoints = constants::dim_adapt_ref::N_OUTPUT_MAGNITUDE_POINTS);

}  // namespace combigrid
}  // namespace sgpp
