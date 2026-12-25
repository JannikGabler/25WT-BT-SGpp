// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file interp_gain_scratch.hpp
 * @brief Per-thread scratch storage of the interpolation indicator of the dimension-adaptive
 * refinement, reused across multi-indices.
 */
#pragma once

#include <cstddef>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/miscellaneous/data_scratches/iterated_dimension.hpp>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace misc {
namespace dim_adapt_ref {

/**
 * @brief Workspace of @c tools::dim_adapt_ref::maxIncrements for one thread: the row loop over the
 * grid points of a tensor grid, as in @c misc::WeightedSumScratch, but with P weights per node (one
 * per point) instead of one. Its size does not depend on the number of grid points.
 */
struct InterpGainScratch {
  /**
   * @brief Allocates the buffers.
   * @param nDim     Dimensionality.
   * @param nPoints  Number of points P.
   * @param nOutputs Number of outputs m of the source function (1 for a scalar one).
   */
  InterpGainScratch(const size_t nDim, const size_t nPoints, const size_t nOutputs)
      : gp(nDim),
        iterDims(nDim),
        weightProducts((nDim + 1) * nPoints),
        values(nOutputs),
        rowSums(nOutputs * nPoints),
        increments(nOutputs * nPoints) {}

  /// Current grid point (domain coordinates).
  base::DataVector gp;
  /// Number of iterated dimensions (at least 1).
  size_t nIterDims = 0;
  /// The row dimension, then the other dimensions with more than one node.
  std::vector<IteratedDim> iterDims;
  /// Block j >= 1 (P values): the products of the weights of the current nodes of the iterated
  /// dimensions j, ..., nIterDims - 1 and of the dimensions with one node.
  std::vector<double> weightProducts;
  /// The m function values at the current grid point.
  std::vector<double> values;
  /// Per output P sums over the current row.
  std::vector<double> rowSums;
  /// Per output the P increments.
  std::vector<double> increments;
};

}  // namespace dim_adapt_ref
}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
