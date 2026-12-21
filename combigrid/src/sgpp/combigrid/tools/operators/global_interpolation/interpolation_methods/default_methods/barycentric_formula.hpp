// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file barycentric_formula.hpp
 * @brief The barycentric weights of any nodes.
 */
#pragma once

#include <span>

namespace sgpp {
namespace combigrid {

namespace tools {

/**
 * @brief Writes the barycentric weights @f$w_i = 1 / \prod_{j \ne i} (x_i - x_j)@f$ of @p nodes,
 * scaled to a maximum absolute value of 1, to @p out.
 *
 * Costs @f$O(n^2)@f$. The products are computed as sums of logarithms (no over- or underflow for
 * any number of nodes).
 *
 * @param nodes 1D nodes, pairwise different.
 * @param out   Output, the same size as @p nodes; must not overlap them.
 */
void genBarycentricWeights(std::span<const double> nodes, std::span<double> out);

}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
