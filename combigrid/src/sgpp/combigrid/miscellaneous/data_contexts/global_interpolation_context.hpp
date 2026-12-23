// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org
/**
 * @file global_interpolation_context.hpp
 * @brief The query-independent data of the global interpolation on a @c SparseGrid.
 */
#pragma once

#include <cstddef>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/node_weight_table.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_overrides/dimension_overrides.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/interpolation_method.hpp>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace misc {

/**
 * @brief Read-only data of the global interpolation on a @c SparseGrid that does not depend on the
 * query point: the grid, its 1D interpolation methods and the table of their weights. Shared by all
 * threads of a call; kept across calls in the grid's cross-call operator data cache
 * (@c tools::global_interpolation::getContext).
 */
class GlobalInterpContext {
 public:
  /**
   * @brief Obtains the interpolation methods; their weights are computed on first use.
   * @param grid   Sparse grid; must outlive the object and not change.
   * @param method Methods given for the dimensions (else: the methods of the node
   *  families); have to fit the grid.
   */
  explicit GlobalInterpContext(const SparseGrid& grid,
                               const DimOverrides<InterpolationMethod>& method = {});

  /// @brief Returns the memory of the object in bytes once all weights are computed.
  size_t memoryBytes() const noexcept;

  /// The grid.
  const SparseGrid& sparseGrid;
  /// Per dimension: its interpolation method.
  const std::vector<InterpolationMethod> methodOfDim;
  /// The weights of the methods (@c InterpolationMethodBase::genWeights), computed on first use.
  const NodeWeightTable weightTable;
};

}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
