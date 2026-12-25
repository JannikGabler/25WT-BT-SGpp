// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file increment_weights.hpp
 * @brief The 1D weights of the hierarchical increments of the global interpolation at fixed points
 * (@c misc::dim_adapt_ref::IncrementWeightTable, which defines them).
 */
#pragma once

#include <cstddef>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/interpolation_method_base.hpp>
#include <span>

namespace sgpp {
namespace combigrid {

namespace tools {
namespace dim_adapt_ref {

/**
 * @brief Computes the increment weights of a level at the coordinates @p dim of the points; in
 * parallel for a level with many nodes.
 *
 * A node of the level below that is a node of the level (bitwise) reduces the weights of this node
 * by its own basis values: O(1) per node and point. Any other one contributes to all nodes of the
 * level (its function value is taken from the interpolant of the level): O(n).
 *
 * @param method              Interpolation method of the dimension.
 * @param nodes               Unit nodes of the level (n).
 * @param methodWeights       The weights of @p method for these nodes.
 * @param coarseNodes         Unit nodes of the level below (empty for level 0).
 * @param coarseMethodWeights The weights of @p method for them.
 * @param dim                 Dimension.
 * @param unitPoints          The P points in normalized @f$[0,1]^d@f$ coordinates.
 * @param out                 Output: P values per node, node after node (n P values).
 */
void incrementWeights(const InterpolationMethodBase& method, std::span<const double> nodes,
                      std::span<const double> methodWeights, std::span<const double> coarseNodes,
                      std::span<const double> coarseMethodWeights, size_t dim,
                      std::span<const base::DataVector> unitPoints, double* out);

}  // namespace dim_adapt_ref
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
