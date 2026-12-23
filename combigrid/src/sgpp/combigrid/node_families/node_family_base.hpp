// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file node_family_base.hpp
 * @brief Interface of the 1D node families, the nodes of the tensor grids (used through their
 * handle @c NodeFamily).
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
 * @brief A 1D node family: one set of n nodes on @f$[0,1]@f$ for every count n, and the
 * quadrature rule and interpolation method that fit them.
 *
 * Built-in: @c EquidistantNodes, @c SecondTypeChebyshevNodes (= @c ClenshawCurtisNodes) and
 * @c FirstTypeChebyshevNodes. Families are passed and stored as @c NodeFamily, a handle used like
 * a value: @c genInstr.setNodeFamily(ClenshawCurtisNodes()).
 *
 * - Derive from this class to add a family (C++ only): the inner nodes, the delta nodes (if the
 *   family is used with a @c DeltasSparseGrid), a quadrature rule and the comparison.
 * - A family is immutable and its functions may be called concurrently; its nodes depend on the
 *   count only.
 * - There are no lifetime rules: grids, node lines (@c NodeCache) and node sets keep the family
 *   alive as long as they need it.
 *
 * @note Families are compared by @ref operator==. Equal ones share node lines and weights, so an
 * operator that forgets a parameter gives wrong nodes. Every distinct family leaves its short lines
 * in the node cache until it is cleared, and a lookup compares the families with the same counts
 * one by one: a program that uses hundreds of them (e.g. a sweep over a parameter) should call
 * @c clearGlobalCaches from time to time.
 *
 * @warning A class derived from a built-in family inherits its delta nodes, rule, method and
 * comparison: override all of them that do not fit the new nodes.
 *
 * @code
 * class PowerNodes : public NodeFamilyBase {  // the nodes ((i + 1) / (n + 1))^p
 *  public:
 *   explicit PowerNodes(double p) : p_(p) {}
 *   void genNodesWithoutBoundary(GPCntType nNodes, std::span<double> out) const override {
 *     for (size_t i = 0; i < nNodes; i++) out[i] = std::pow((i + 1.0) / (nNodes + 1.0), p_);
 *   }
 *   QuadRule getQuadRule() const override { return MidpointCells(); }  // see QuadRuleBase
 *   bool operator==(const NodeFamilyBase& other) const override {
 *     return typeid(*this) == typeid(other) && p_ == static_cast<const PowerNodes&>(other).p_;
 *   }
 *   // ... and the functions about nested node sets
 *
 *  private:
 *   double p_;
 * };
 *
 * const NodeFamily family = PowerNodes(2.0);
 * genInstr.setNodeFamily(family);
 * @endcode
 */
class NodeFamilyBase {
 public:
  virtual ~NodeFamilyBase() = default;

  /// @name Node generation
  /// @{

  /**
   * @brief Generates @p nNodes nodes (with or without boundary nodes) into a span of exactly
   * @p nNodes entries.
   *
   * Dispatches to @ref genNodesWithBoundary or @ref genNodesWithoutBoundary
   * depending on @p includeBoundary.
   *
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

  /**
   * @brief Generates the node sequence with boundary nodes: @c 0, the @p nNodes - 2 nodes of
   * @ref genNodesWithoutBoundary, @c 1 (@p nNodes = 1: the midpoint @c 0.5; 2: @c 0 and @c 1),
   * into a span of exactly @p nNodes entries.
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

  /**
   * @brief Returns the recommended quadrature rule for the family, valid for all its node sets
   * (with and without the boundary nodes, every count).
   *
   * The built-in families return copies of one shared rule (no allocation). A custom family returns
   * a rule that fits its nodes, e.g. one of its own (see @c QuadRuleBase).
   *
   * @return The rule.
   */
  virtual QuadRule getQuadRule() const = 0;

  /**
   * @brief Returns the recommended interpolation method for the family, valid for all its node
   * sets.
   *
   * The default is the barycentric formula with weights computed from the nodes
   * (@c global_interpolation::BarycentricFormula, @f$O(n^2)@f$ once per node set and grid); the
   * Chebyshev families return formulas with closed-form weights. All built-in methods are copies
   * of shared objects (no allocation).
   *
   * @return The method.
   */
  virtual InterpolationMethod getInterpolationMethod() const;

  /**
   * TODO: Document
   */
  virtual bool isNested(Lvl2GPCntFunc lvl2GPCntFunc) const = 0;

  /**
   * @brief Suggested keep threshold @f$S_f@f$ of a @c NodeCache for the lines of this family:
   * the cache retains a unit line of the family with n stored nodes (incl. the boundary nodes)
   * iff n <= min{max{K, S_f}, R} (keep threshold K, release threshold R of the cache).
   *
   * A family whose nodes are expensive to generate may suggest keeping larger lines; the
   * built-in families (closed-form nodes) suggest nothing.
   *
   * @warning Called while the cache is locked: an override must not query a node cache.
   *
   * @return Stored nodes; default 0 (no suggestion: K applies).
   */
  virtual size_t getSuggestedNodeCacheKeepThreshold() const;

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
   * @brief Whether both are the same family, i.e. have the same nodes, quadrature rule and
   * interpolation method for every count (used by @c == of @c NodeFamily).
   *
   * Equal families share node lines and weights: an implementation has to compare the class of
   * @p other and every parameter the nodes, the rule or the method depend on (exactly, without a
   * tolerance). If a parameter cannot be compared (e.g. a @c std::function), return
   * @c this @c == @c &other: then only copies of one handle are equal.
   *
   * The built-in families equal every object of exactly the same class. An object of a class
   * derived from them equals only itself, unless the class overrides the operator.
   *
   * @note Not @c = @c default: a defaulted operator compares the base classes with this one again
   * (endless recursion). Compare handles or references to @c NodeFamilyBase: for two objects of a
   * derived class, compilers warn that the operands may be swapped (C++20).
   *
   * @warning May be called while a node cache is locked: it must not query a node cache.
   *
   * @param other Other family.
   * @return Whether both are the same family.
   */
  virtual bool operator==(const NodeFamilyBase& other) const = 0;

  /// @}
};

}  // namespace combigrid
}  // namespace sgpp
