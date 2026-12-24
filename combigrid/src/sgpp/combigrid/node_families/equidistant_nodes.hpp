// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file equidistant_nodes.hpp
 * @brief Equidistant 1D node generator on @f$[0,1]@f$.
 */
#pragma once

#include <optional>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/node_families/node_family_base.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/quadrature_rule.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <vector>

namespace sgpp {
namespace combigrid {

/**
 * @brief Equidistant nodes on @f$[0,1]@f$.
 *
 * The @f$n@f$ inner nodes are placed at @f$x_i = (i+1)/(n+1)@f$. The
 * default 1D quadrature rule is composite Simpson when @c nNodes is odd
 * and composite trapezoidal otherwise, with and without the boundary nodes
 * (@c quadrature_rules::EquidistantQuadRule:
 * the integral of the piecewise quadratic resp. linear interpolant; not of the
 * global polynomial interpolant, whose open / closed Newton-Cotes rules are
 * unstable for many nodes). The default 1D interpolation
 * method is the barycentric formula for any nodes (the default of @c NodeFamilyBase).
 */
class EquidistantNodes : public NodeFamilyBase {
 public:
  // The overloads of the base class (DataVector / out-of-place variants)
  using NodeFamilyBase::genDeltaNodes;
  using NodeFamilyBase::genInnerNodes;

  /**************
  Node generation
  **************/
  /// @copydoc NodeFamilyBase::genInnerNodes(std::span<double>) const
  void genInnerNodes(std::span<double> out) const override;

  /**
   * @brief Delta nodes (@ref NodeFamilyBase::genDeltaNodes): the set of m inner
   * nodes is a subset of the set of n iff (m + 1) divides (n + 1); the delta nodes are the
   * @f$j/(n+1)@f$ whose index j is no multiple of (n + 1) / (m + 1).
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

  /******
  Getters
  ******/
  /// @brief Returns the composite Simpson / trapezoidal rule
  /// (@c quadrature_rules::EquidistantQuadRule).
  QuadRule getQuadRule() const override;

  /********
  Operators
  ********/
  /// @brief Whether @p other is exactly of the class @c EquidistantNodes, too (not of a derived
  /// one).
  bool operator==(const NodeFamilyBase& other) const override;
};

}  // namespace combigrid
}  // namespace sgpp
