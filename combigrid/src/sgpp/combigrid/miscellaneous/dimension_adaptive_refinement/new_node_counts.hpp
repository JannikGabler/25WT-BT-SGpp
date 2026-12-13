// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file new_node_counts.hpp
 * @brief Per (dimension, level): the number of nodes that no lower level of the dimension has,
 * kept across refinement calls.
 */
#pragma once

#include <cstddef>
#include <sgpp/combigrid/miscellaneous/sparse_grid_nodes/sparse_grid_node_handler.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace misc {
namespace dim_adapt_ref {

/**
 * @brief Per (dimension k, level l): the number of domain nodes of level l that no level below l
 * in dimension k has (bitwise; @c DimAdaptRefNewPointsIndicator), grown with the levels of the set
 * and kept across calls (the indicator drops it with its other data when the core attributes
 * change).
 *
 * A grid point of the tensor grid @f$\vec{\ell}@f$ is in a tensor grid below it iff one of its
 * coordinates is a node of a lower level of its dimension, so the product of these counts over the
 * dimensions is the number of points of @f$\vec{\ell}@f$ that no coarser tensor grid has: for
 * nested node families @f$\prod_k (n(\ell_k) - n(\ell_k - 1))@f$, for any family the points a
 * cached source function (bitwise keys in domain coordinates) has not seen once the coarser tensor
 * grids were evaluated.
 *
 * @ref extend may be called serially only; @ref count may be called concurrently.
 */
class NewNodeCounts {
 public:
  /**
   * @brief Adds the counts of the levels up to @p maxLvls[k] that are missing.
   * @param nodeHandler   Regular nodes of the grid; covers the levels up to @p maxLvls.
   * @param maxLvls       Per dimension: the largest level needed.
   */
  void extend(const SGNodeHandler& nodeHandler, std::span<const LvlType> maxLvls);

  /// @brief Returns the number of nodes of (dimension @p dim, level @p lvl) that no lower level
  /// has.
  GPCntType count(const size_t dim, const LvlType lvl) const noexcept {
    return countsOfDim_[dim][lvl];
  }

  /// @brief Drops all counts.
  void clear() noexcept { countsOfDim_.clear(); }

  /// @brief Returns the memory held in bytes.
  size_t memoryBytes() const noexcept;

 private:
  /// @brief Computes the counts of dimension @p dim for the levels up to @p maxLvl.
  void computeDim(const SGNodeHandler& nodeHandler, size_t dim, LvlType maxLvl);

  /// Per dimension, per level: the number of new nodes.
  std::vector<std::vector<GPCntType>> countsOfDim_;
};

}  // namespace dim_adapt_ref
}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
