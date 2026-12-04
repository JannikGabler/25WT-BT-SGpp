// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file clenshaw_curtis_weights.hpp
 * @brief Weights of the Clenshaw-Curtis rule on [0, 1] (Waldvogel's method, by an FFT or the
 * direct cosine sums), shared by the Clenshaw-Curtis rule and Fejér's second rule.
 */
#pragma once

#include <span>

namespace sgpp {
namespace combigrid {

namespace tools {
namespace quadrature {

/**
 * @brief Writes the Clenshaw-Curtis weights on @f$[0,1]@f$ of the @c out.size() Chebyshev nodes
 * of the second kind with the boundary nodes, @f$x_k = \tfrac12(1 - \cos(k\pi/m))@f$,
 * @f$k = 0, \ldots, m = @f$ @c out.size() @f$- 1@f$, in increasing order of the nodes.
 *
 * By @ref genClenshawCurtisWeightsFFT if Eigen or Armadillo is enabled (SCons flags
 * @c USE_EIGEN / @c USE_ARMADILLO), else by @ref genClenshawCurtisWeightsNaive. One node (the
 * midpoint) has the weight 1; no node writes nothing. The weights are symmetric bitwise.
 *
 * @param out Output: the weights.
 */
void genClenshawCurtisWeights(std::span<double> out);

/**
 * @brief Clenshaw-Curtis weights (see @ref genClenshawCurtisWeights) by Waldvogel's method: one
 * real FFT of length @c out.size() @f$- 1@f$, @f$O(n \log n)@f$.
 *
 * If both Eigen and Armadillo are enabled, Eigen's FFT is used (measured 1.2-3.7x faster than
 * Armadillo's for these lengths).
 *
 * @param out Output: the weights (at least 2).
 * @throws base::dependency_exception if neither Eigen nor Armadillo is enabled.
 */
void genClenshawCurtisWeightsFFT(std::span<double> out);

/**
 * @brief Clenshaw-Curtis weights (see @ref genClenshawCurtisWeights) by the cosine sums of
 * Waldvogel's method evaluated directly, @f$O(n^2)@f$: the fallback without an FFT backend.
 *
 * @param out Output: the weights (at least 2).
 */
void genClenshawCurtisWeightsNaive(std::span<double> out);

}  // namespace quadrature
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
