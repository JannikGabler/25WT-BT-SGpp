// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file node_set.hpp
 * @brief A set of 1D nodes of a node family, the argument of quadrature rules and interpolation
 * methods.
 */
#pragma once

#include <cstddef>
#include <sgpp/combigrid/node_cache/node_line.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>

namespace sgpp {
namespace combigrid {

// Forward declaration
class NodeCache;

/**
 * @brief The 1D nodes of one level on the unit interval: the inner nodes of a node family for a
 * given count, with or without the boundary nodes 0 and 1.
 *
 * Quadrature rules (@c QuadRuleBase) and interpolation methods (@c InterpolationMethodBase)
 * compute their weights for such a set. A rule that needs the counts only (as all built-in ones)
 * never causes the nodes to be generated: @ref nodes obtains them on its first call.
 *
 * @warning The first call of @ref nodes modifies the object: do not share one object between
 * threads before (copies are independent). The node cache must outlive it.
 *
 * Sets are compared by family, count and boundary choice; so a set can be a key for data that
 * depends on the nodes only.
 */
class NodeSet {
 public:
  /**
   * @brief Describes the set; generates nothing.
   * @param nodeFamily       Node family.
   * @param nInnerNodes      Number of inner nodes.
   * @param includesBoundary Whether 0 and 1 belong to the set, in addition to the inner nodes.
   * @param nodeCache        Cache that provides the nodes.
   */
  NodeSet(NodeFamily nodeFamily, GPCntType nInnerNodes, bool includesBoundary,
          NodeCache& nodeCache) noexcept;

  /// @brief As the other constructor, with the nodes from the global node cache.
  NodeSet(NodeFamily nodeFamily, GPCntType nInnerNodes, bool includesBoundary);

  /// @brief Returns the node family.
  const NodeFamily& nodeFamily() const noexcept { return nodeFamily_; }

  /// @brief Returns the number of inner nodes (without 0 and 1).
  GPCntType nInnerNodes() const noexcept { return nInnerNodes_; }

  /// @brief Returns whether 0 and 1 belong to the set.
  bool includesBoundary() const noexcept { return includesBoundary_; }

  /// @brief Returns the number of nodes, including the boundary nodes if they belong to the set.
  size_t size() const noexcept { return size_t{nInnerNodes_} + (includesBoundary_ ? 2 : 0); }

  /**
   * @brief Returns the nodes in ascending order, bitwise the unit nodes of a grid with this level.
   *
   * The first call takes them from the node cache, which generates them if necessary.
   *
   * @return View of the @ref size nodes; valid while this object or a copy made after this call
   * exists.
   * @throws whatever the node family throws.
   */
  std::span<const double> nodes() const;

  /// @brief Whether both are the same set: equal families (@c NodeFamilyBase::operator==), the same
  /// count and boundary choice.
  bool operator==(const NodeSet& other) const;

 private:
  NodeFamily nodeFamily_;
  GPCntType nInnerNodes_;
  bool includesBoundary_;
  NodeCache* nodeCache_;
  mutable NodeLine line_;  ///< The nodes, once requested.
};

}  // namespace combigrid
}  // namespace sgpp
