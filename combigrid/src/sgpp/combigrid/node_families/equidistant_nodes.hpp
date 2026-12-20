// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file equidistant_nodes.hpp
 * @brief Equidistant 1D node generator on @f$[0,1]@f$.
 */
#pragma once

#include <memory>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/getters/barycentric_formula_getter.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/getters/simpson_quadrature_rule_getter.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/getters/trapezoidal_quadrature_rule_getter.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/quadrature_rule.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>

namespace sgpp {
namespace combigrid {

/**
 * @brief Concrete @c NodeFamily implementations.
 */
namespace node_families {

/**
 * @brief Equidistant nodes on @f$[0,1]@f$.
 *
 * The @f$n@f$ inner nodes are placed at @f$x_i = (i+1)/(n+1)@f$. The
 * default 1D quadrature rule is composite Simpson when @c nNodes is odd
 * and composite trapezoidal otherwise, with and without the boundary nodes
 * (@c quadrature_rules::SimpsonQuadRule, @c quadrature_rules::TrapezoidalQuadRule:
 * the integral of the piecewise quadratic resp. linear interpolant; not of the
 * global polynomial interpolant, whose open / closed Newton-Cotes rules are
 * unstable for many nodes). The default 1D interpolation
 * method is the generic barycentric Lagrange formula.
 */
class EquidistantNodes : public NodeFamily {
 public:
  // The overloads of the base class (DataVector / out-of-place variants)
  using NodeFamily::genDeltaNodesWithoutBoundary;
  using NodeFamily::genNodesWithoutBoundary;

  /**************
  Node generation
  **************/
  /// @copydoc NodeFamily::genNodesWithoutBoundary(GPCntType, std::span<double>) const
  void genNodesWithoutBoundary(GPCntType nNodes, std::span<double> out) const override;

  /**
   * @brief Delta nodes (@ref NodeFamily::genDeltaNodesWithoutBoundary): the set of m inner nodes
   * is a subset of the set of n iff (m + 1) divides (n + 1); the delta nodes are the
   * @f$j/(n+1)@f$ whose index j is no multiple of (n + 1) / (m + 1).
   * @throws std::invalid_argument if the sets are not nested.
   */
  void genDeltaNodesWithoutBoundary(GPCntType nInnerNodes, GPCntType nInnerNodesOfCoarserSet,
                                    std::span<double> out) const override;

  /******
  Getters
  ******/
  /// @copydoc NodeFamily::getQuadRule
  QuadRule* getQuadRule(GPCntType nNodes, bool includeBoundary) const override;

  /// @copydoc NodeFamily::getInterpolationMethod
  std::shared_ptr<const InterpolationMethod> getInterpolationMethod(
      GPCntType nNodes, bool includeBoundary) const override;

  /// @copydoc NodeFamily::isNested
  bool isNested(Lvl2GPCntFunc lvl2GPCntFunc) const override;

  /********
  Utilities
  ********/
  /**
   * TODO: Document
   */
  NodeIdxLvlMapFunc getNodeIdxMapBetweenLvls(Lvl2GPCntFunc lvl2GPCntFunc) const override;

  /**
   * TODO: Document
   */
  NodeIdxLvlMapFunc getNodeIdxMapFromDeltaTGLvlToRegularLvl(
      Lvl2GPCntFunc lvl2GPCntFunc) const override;

  /********
  Operators
  ********/
  /// @copydoc NodeFamily::operator==(const NodeFamily&) const
  bool operator==(const NodeFamily& other) const override;
};

}  // namespace node_families

}  // namespace combigrid
}  // namespace sgpp
