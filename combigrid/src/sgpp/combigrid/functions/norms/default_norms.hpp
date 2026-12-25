// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file default_norms.hpp
 * @brief Built-in vector norms (@c VectorNorm): maximum, sum, euclidean, weighted maximum and
 * maximum relative to given magnitudes.
 */
#pragma once

#include <sgpp/combigrid/type_defs.hpp>
#include <vector>

namespace sgpp {
namespace combigrid {

/**
 * @name Built-in vector norms
 * @brief Factories of the built-in @c VectorNorm s (e.g. over the outputs of a vector-valued
 * function).
 *
 * For a vector of one value, each norm without weights or magnitudes returns the absolute value of
 * that value (bitwise unchanged for non-negative values; also 0, subnormal and infinite values), so
 * a non-negative scalar quantity gives the same result with each of them. A NaN value gives NaN;
 * no values give 0.
 *
 * In the dimension-adaptive refinement a custom norm must be deterministic and must not depend on
 * the call history (ranking values are compared across rounds and calls); it is called serially,
 * never per grid point (see @c DimAdaptRefCriteria::outputNorm).
 *
 * @code
 * gain.setOutputNorm(weightedMaxNorm({1.0, 1e3}));  // output 1 is 1000x smaller
 * criteria.outputNorm = sumNorm();
 * @endcode
 * @{
 */

/// @brief @f$\max_k |e_k|@f$ (L∞).
VectorNorm maxNorm();

/// @brief @f$\sum_k |e_k|@f$ (L1).
VectorNorm sumNorm();

/// @brief @f$\sqrt{\sum_k e_k^2}@f$ (L2) (scaled sum-of-squares algorithm to avoid overflow or
/// underflow)
VectorNorm euclideanNorm();

/**
 * @brief @f$\max_k w_k |e_k|@f$ over the entries with @f$w_k > 0@f$ (0 if there is none): scales
 * the entries, e.g. to compare outputs relative to their magnitudes, or selects one (unit vector).
 * @param weights One weight per entry: finite, non-negative.
 * @throws std::invalid_argument if @p weights is empty or has a negative or non-finite entry; the
 *         returned norm throws it if called with a number of values other than the number of
 *         weights.
 */
VectorNorm weightedMaxNorm(std::vector<double> weights);

/**
 * @brief @f$\max_k |e_k| / |s_k|@f$ with one magnitude @f$s_k@f$ per entry: compares the entries
 * relative to their own size, e.g. the outputs of a function that differ by orders of magnitude.
 *
 * In the dimension-adaptive refinement the default @c maxNorm gives small outputs only the absolute
 * accuracy of the largest one. For the same relative accuracy of all outputs, use this norm for the
 * ranking @b and for the tolerance:
 * @code
 * const VectorNorm norm = relativeMaxNorm(estimateOutputMagnitudes(f, genInstr.getDomain()));
 * gain.setOutputNorm(norm);
 * criteria.outputNorm = norm;
 * @endcode
 *
 * - Set only for the tolerance, the refinement keeps improving the largest output and needs many
 *   more evaluations; set only for the ranking, it may stop before the small outputs are accurate.
 * - @c DimAdaptRefCriteria::absTolerance then is a relative accuracy: @f$t@f$ stops the call when
 *   the error estimate of every output is at most @f$t |s_k|@f$ (quadrature: pass @f$t@f$ times the
 *   volume of the domain, @c SGCoreAttributes::getVolumeOfDomain). @c relTolerance is still
 *   relative to the first increment, i.e. stricter if the function is small at the grid points of
 *   the root multi-index.
 * - Magnitudes can be known values, @c estimateOutputMagnitudes, or the integrals after a first
 *   refinement call with a small budget on the same grid
 *   (@c DimAdaptRefQuadGainIndicator::getIntegral; not for outputs with an integral near 0).
 * - An entry with magnitude 0 (or one whose reciprocal overflows) is judged at the scale of the
 *   largest magnitude; if all are 0, the norm is @c maxNorm.
 *
 * @warning An output that consists of round-off only (e.g. values around 1e-17 instead of 0) has a
 * tiny magnitude: the refinement spends its budget on it and leaves the other outputs less accurate
 * than with @c maxNorm. Set its magnitude to 0.
 *
 * @param magnitudes One magnitude per entry: finite; the signs do not matter.
 * @throws std::invalid_argument if @p magnitudes is empty or has a non-finite entry; the returned
 *         norm throws it if called with another number of values.
 */
VectorNorm relativeMaxNorm(std::vector<double> magnitudes);

/// @}

}  // namespace combigrid
}  // namespace sgpp
