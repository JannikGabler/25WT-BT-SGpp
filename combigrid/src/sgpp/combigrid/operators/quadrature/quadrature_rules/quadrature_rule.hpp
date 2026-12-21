// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file quadrature_rule.hpp
 * @brief Interface of the 1D quadrature rules and their handle @c QuadRule.
 */
#pragma once

#include <sgpp/combigrid/miscellaneous/shared_object/shared_object.hpp>
#include <span>

namespace sgpp {
namespace combigrid {

// Forward declaration
class NodeSet;

/**
 * @brief A 1D quadrature rule: computes the weights of a set of nodes on the unit interval, so
 * that @f$\int_0^1 f(x)\,\mathrm{d}x \approx \sum_i w_i f(x_i)@f$.
 *
 * Derive from this class to add a rule, and return it from @c NodeFamily::getQuadRule of a node
 * family. The quadrature operators compute the weights of every distinct node set of a grid once
 * and store them themselves: a rule stores nothing.
 *
 * - Rules are immutable: @ref genWeights may be called concurrently.
 * - A rule may use the counts of the set only or the nodes themselves (@c NodeSet::nodes).
 * - An exception of a rule reaches the caller of the operator.
 *
 * @warning Nothing checks whether a rule fits the nodes: a rule that derives its weights from the
 * counts silently gives wrong results for the nodes of another family. Every rule documents the
 * node sets it is made for.
 *
 * @code
 * class MidpointCells : public QuadRuleBase {  // any nodes: the width of the cell of each node
 *  public:
 *   void genWeights(const NodeSet& set, std::span<double> out) const override {
 *     const std::span<const double> x = set.nodes();
 *     for (size_t i = 0; i < x.size(); i++) {
 *       const double lower = (i == 0) ? 0.0 : 0.5 * (x[i - 1] + x[i]);
 *       const double upper = (i + 1 == x.size()) ? 1.0 : 0.5 * (x[i] + x[i + 1]);
 *       out[i] = upper - lower;
 *     }
 *   }
 * };
 * @endcode
 */
class QuadRuleBase {
 public:
  virtual ~QuadRuleBase() = default;

  /**
   * @brief Writes the weights of the nodes of @p set (in their order) to @p out.
   * @param set Nodes on the unit interval.
   * @param out Output, @c out.size() == @c set.size().
   */
  virtual void genWeights(const NodeSet& set, std::span<double> out) const = 0;
};

/// A quadrature rule, used like a value (see @c SharedObject).
using QuadRule = SharedObject<QuadRuleBase>;

}  // namespace combigrid
}  // namespace sgpp
