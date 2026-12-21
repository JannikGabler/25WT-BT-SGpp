// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file interpolation_method.hpp
 * @brief Interface of the 1D interpolation methods of the global interpolation and their handle
 * @c InterpolationMethod.
 */
#pragma once

#include <sgpp/combigrid/miscellaneous/shared_object/shared_object.hpp>
#include <span>

namespace sgpp {
namespace combigrid {

// Forward declaration
class NodeSet;

/**
 * @brief A 1D interpolation method that is linear in the function values: the interpolant at x is
 * @f$\sum_i L_i(x) f(x_i)@f$ with the basis values @f$L_i(x)@f$ (for polynomial interpolation the
 * Lagrange basis polynomials).
 *
 * Derive from this class to add a method, and return it from
 * @c NodeFamily::getInterpolationMethod of a node family. A method splits its work into two parts:
 * - @ref genWeights: what depends on the nodes only (e.g. barycentric weights). The operators
 *   compute it once per distinct node set of a grid and store it themselves.
 * - @ref basisValues: the basis values at one point, from the nodes and these weights. Called once
 *   per dimension of every tensor grid (@c DeltasSparseGrid: of every level) for a query point, so
 *   it should be fast and not allocate.
 *
 * Methods are immutable: both functions may be called concurrently. An exception of a method
 * reaches the caller of the operator.
 *
 * @warning Nothing checks whether a method fits the nodes: a method whose weights come from a
 * closed form silently gives wrong results for other nodes. Every method documents the node sets
 * it is made for.
 *
 * @code
 * class PiecewiseLinear : public InterpolationMethodBase {  // any nodes, at least two
 *  public:
 *   void genWeights(const NodeSet&, std::span<double> out) const override {
 *     std::ranges::fill(out, 0.0);  // not needed
 *   }
 *   void basisValues(double x, std::span<const double> nodes, std::span<const double>,
 *                    std::span<double> out) const override {
 *     std::ranges::fill(out, 0.0);
 *     const auto upper = std::ranges::upper_bound(nodes, x) - nodes.begin();
 *     const size_t i = std::clamp<size_t>(upper, 1, nodes.size() - 1);
 *     out[i] = (x - nodes[i - 1]) / (nodes[i] - nodes[i - 1]);
 *     out[i - 1] = 1.0 - out[i];
 *   }
 * };
 * @endcode
 */
class InterpolationMethodBase {
 public:
  virtual ~InterpolationMethodBase() = default;

  /**
   * @brief Writes the weights of the nodes of @p set (one per node, in their order) to @p out.
   *
   * Their meaning is up to the method, which gets them back in @ref basisValues; a method without
   * weights may write anything.
   *
   * @param set Nodes on the unit interval.
   * @param out Output, @c out.size() == @c set.size().
   */
  virtual void genWeights(const NodeSet& set, std::span<double> out) const = 0;

  /**
   * @brief Writes the basis values @f$L_i(x)@f$ of all nodes to @p out.
   * @param x       Point in the coordinates of the nodes; may lie outside of [0, 1].
   * @param nodes   The nodes of a node set, ascending.
   * @param weights The weights @ref genWeights computed for this node set.
   * @param out     Output, @c out.size() == @c nodes.size(); overlaps neither @p nodes nor
   *                @p weights.
   */
  virtual void basisValues(double x, std::span<const double> nodes, std::span<const double> weights,
                           std::span<double> out) const = 0;
};

/// An interpolation method, used like a value (see @c SharedObject).
using InterpolationMethod = SharedObject<InterpolationMethodBase>;

}  // namespace combigrid
}  // namespace sgpp
