// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file barycentric_weight_key.hpp
 * @brief Key of the barycentric weights of a node set in a @c BarycentricWeightCache.
 */
#pragma once

#include <cstddef>
#include <sgpp/combigrid/type_defs.hpp>

namespace sgpp {
namespace combigrid {

/**
 * @brief Identifies the node set of barycentric weights: the nodes of a node family on the unit
 * interval, given by their number and whether they include the boundary nodes.
 *
 * TODO: Overhaul warning
 * @warning The family is identified by its address: a family must outlive every use of its data in
 * a cache (as for @c NodeLineKey), otherwise a family created later at the same address gets the
 * weights of the old one. The built-in families are never destroyed.
 */
struct BarycentricWeightKey {
  /// Node family (identity = its address); must not be null.
  const NodeFamily* nodeFamily = nullptr;
  /// Number of inner nodes.
  GPCntType nInnerNodes = 0;
  /// Whether the node set includes the boundary nodes 0 and 1.
  bool includeBoundary = false;

  /**
   * @brief Number of nodes of the node set (= number of weights).
   * @return @c nInnerNodes, + 2 with the boundary nodes.
   */
  size_t nNodes() const noexcept { return size_t{nInnerNodes} + (includeBoundary ? 2 : 0); }

  /// @brief Equality of all fields.
  bool operator==(const BarycentricWeightKey& other) const = default;
};

}  // namespace combigrid
}  // namespace sgpp
