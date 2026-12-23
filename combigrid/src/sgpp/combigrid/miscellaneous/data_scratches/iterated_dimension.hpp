// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file iterated_dimension.hpp
 * @brief Defines @c IteratedDim, one iterated dimension of the row loop over a tensor grid (see
 * @c misc::WeightedSumScratch).
 */
#pragma once

#include <cstddef>
#include <sgpp/combigrid/type_defs.hpp>

namespace sgpp {
namespace combigrid {

namespace misc {

/**
 * @brief One iterated dimension of the row loop over the current tensor grid (see
 * @c misc::WeightedSumScratch) with the node of the current grid point.
 */
struct IteratedDim {
  std::size_t dim;        ///< The dimension.
  const double* nodes;    ///< Start of its nodes (in the node lines of the sparse grid).
  const double* weights;  ///< Start of its 1D weights (@c misc::WeightedSumScratch::weightsOfDim).
  GPCntType nNodes;       ///< Number of its nodes.
  GPCntType nodeIdx;      ///< Node index of the current grid point (unused in the row dimension).
};

}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
