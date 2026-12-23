// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file node_line_key.hpp
 * @brief Key of a 1D node line of a @c NodeCache.
 */
#pragma once

#include <cstddef>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <utility>

namespace sgpp {
namespace combigrid {

/**
 * @brief Identifies a 1D node line of a @c NodeCache: a node family, node counts and an
 * interval. The key knows no levels or dimensions.
 *
 * - **Regular line** (@c nInnerNodesOfCoarserSet = 0): the @c nInnerNodes inner nodes of the
 *   family (@c NodeFamilyBase::genNodesWithoutBoundary) framed by the boundary nodes 0 and 1.
 * - **Delta line** (@c nInnerNodesOfCoarserSet > 0): the inner nodes of the set of
 *   @c nInnerNodes nodes that are not in the set of @c nInnerNodesOfCoarserSet nodes
 *   (@c NodeFamilyBase::genDeltaNodesWithoutBoundary), framed by 0 and 1. A delta line with an
 *   empty coarser set is the regular line (same key).
 * - **Interval**: [0, 1] (compared bitwise) is the unit line; any other interval is a domain line,
 *   the unit line mapped onto the interval with @c tools::mapToDomain.
 *
 * Every line holds the boundary nodes; users take the whole line or its inner part
 * (@c NodeLine::nodes).
 */
struct NodeLineKey {
  /// Node family (compared by @c NodeFamilyBase::operator==). The key keeps it alive.
  NodeFamily nodeFamily;
  /// Number of inner nodes of the (regular) node set.
  GPCntType nInnerNodes = 0;
  /// Number of inner nodes of the coarser node set: 0 for a regular line, > 0 for a delta line.
  GPCntType nInnerNodesOfCoarserSet = 0;
  /// Interval of the nodes (lower, upper); [0, 1] is the unit line.
  std::pair<double, double> interval = {0.0, 1.0};

  /**
   * @brief Whether the interval is [0, 1] bitwise, i.e. the key denotes a unit line.
   * @return @c true for a unit line, @c false for a domain line.
   */
  bool isUnitLine() const noexcept;

  /**
   * @brief Whether the key denotes a delta line (@c nInnerNodesOfCoarserSet > 0).
   * @return @c true for a delta line, @c false for a regular line.
   */
  bool isDeltaLine() const noexcept;

  /**
   * @brief The key of the unit line this line is mapped from (the same key on [0, 1]).
   * @return A copy of this key with the interval [0, 1].
   */
  NodeLineKey unitKey() const;

  /**
   * @brief Number of stored nodes of the line, including the two boundary nodes.
   * @return @c nInnerNodes - @c nInnerNodesOfCoarserSet + 2.
   * @throws std::invalid_argument if the coarser set has more nodes than the set itself.
   */
  size_t nStoredNodes() const;

  /**
   * @brief Equality of all fields; the interval bounds are compared bitwise (so @c -0.0 and
   * @c 0.0 differ, and a NaN bound equals itself).
   * @param other Other key.
   * @return Whether both keys denote the same line.
   */
  bool operator==(const NodeLineKey& other) const;
};

}  // namespace combigrid
}  // namespace sgpp
