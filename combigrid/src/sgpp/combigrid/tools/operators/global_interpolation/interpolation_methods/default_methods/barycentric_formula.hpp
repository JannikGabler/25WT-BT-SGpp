// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

// TODO: Move the functionality directly into the barycentric interpolation method (anonymous
// namespace)?

/**
 * @file barycentric_formula.hpp
 * @brief Helper for the barycentric Lagrange interpolation method.
 */
#pragma once

#include <span>
#include <vector>

namespace sgpp {
namespace combigrid {
namespace tools {

/**
 * @brief Computes the barycentric weights @f$w_i@f$ for a generic node set.
 *
 * The returned vector @f$w@f$ satisfies @f$w_i = 1 / \prod_{j\neq i} (x_i - x_j)@f$
 * (up to a common factor) and is the input to the barycentric formula of the
 * second kind.
 *
 * Costs @f$O(n^2)@f$; large node sets are computed in parallel (outside of parallel regions), with
 * the same result for every number of threads.
 *
 * @param nodes 1D node positions.
 * @return Newly allocated vector with the same length as @p nodes.
 */
std::vector<double> barycentricFormulaWeights(std::span<const double> nodes);

}  // namespace tools
}  // namespace combigrid
}  // namespace sgpp
