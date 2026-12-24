// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org
/**
 * @file global_interpolation_context.hpp
 * @brief The 1D interpolation methods of a sparse grid and their weights.
 */
#pragma once

#include <cstddef>
#include <sgpp/combigrid/grids/sparse_grid_base.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/node_weight_table.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_overrides/dimension_overrides.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/interpolation_method.hpp>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace misc {

/**
 * @brief The 1D interpolation methods of a sparse grid of either type and the table of their
 * weights: what the global interpolation needs besides the grid and the query point. Read-only,
 * shared by all threads of a call.
 *
 * Kept across calls in the grid's cross-call operator data cache: for a @c SparseGrid as it is
 * (@c tools::global_interpolation::getContext), for a @c DeltasSparseGrid as a part of the
 * @c DSGGlobalInterpIndex.
 */
class GlobalInterpContext {
 public:
  /**
   * @brief Obtains the interpolation methods; their weights are computed on first use.
   * @param grid   Sparse grid; its node cache must outlive the object.
   * @param method Methods given for the dimensions (else: the methods of the node
   *  families); have to fit the grid.
   */
  explicit GlobalInterpContext(const SparseGridBase& grid,
                               const DimOverrides<InterpolationMethod>& method = {});

  /// @brief Returns the memory of the object in bytes once all weights are computed.
  size_t memoryBytes() const noexcept;

  /// Per dimension: its interpolation method.
  const std::vector<InterpolationMethod> methodOfDim;
  /// The weights of the methods (@c InterpolationMethodBase::genWeights), computed on first use.
  const NodeWeightTable weightTable;
};

}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
