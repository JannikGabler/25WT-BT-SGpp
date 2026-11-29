// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file node_family.hpp
 * @brief Abstract interface for 1D node families used to construct
 * tensor grids.
 */
#pragma once

#include <cstddef>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/interpolation_method.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/quadrature_rule.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>

namespace sgpp {
namespace combigrid {

/**
 * @brief Abstract base class for 1D node families.
 *
 * Each subclass produces a sequence of @f$n@f$ nodes in the unit interval
 * @f$[0,1]@f$. Implementations differ both in the node distribution
 * (equidistant, Chebyshev, Clenshaw-Curtis, ...) and in their growth
 * behavior with respect to @f$n@f$ (nested vs. non-nested families).
 *
 * A node family also exposes the matching 1D quadrature rule
 * and 1D interpolation method, so that downstream operators can integrate
 * or interpolate consistently.
 */
class NodeFamily {
 public:
  virtual ~NodeFamily() = default;

  /// @name Node generation
  /// @{

  // TODO: Delete (only keep void genNodes(GPCntType nNodes, std::span<double> out, bool
  // includeBoundary))
  /**
   * @brief Generates @p nNodes nodes (with or without boundary nodes).
   *
   * Dispatches to @ref genNodesWithBoundary or @ref genNodesWithoutBoundary
   * depending on @p includeBoundary.
   *
   * @param nNodes          Number of inner (resp. inner+boundary) nodes.
   * @param out             Output vector (filled in starting at @p startIdx).
   * @param includeBoundary Whether to include the @c 0 / @c 1 boundary nodes.
   * @param startIdx        Offset at which to start writing into @p out.
   */
  void genNodes(GPCntType nNodes, base::DataVector& out, bool includeBoundary,
                size_t startIdx = 0) const;

  /**
   * @brief In-place variant of @ref genNodes writing to a span of exactly @p nNodes entries.
   * @param nNodes          Number of inner (resp. inner+boundary) nodes.
   * @param out             Output, @c out.size() == @p nNodes.
   * @param includeBoundary Whether to include the @c 0 / @c 1 boundary nodes.
   */
  void genNodes(GPCntType nNodes, std::span<double> out, bool includeBoundary) const;

  /**
   * @brief Out-of-place variant of @ref genNodes.
   * @param nNodes          Number of nodes.
   * @param includeBoundary Whether to include boundary nodes.
   * @return Newly allocated node vector.
   * @note Allocates memory; avoid in hot loops.
   */
  base::DataVector genNodes(GPCntType nNodes, bool includeBoundary) const;

  // TODO: Delete (only keep void genNodesWithBoundary(GPCntType nNodes, std::span<double> out))
  /**
   * @brief Generates the node sequence with boundary nodes: @c 0, the @p nNodes - 2 nodes of
   * @ref genNodesWithoutBoundary, @c 1 (@p nNodes = 1: the midpoint @c 0.5; 2: @c 0 and @c 1).
   *
   * @param nNodes   Total number of nodes (including boundaries).
   * @param out      Output vector.
   * @param startIdx Output offset.
   */
  void genNodesWithBoundary(GPCntType nNodes, base::DataVector& out, size_t startIdx = 0) const;

  /**
   * @brief In-place variant of @ref genNodesWithBoundary writing to a span of exactly @p nNodes
   * entries.
   * @param nNodes Total number of nodes (including boundaries).
   * @param out    Output, @c out.size() == @p nNodes.
   */
  void genNodesWithBoundary(GPCntType nNodes, std::span<double> out) const;

  /**
   * @brief Out-of-place variant of @ref genNodesWithBoundary.
   * @param nNodes Number of nodes.
   * @return Newly allocated node vector.
   */
  base::DataVector genNodesWithBoundary(GPCntType nNodes) const;

  // TODO: Delete (only keep virtual void genNodesWithoutBoundary(GPCntType nNodes,
  // std::span<double> out))
  /**
   * @brief Generates the interior node sequence (no boundary nodes).
   *
   * @param nNodes   Number of interior nodes.
   * @param out      Output vector.
   * @param startIdx Output offset.
   */
  void genNodesWithoutBoundary(GPCntType nNodes, base::DataVector& out, size_t startIdx = 0) const;

  /**
   * @brief Generates the @p nNodes interior nodes (no boundary nodes) in ascending order into
   * @p out.
   *
   * Subclasses must provide the actual node distribution here.
   *
   * @param nNodes Number of interior nodes.
   * @param out    Output, @c out.size() == @p nNodes.
   */
  virtual void genNodesWithoutBoundary(GPCntType nNodes, std::span<double> out) const = 0;

  /**
   * @brief Out-of-place variant of @ref genNodesWithoutBoundary.
   * @param nNodes Number of nodes.
   * @return Newly allocated node vector.
   */
  base::DataVector genNodesWithoutBoundary(GPCntType nNodes) const;

  /**
   * @brief Generates the delta nodes of the pair of node sets (@p nInnerNodes,
   * @p nInnerNodesOfCoarserSet), with or without the boundary nodes.
   *
   * Dispatches to @ref genDeltaNodesWithBoundary or @ref genDeltaNodesWithoutBoundary.
   *
   * @param nInnerNodes             Number of inner nodes of the node set.
   * @param nInnerNodesOfCoarserSet Number of inner nodes of the coarser node set.
   * @param out                     Output, @c out.size() == @p nInnerNodes -
   *                                @p nInnerNodesOfCoarserSet (+ 2 with the boundary nodes).
   * @param includeBoundary         Whether to frame the delta nodes by @c 0 and @c 1.
   * @throws std::invalid_argument if the coarser set is not a subset of the set.
   */
  void genDeltaNodes(GPCntType nInnerNodes, GPCntType nInnerNodesOfCoarserSet,
                     std::span<double> out, bool includeBoundary) const;

  /**
   * @brief Out-of-place variant of @ref genDeltaNodes.
   * @param nInnerNodes             Number of inner nodes of the node set.
   * @param nInnerNodesOfCoarserSet Number of inner nodes of the coarser node set.
   * @param includeBoundary         Whether to frame the delta nodes by @c 0 and @c 1.
   * @return Newly allocated node vector.
   * @throws std::invalid_argument if the coarser set is not a subset of the set.
   */
  base::DataVector genDeltaNodes(GPCntType nInnerNodes, GPCntType nInnerNodesOfCoarserSet,
                                 bool includeBoundary) const;

  /**
   * @brief Generates @c 0, the delta nodes of @ref genDeltaNodesWithoutBoundary and @c 1.
   * @param nInnerNodes             Number of inner nodes of the node set.
   * @param nInnerNodesOfCoarserSet Number of inner nodes of the coarser node set.
   * @param out                     Output, @c out.size() == @p nInnerNodes -
   *                                @p nInnerNodesOfCoarserSet + 2.
   * @throws std::invalid_argument if the coarser set is not a subset of the set.
   */
  void genDeltaNodesWithBoundary(GPCntType nInnerNodes, GPCntType nInnerNodesOfCoarserSet,
                                 std::span<double> out) const;

  /**
   * @brief Out-of-place variant of @ref genDeltaNodesWithBoundary.
   * @param nInnerNodes             Number of inner nodes of the node set.
   * @param nInnerNodesOfCoarserSet Number of inner nodes of the coarser node set.
   * @return Newly allocated node vector.
   * @throws std::invalid_argument if the coarser set is not a subset of the set.
   */
  base::DataVector genDeltaNodesWithBoundary(GPCntType nInnerNodes,
                                             GPCntType nInnerNodesOfCoarserSet) const;

  /**
   * @brief Generates the delta nodes: the inner nodes of the set of @p nInnerNodes nodes
   * (@ref genNodesWithoutBoundary) that are not in the set of @p nInnerNodesOfCoarserSet nodes,
   * in ascending order, bitwise equal to the corresponding nodes of
   * @c genNodesWithoutBoundary(nInnerNodes).
   *
   * Node sets are described by their counts only, so any growth of the node counts works
   * (e.g. a level @f$\ell@f$ with a @c Lvl2GPCntFunc @f$f@f$ is the pair
   * @f$(f(\ell), f(\ell - 1))@f$, level 0 the pair @f$(f(0), 0)@f$). An empty coarser set
   * (@p nInnerNodesOfCoarserSet = 0) yields all inner nodes; equal counts yield no node.
   *
   * @param nInnerNodes             Number of inner nodes of the node set.
   * @param nInnerNodesOfCoarserSet Number of inner nodes of the coarser node set.
   * @param out                     Output, @c out.size() == @p nInnerNodes -
   *                                @p nInnerNodesOfCoarserSet.
   * @throws std::invalid_argument if the coarser set is not a subset of the set (not nested).
   */
  virtual void genDeltaNodesWithoutBoundary(GPCntType nInnerNodes,
                                            GPCntType nInnerNodesOfCoarserSet,
                                            std::span<double> out) const = 0;

  /**
   * @brief Out-of-place variant of @ref genDeltaNodesWithoutBoundary.
   * @param nInnerNodes             Number of inner nodes of the node set.
   * @param nInnerNodesOfCoarserSet Number of inner nodes of the coarser node set.
   * @return Newly allocated node vector.
   * @throws std::invalid_argument if the coarser set is not a subset of the set.
   */
  base::DataVector genDeltaNodesWithoutBoundary(GPCntType nInnerNodes,
                                                GPCntType nInnerNodesOfCoarserSet) const;

  /// @}

  /// @name Getters
  /// @{

  //   /**
  //    * @brief Returns the matching 1D quadrature rule for this node family.
  //    *
  //    * The rule is the one for the @p nNodes nodes with the boundary nodes
  //    * (@ref genNodesWithBoundary); see the overload with @c includeBoundary for
  //    * node sets without them.
  //    *
  //    * @param nNodes Number of nodes for which the rule will be used (some
  //    * subclasses dispatch on @p nNodes).
  //    * @return Non-owning pointer to the quadrature rule.
  //    */
  //   virtual QuadRule* getQuadRule(GPCntType nNodes) const = 0;

  /**
   * @brief Returns the matching 1D quadrature rule for the @p nNodes nodes of
   * this node family with or without the boundary nodes (@ref genNodes).
   *
   * @param nNodes          Number of nodes for which the rule will be used.
   * @param includeBoundary Whether the nodes include the boundary nodes 0 and 1.
   * @return Non-owning pointer to the quadrature rule.
   */
  virtual QuadRule* getQuadRule(GPCntType nNodes, bool includeBoundary) const = 0;

  /**
   * @brief Returns the matching 1D interpolation method for this node family.
   * @param nNodes Number of nodes for which the method will be used.
   * @return Non-owning pointer to the interpolation method.
   */
  virtual InterpolationMethod* getInterpolationMethod(GPCntType nNodes) const = 0;

  /**
   * TODO: Document
   */
  virtual bool isNested(Lvl2GPCntFunc lvl2GPCntFunc) const = 0;

  /**
   * @brief Suggested keep threshold @f$S_f@f$ of a @c NodeStorage for the lines of this family:
   * the storage retains a unit line of the family with n stored nodes (incl. the boundary nodes)
   * iff n <= min{max{K, S_f}, R} (keep threshold K, release threshold R of the storage).
   *
   * A family whose nodes are expensive to generate may suggest keeping larger lines; the
   * built-in families (closed-form nodes) suggest nothing.
   *
   * @return Stored nodes; default 0 (no suggestion: K applies).
   */
  virtual size_t getSuggestedNodeStorageKeepThreshold() const;

  /// @}

  /// @name Utilities
  /// @{

  /**
   * TODO: Document
   */
  virtual NodeIdxLvlMapFunc getNodeIdxMapBetweenLvls(Lvl2GPCntFunc lvl2GPCntFunc) const = 0;

  /**
   * TODO: Document
   */
  virtual NodeIdxLvlMapFunc getNodeIdxMapFromDeltaTGLvlToRegularLvl(
      Lvl2GPCntFunc lvl2GPCntFunc) const = 0;

  /// @}

  /// @name Operators
  /// @{

  /**
   * @brief Type-safe equality between node families.
   * @param other Other instance.
   * @return @c true if @c *this represents the same node family as @p other.
   */
  virtual bool operator==(const NodeFamily& other) const = 0;

  /// @}
};

}  // namespace combigrid
}  // namespace sgpp
