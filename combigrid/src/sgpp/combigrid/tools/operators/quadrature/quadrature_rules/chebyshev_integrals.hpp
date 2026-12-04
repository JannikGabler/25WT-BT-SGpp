// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file chebyshev_integrals.hpp
 * @brief Integrals of Chebyshev polynomials of the first kind, shared by the weight formulas of
 * the Chebyshev quadrature rules (Clenshaw-Curtis, Fejér's rules).
 */
#pragma once

#include <cstdint>

namespace sgpp {
namespace combigrid {
namespace tools {

namespace quadrature {

/**
 * @brief Returns @f$\int_{-1}^{1} T_k(t)\,dt@f$: @f$2 / (1 - k^2)@f$ for even @p k, else 0.
 * @param k Degree of the Chebyshev polynomial of the first kind.
 */
double chebyshevIntegral(uint64_t k);

/**
 * @brief Returns @f$1 / (4j^2 - 1) = -\tfrac12 \int_{-1}^{1} T_{2j}(t)\,dt@f$, the coefficient of
 * the cosine sums in the weights of Fejér's rules and of Clenshaw-Curtis.
 * @param j Index of the term (@c >= 1).
 */
double cosineSumCoefficient(uint64_t j);

}  // namespace quadrature
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
