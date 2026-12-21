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
#include <sgpp/combigrid/operators/global_interpolation/methods/interpolation_method.hpp>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace misc {

/**
 * @brief The 1D interpolation methods of a @c SparseGrid and the table of their weights, shared by
 * all threads of a call and kept across calls in the grid's cross-call operator data cache
 * (@c tools::global_interpolation::getContext).
 */
class GlobalInterpContext {
 public:
  /**
   * @brief Obtains the methods of the node families of @p sparseGrid; their weights are computed on
   * first use.
   * @param sparseGrid Sparse grid; must outlive the object and not change.
   */
  explicit GlobalInterpContext(const SparseGrid& sparseGrid);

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
