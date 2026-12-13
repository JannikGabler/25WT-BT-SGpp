// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file quad_gain_scratch.hpp
 * @brief Per-thread scratch storage of the quadrature indicator of the dimension-adaptive
 * refinement, reused across multi-indices.
 */
#pragma once

#include <cstddef>
#include <sgpp/combigrid/miscellaneous/data_scratches/weighted_sum_scratch.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace misc {
namespace dim_adapt_ref {

/**
 * @brief Workspace of @c DimAdaptRefQuadGainIndicator for one thread: the row loop of the
 * tensor-grid quadrature (@c tools::dim_adapt_ref::tensorGridQuadrature) and the walk over the
 * backward box of a multi-index (@c tools::dim_adapt_ref::backwardBoxDifference). Its size depends
 * only on the dimensionality.
 */
struct QuadGainScratch {
  /// @brief Allocates the buffers for @p nDim dimensions.
  explicit QuadGainScratch(const size_t nDim) : rows(nDim), probe(nDim), support(nDim) {}

  WeightedSumScratch rows;      ///< Row loop of the tensor-grid quadrature.
  std::vector<LvlType> probe;   ///< The multi-index visited by the backward-box walk.
  std::vector<size_t> support;  ///< The dimensions with a non-zero level of the multi-index.
};

}  // namespace dim_adapt_ref
}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
