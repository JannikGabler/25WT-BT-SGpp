// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file default_norms.hpp
 * @brief Built-in vector norms (@c VectorNorm): maximum, sum, euclidean and weighted maximum.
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
 * For a vector of one value, each returns the absolute value of that value (bitwise unchanged
 * for non-negative values; also 0, subnormal and infinite values), so a non-negative scalar
 * quantity gives the same result with every built-in norm. A NaN value gives NaN; no values
 * give 0.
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

/// @}

}  // namespace combigrid
}  // namespace sgpp
