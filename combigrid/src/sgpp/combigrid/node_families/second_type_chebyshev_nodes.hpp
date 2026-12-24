// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file second_type_chebyshev_nodes.hpp
 * @brief Chebyshev nodes of the second kind (Clenshaw-Curtis-style).
 */
#pragma once

#include <optional>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/base/exception/not_implemented_exception.hpp>
#include <sgpp/combigrid/node_families/node_family_base.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <vector>

namespace sgpp {
namespace combigrid {

/**
 * @brief Chebyshev nodes of the second kind on @f$[0,1]@f$ (also known as
 * Chebyshev-Lobatto / extrema nodes, and as @c ClenshawCurtisNodes).
 *
 * The matching 1D quadrature is Clenshaw-Curtis with the boundary nodes and Fejér's second rule
 * without them (@c quadrature_rules::SecondTypeChebyshevQuadRule; both the integral of the
 * polynomial interpolant). The matching interpolation method is the barycentric formula with
 * closed-form weights for both node sets (@c
 * global_interpolation::SecondTypeChebyshevBarycentricFormula).
 */
class SecondTypeChebyshevNodes : public NodeFamilyBase {
 public:
  // The overloads of the base class (DataVector / out-of-place variants)
  using NodeFamilyBase::genDeltaNodes;
  using NodeFamilyBase::genInnerNodes;

  /// @name Node generation
  /// @{

  /// @copydoc NodeFamilyBase::genInnerNodes(std::span<double>) const
  void genInnerNodes(std::span<double> out) const override;

  /**
   * @brief Delta nodes (@ref NodeFamilyBase::genDeltaNodes): the set of m inner
   * nodes is a subset of the set of n iff (m + 1) divides (n + 1); the delta nodes are those whose
   * index is no multiple of (n + 1) / (m + 1).
   * @throws std::invalid_argument if the sets are not nested.
   */
  void genDeltaNodes(GPCntType nInnerNodes, GPCntType nInnerNodesOfCoarserSet,
                     std::span<double> out) const override;

  /**
   * @brief Positions of the coarser nodes in the finer set
   * (@ref NodeFamilyBase::positionsInFinerSet), from the counts only: nested iff (m + 1) divides
   * (n + 1), m = @p nInnerNodes, n = @p nInnerNodesOfFinerSet; the node with the 0-based index i
   * is at position (i + 1) (n + 1) / (m + 1) - 1.
   */
  std::optional<std::vector<GPCntType>> positionsInFinerSet(
      GPCntType nInnerNodes, GPCntType nInnerNodesOfFinerSet) const override;

  /// @}

  /// @name Getters
  /// @{

  /// @brief Returns Clenshaw-Curtis quadrature with the boundary nodes and Fejér's second rule
  /// without them (@c quadrature_rules::SecondTypeChebyshevQuadRule).
  QuadRule getQuadRule() const override;

  /// @brief Returns the barycentric formula with closed-form weights, with and without the boundary
  /// nodes (@c global_interpolation::SecondTypeChebyshevBarycentricFormula).
  InterpolationMethod getInterpolationMethod() const override;

  /// @}

  /// @name Operators
  /// @{

  /// @brief Whether @p other is exactly of the class @c SecondTypeChebyshevNodes, too (not of a
  /// derived one).
  bool operator==(const NodeFamilyBase& other) const override;

  /// @}
};

}  // namespace combigrid
}  // namespace sgpp
