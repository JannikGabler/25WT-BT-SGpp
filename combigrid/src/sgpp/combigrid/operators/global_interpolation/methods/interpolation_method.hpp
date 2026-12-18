// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file interpolation_method.hpp
 * @brief Abstract interface for 1D interpolation methods used by the global
 * tensor-product interpolation operator.
 */
#pragma once

#include <cstddef>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/tools/comparison/nearly_equal.hpp>
#include <span>

namespace sgpp {
namespace combigrid {

/**
 * @brief Abstract base class for 1D interpolation methods (e.g. Lagrange, barycentric Lagrange):
 * the interpolant defined by @c (nodes, values), its values at a position and its weights.
 *
 * @warning The operators call the methods concurrently (different tensor grids / rows in different
 * threads), so an implementation must not modify shared state without synchronization.
 *
 * A concrete subclass implements the scalar @ref interpolate. The operators pass the node lines
 * of the grid's @c NodeStorage directly (no copies).
 *
 * For vector-valued source functions, the operators interpolate m outputs at once with the
 * overload taking @c nOutputs. Its default applies the scalar @ref interpolate to every output;
 * a subclass may override it to share the work per node between the outputs (the built-in
 * barycentric formulas do).
 *
 * The interpolant is assumed to be linear in the values (as every Lagrange-type rule):
 * @ref basisValues returns its weights @f$L_i(x)@f$, so that the interpolant equals
 * @f$\sum_i L_i(x) f_i@f$ up to round-off. Both global interpolation operators use these weights
 * (once per tensor grid and dimension, resp. per row of a @c DeltasSparseGrid).
 *
 * @code
 * class MyMethod : public InterpolationMethod {
 *  public:
 *   double interpolate(double pos, std::span<const double> nodes,
 *                      std::span<const double> values) const override;
 *   using InterpolationMethod::interpolate;  // keep the multi-output overload visible
 *   // optional: one-pass weights instead of the default probing
 *   void basisValues(double pos, std::span<const double> nodes,
 *                    std::span<double> out) const override;
 * };
 * @endcode
 */
class InterpolationMethod {
 public:
  virtual ~InterpolationMethod() = default;

  /**
   * @brief Evaluates the 1D interpolant at @p pos.
   *
   * @param pos    Evaluation position.
   * @param nodes  1D node positions (size @c n).
   * @param values Values at the corresponding nodes (size @c n).
   * @return Interpolated value at @p pos.
   */
  virtual double interpolate(double pos, std::span<const double> nodes,
                             std::span<const double> values) const = 0;

  /**
   * @brief Evaluates the 1D interpolants of m outputs at @p pos.
   *
   * Output @c k of the result is the interpolant of the values @c values[i * m + k] of the nodes
   * @c i, evaluated at @p pos. The default applies the scalar @ref interpolate to every output
   * (gathering the strided values of the output into a contiguous buffer first); overrides must
   * equal it up to round-off.
   *
   * @note A subclass that overrides only the scalar overload hides this one for calls through
   * the subclass type (add <tt>using InterpolationMethod::interpolate;</tt>); calls through an
   * @c InterpolationMethod pointer or reference are unaffected.
   *
   * @param pos      Evaluation position.
   * @param nodes    1D node positions (size @c n).
   * @param values   m values per node, node-major (@c values[i * m + k]; size @c n * m).
   * @param nOutputs Number of outputs m.
   * @param out      Output: the m interpolated values (size m).
   */
  virtual void interpolate(double pos, std::span<const double> nodes,
                           std::span<const double> values, size_t nOutputs,
                           std::span<double> out) const;

  /**
   * @brief Computes the weights of the values in the 1D interpolant at @p pos (for a Lagrange
   * rule, the Lagrange basis polynomials at @p pos): @c interpolate(pos, nodes, values) equals
   * @f$\sum_i@f$ @c out[i] * @c values[i] up to round-off, for all @p values.
   *
   * The default probes the scalar @ref interpolate with every unit vector, i.e. costs n
   * interpolations (@f$O(n^2)@f$ for a rule with @f$O(n)@f$ work); the built-in barycentric
   * formulas override it with one pass over the nodes. An override must handle the cases of
   * @ref hasTrivialResult like @ref interpolate (see @ref hasTrivialBasisValues).
   *
   * @param pos   Evaluation position.
   * @param nodes 1D node positions (size @c n).
   * @param out   Output: the n weights (size @c n; does not overlap @p nodes).
   */
  virtual void basisValues(double pos, std::span<const double> nodes, std::span<double> out) const;

 protected:
  /**
   * @brief Detects trivial cases where the result follows immediately from the inputs.
   *
   * Handles, in this order: no node (result 0), one node (its value), two nodes (the linear
   * interpolant), @p pos coinciding (up to floating-point tolerance) with a node (its value).
   *
   * @param pos    Evaluation position.
   * @param nodes  1D node positions.
   * @param values Values at the nodes.
   * @param out    Out parameter receiving the trivial result, if any.
   * @return @c true if a trivial result was written into @p out.
   */
  bool hasTrivialResult(double pos, std::span<const double> nodes, std::span<const double> values,
                        double& out) const;

  /**
   * @brief @ref hasTrivialResult for m values per node: detects the same cases and writes the m
   * results of output @c k = 0, ..., m - 1 (the same operations per output as the scalar
   * overload).
   *
   * @param pos      Evaluation position.
   * @param nodes    1D node positions.
   * @param values   m values per node, node-major (@c values[i * m + k]).
   * @param nOutputs Number of outputs m.
   * @param out      Output receiving the m trivial results, if any (size m).
   * @return @c true if trivial results were written into @p out.
   */
  bool hasTrivialResult(double pos, std::span<const double> nodes, std::span<const double> values,
                        size_t nOutputs, std::span<double> out) const;

  /**
   * @brief @ref hasTrivialResult for the weights of @ref basisValues: detects the same cases in
   * the same order and writes the weights of their results (one node: 1; two nodes: the weights
   * of the linear interpolant; @p pos on a node: the unit vector of that node).
   *
   * @param pos   Evaluation position.
   * @param nodes 1D node positions.
   * @param out   Output receiving the n weights, if the case is trivial.
   * @return @c true if the weights were written into @p out.
   */
  bool hasTrivialBasisValues(double pos, std::span<const double> nodes,
                             std::span<double> out) const;
};

}  // namespace combigrid
}  // namespace sgpp
