// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file first_type_chebyshev_nodes.hpp
 * @brief Chebyshev nodes of the first kind (Gauss-Chebyshev nodes).
 */
#pragma once

#include <sgpp/combigrid/node_families/node_family_base.hpp>
#include <span>

namespace sgpp {
namespace combigrid {

/**
 * @brief Chebyshev nodes of the first kind, mapped to @f$[0,1]@f$.
 *
 * The @f$n@f$ inner nodes are
 * @f$x_i = \tfrac12(1 - \cos(\tfrac{(2i+1)\pi}{2n}))@f$, the roots of the
 * @f$n@f$-th Chebyshev polynomial of the first kind shifted onto the
 * unit interval. These nodes are not nested across different @c nNodes.
 */
class FirstTypeChebyshevNodes : public NodeFamilyBase {
 public:
  // The overloads of the base class (DataVector / out-of-place variants)
  using NodeFamilyBase::genDeltaNodesWithoutBoundary;
  using NodeFamilyBase::genNodesWithoutBoundary;

  /**************
  Node generation
  **************/
  /// @copydoc NodeFamilyBase::genNodesWithoutBoundary(GPCntType, std::span<double>) const
  void genNodesWithoutBoundary(GPCntType nNodes, std::span<double> out) const override;

  /**
   * @brief Delta nodes (@ref NodeFamilyBase::genDeltaNodesWithoutBoundary) of the trivially nested
   * pairs only: all nodes for an empty coarser set (m = 0), none for m = n.
   * @throws std::invalid_argument for every other pair (the nested pairs n = (2k + 1) m, e.g.
   * a tripling growth, are not supported).
   */
  void genDeltaNodesWithoutBoundary(GPCntType nInnerNodes, GPCntType nInnerNodesOfCoarserSet,
                                    std::span<double> out) const override;

  /******
  Getters
  ******/
  /**
   * @brief Returns the interpolatory rule on the nodes
   * (@c quadrature_rules::FirstTypeChebyshevQuadRule): Fejér's first rule without the boundary
   * nodes, the interpolatory rule on 0, the inner nodes and 1 with them.
   */
  QuadRule getQuadRule() const override;

  /// @brief Returns the barycentric formula with closed-form weights
  /// (@c global_interpolation::FirstTypeChebyshevBarycentricFormula).
  InterpolationMethod getInterpolationMethod() const override;

  /// @copydoc NodeFamilyBase::isNested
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
  /// @brief Whether @p other is exactly of the class @c FirstTypeChebyshevNodes, too (not of a
  /// derived one).
  bool operator==(const NodeFamilyBase& other) const override;
};

}  // namespace combigrid
}  // namespace sgpp
