// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file second_type_chebyshev_nodes.hpp
 * @brief Chebyshev nodes of the second kind (Clenshaw-Curtis-style).
 */
#pragma once

#include <memory>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/base/exception/not_implemented_exception.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/getters/optimized_barycentric_formula_getter.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/getters/clenshaw_curtis_quadrature_rule_getter.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/getters/fejer_second_quadrature_rule_getter.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>

namespace sgpp {
namespace combigrid {

namespace node_families {

/**
 * @brief Chebyshev nodes of the second kind on @f$[0,1]@f$ (also known as
 * Chebyshev-Lobatto / extrema nodes).
 *
 * The matching 1D quadrature is Clenshaw-Curtis with the boundary nodes and
 * Fejér's second rule without them (@c quadrature_rules::ClenshawCurtisQuadRule /
 * @c quadrature_rules::FejerSecondQuadRule; both the integral of the polynomial
 * interpolant). The matching interpolation method is the barycentric Lagrange formula: with
 * closed-form weights for node sets with the boundary nodes, with computed ones without them.
 */
class SecondTypeChebyshevNodes : public NodeFamily {
 public:
  // The overloads of the base class (DataVector / out-of-place variants)
  using NodeFamily::genDeltaNodesWithoutBoundary;
  using NodeFamily::genNodesWithoutBoundary;

  /// @name Node generation
  /// @{

  /// @copydoc NodeFamily::genNodesWithoutBoundary(GPCntType, std::span<double>) const
  void genNodesWithoutBoundary(GPCntType nNodes, std::span<double> out) const override;

  /**
   * @brief Delta nodes (@ref NodeFamily::genDeltaNodesWithoutBoundary): the set of m inner nodes
   * is a subset of the set of n iff (m + 1) divides (n + 1); the delta nodes are those whose
   * index is no multiple of (n + 1) / (m + 1).
   * @throws std::invalid_argument if the sets are not nested.
   */
  void genDeltaNodesWithoutBoundary(GPCntType nInnerNodes, GPCntType nInnerNodesOfCoarserSet,
                                    std::span<double> out) const override;

  /// @}

  /// @name Getters
  /// @{

  /// @copydoc NodeFamily::getQuadRule
  QuadRule* getQuadRule(GPCntType nNodes, bool includeBoundary) const override;

  /**
   * @brief Interpolation method of the nodes (@ref NodeFamily::getInterpolationMethod): with the
   * boundary nodes the formula with closed-form weights (@c getOptBarycentricFormula), without
   * them the generic one, whose weights are computed once per node set (@f$O(n^2)@f$) and cached
   * (@c BarycentricWeightCache).
   */
  std::shared_ptr<const InterpolationMethod> getInterpolationMethod(
      GPCntType nNodes, bool includeBoundary) const override;

  /// @copydoc NodeFamily::isNested
  bool isNested(Lvl2GPCntFunc lvl2GPCntFunc) const override;

  /// @}

  /// @name Utilities
  /// @{

  /**
   * TODO: Document
   */
  NodeIdxLvlMapFunc getNodeIdxMapBetweenLvls(Lvl2GPCntFunc lvl2GPCntFunc) const override;

  /**
   * TODO: Document
   */
  NodeIdxLvlMapFunc getNodeIdxMapFromDeltaTGLvlToRegularLvl(
      Lvl2GPCntFunc lvl2GPCntFunc) const override;

  /// @}

  /// @name Operators
  /// @{

  /// @copydoc NodeFamily::operator==(const NodeFamily&) const
  bool operator==(const NodeFamily& other) const override;

  /// @}
};

}  // namespace node_families

}  // namespace combigrid
}  // namespace sgpp
