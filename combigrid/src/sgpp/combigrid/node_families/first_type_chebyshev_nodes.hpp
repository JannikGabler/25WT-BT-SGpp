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
 * unit interval. The set of m nodes is a subset of the set of n iff n / m is an odd integer (e.g.
 * for the counts 1, 3, 9, 27, ...); so the nodes are not nested for the built-in growths.
 */
class FirstTypeChebyshevNodes : public NodeFamilyBase {
 public:
  // The overload of the base class (out-of-place variant)
  using NodeFamilyBase::genInnerNodes;

  /**************
  Node generation
  **************/
  /// @copydoc NodeFamilyBase::genInnerNodes(std::span<double>) const
  void genInnerNodes(std::span<double> out) const override;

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

  /********
  Operators
  ********/
  /// @brief Whether @p other is exactly of the class @c FirstTypeChebyshevNodes, too (not of a
  /// derived one).
  bool operator==(const NodeFamilyBase& other) const override;
};

}  // namespace combigrid
}  // namespace sgpp
