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
#include <optional>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/interpolation_method.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/quadrature_rule.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <vector>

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
 * - Derive from this class to add a family (C++ only): the inner nodes, a quadrature rule and the
 *   comparison. A @c DeltasSparseGrid works for every growth function that gives nested node sets;
 *   by default this is found out by comparing the nodes (@ref positionsInFinerSet).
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
 * @warning A class derived from a built-in family inherits its positions, delta nodes, rule, method
 * and comparison: override all of them that do not fit the new nodes.
 *
 * @code
 * class PowerNodes : public NodeFamilyBase {  // the nodes ((i + 1) / (n + 1))^p
 *  public:
 *   explicit PowerNodes(double p) : p_(p) {}
 *   void genInnerNodes(std::span<double> out) const override {
 *     for (size_t i = 0; i < out.size(); i++) out[i] = std::pow((i + 1.0) / (out.size() + 1.0),
 * p_);
 *   }
 *   QuadRule getQuadRule() const override { return MidpointCells(); }  // see QuadRuleBase
 *   bool operator==(const NodeFamilyBase& other) const override {
 *     return typeid(*this) == typeid(other) && p_ == static_cast<const PowerNodes&>(other).p_;
 *   }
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
   * Dispatches to @ref genNodesWithBoundary or @ref genInnerNodes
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
   * @ref genInnerNodes, @c 1 (@p nNodes = 1: the midpoint @c 0.5; 2: @c 0 and @c 1),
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
   * @brief Generates the set of @c out.size() inner nodes (without 0 and 1) in ascending order.
   *
   * The one function that defines the nodes of a family. The set with boundary nodes is always
   * this one framed by 0 and 1.
   *
   * @param out Output; its size is the number of nodes.
   */
  virtual void genInnerNodes(std::span<double> out) const = 0;

  /**
   * @brief Out-of-place variant of @ref genInnerNodes.
   * @param nNodes Number of inner nodes.
   * @return Newly allocated node vector.
   */
  base::DataVector genInnerNodes(GPCntType nNodes) const;

  /// @}

  /// @name Nested node sets
  /// @{

  /**
   * @brief Returns where the nodes of the set of @p nInnerNodes inner nodes are in the set of
   * @p nInnerNodesOfFinerSet ones; no value if the first set is not a subset of the second.
   *
   * Decides which growth functions a family can be used with in a @c DeltasSparseGrid: the sets of
   * all pairs of consecutive levels have to be nested.
   *
   * The default generates both sets and compares the nodes (absolute tolerance 4e-15). Override it
   * if the counts alone decide (equidistant and second-type Chebyshev nodes do).
   *
   * @param nInnerNodes           Number of inner nodes of the coarser set.
   * @param nInnerNodesOfFinerSet Number of inner nodes of the finer set.
   * @return Per node of the coarser set its 0-based index in the finer set (ascending), or no
   * value.
   */
  virtual std::optional<std::vector<GPCntType>> positionsInFinerSet(
      GPCntType nInnerNodes, GPCntType nInnerNodesOfFinerSet) const;

  /**
   * @brief Generates the delta nodes: the inner nodes of the set of @p nInnerNodes nodes that are
   * not in the set of @p nInnerNodesOfCoarserSet nodes, in ascending order, bitwise equal to the
   * corresponding nodes of @ref genInnerNodes.
   *
   * E.g. the new nodes of level @f$\ell@f$ for a growth function n: the pair
   * @f$(n(\ell), n(\ell - 1))@f$. An empty coarser set (0) yields all inner nodes, equal counts
   * yield no node.
   *
   * The default takes the nodes at the positions that @ref positionsInFinerSet leaves out. An
   * override may generate them directly, but has to agree with these positions.
   *
   * @param nInnerNodes             Number of inner nodes of the node set.
   * @param nInnerNodesOfCoarserSet Number of inner nodes of the coarser node set.
   * @param out                     Output, @c out.size() == @p nInnerNodes -
   *                                @p nInnerNodesOfCoarserSet.
   * @throws std::invalid_argument if the coarser set is not a subset of the set (not nested).
   */
  virtual void genDeltaNodes(GPCntType nInnerNodes, GPCntType nInnerNodesOfCoarserSet,
                             std::span<double> out) const;

  /**
   * @brief Out-of-place variant of @ref genDeltaNodes.
   * @param nInnerNodes             Number of inner nodes of the node set.
   * @param nInnerNodesOfCoarserSet Number of inner nodes of the coarser node set.
   * @return Newly allocated node vector.
   * @throws std::invalid_argument if the coarser set is not a subset of the set.
   */
  base::DataVector genDeltaNodes(GPCntType nInnerNodes, GPCntType nInnerNodesOfCoarserSet) const;

  /**
   * @brief Generates the delta nodes of the pair of node sets (@p nInnerNodes,
   * @p nInnerNodesOfCoarserSet), with or without the boundary nodes.
   *
   * Dispatches to @ref genDeltaNodesWithBoundary or the overload without the choice.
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
   * @brief Generates @c 0, the delta nodes (@ref genDeltaNodes) and @c 1.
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
