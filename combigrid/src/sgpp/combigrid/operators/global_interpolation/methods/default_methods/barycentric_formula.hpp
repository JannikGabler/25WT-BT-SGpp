// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file barycentric_formula.hpp
 * @brief Generic barycentric Lagrange interpolation method.
 */
#pragma once

#include <cstddef>
#include <memory>
#include <sgpp/combigrid/operators/global_interpolation/methods/interpolation_method.hpp>
#include <span>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace global_interpolation {

/**
 * @brief Barycentric Lagrange interpolation (second form) for arbitrary
 * node families.
 *
 * Use @c NodeFamily::getInterpolationMethod for the nodes of a family and
 * @c getBarycentricFormula() for any other nodes; whether the weights are precomputed changes the
 * run time only, not the results.
 *
 * With the barycentric weights @f$w_i@f$ of the nodes, the interpolant at a query @f$x@f$ is
 * @f[
 *   p(x) = \frac{\sum_i \tfrac{w_i}{x - x_i}\, f_i}
 *               {\sum_i \tfrac{w_i}{x - x_i}}.
 * @f]
 * The weights cost @f$O(n^2)@f$, the formula @f$O(n)@f$. An instance constructed with the weights
 * of a node set is valid for exactly these nodes; a default-constructed one computes them in every
 * call from the given nodes.
 */
class BarycentricFormula : public InterpolationMethod {
 public:
  /// @brief Formula for any nodes: computes the weights in every call.
  BarycentricFormula() = default;

  /**
   * @brief Formula for one node set with its precomputed weights.
   * @param weights Weights of the nodes (@c tools::barycentricFormulaWeights); not null.
   */
  explicit BarycentricFormula(std::shared_ptr<const std::vector<double>> weights);

  /**
   * @brief Evaluates the 1D interpolant at @p pos (scalar formula).
   * @param pos    Evaluation position.
   * @param nodes  1D node positions (size @c n).
   * @param values Values at the corresponding nodes (size @c n).
   * @return Interpolated value at @p pos.
   */
  double interpolate(const double pos, std::span<const double> nodes,
                     std::span<const double> values) const override;

  /**
   * @brief Evaluates the 1D interpolants of m outputs at @p pos: the factors of the nodes are
   * computed once, then the outputs one after the other with the operations of the scalar
   * formula.
   *
   * @param pos      Evaluation position.
   * @param nodes    1D node positions (size @c n).
   * @param values   m values per node, node-major (@c values[i * m + k]; size @c n * m).
   * @param nOutputs Number of outputs m.
   * @param out      Output: the m interpolated values.
   */
  void interpolate(const double pos, std::span<const double> nodes, std::span<const double> values,
                   size_t nOutputs, std::span<double> out) const override;

  /**
   * @brief Computes the weights of the values at @p pos (the Lagrange basis polynomials) in one
   * pass: the factors @f$w_i / (pos - x_i)@f$ of the formula, each divided by their sum.
   * @param pos   Evaluation position.
   * @param nodes 1D node positions (size @c n).
   * @param out   Output: the n weights.
   */
  void basisValues(const double pos, std::span<const double> nodes,
                   std::span<double> out) const override;

 private:
  /**
   * @brief Returns the weights of @p nodes: the precomputed ones, else computes them into
   * @p computed.
   * @param nodes    1D node positions.
   * @param computed Storage of computed weights (must outlive the use of the result).
   * @return View of the n weights.
   */
  std::span<const double> weightsOf(std::span<const double> nodes,
                                    std::vector<double>& computed) const;

  /**
   * @brief Evaluates the barycentric formula (no trivial case).
   * @param pos    Evaluation position.
   * @param nodes  1D node positions.
   * @param values Values at the nodes.
   * @return Interpolated value.
   */
  double evaluateFormula(const double pos, std::span<const double> nodes,
                         std::span<const double> values) const;

  /// Weights of the node set of this instance; null: computed in every call.
  std::shared_ptr<const std::vector<double>> weights_;
};

}  // namespace global_interpolation

}  // namespace combigrid
}  // namespace sgpp
