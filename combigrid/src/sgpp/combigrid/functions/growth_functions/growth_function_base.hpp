// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file growth_function_base.hpp
 * @brief Interface of the growth functions, the number of 1D nodes per level (used through their
 * handle @c GrowthFunction).
 */
#pragma once

#include <sgpp/combigrid/type_defs.hpp>

namespace sgpp {
namespace combigrid {

/**
 * @brief A growth function: the number of inner nodes @f$n(\ell)@f$ of every 1D level
 * @f$\ell = 0, 1, 2, \ldots@f$ (without the boundary nodes 0 and 1).
 *
 * Built-in: @c DoublingGrowth (the default) and @c LinearGrowth. Growth functions are passed and
 * stored as @c GrowthFunction, a handle used like a value:
 * @c genInstr.setGrowthFunction(LinearGrowth(1, 2)).
 *
 * - Derive from this class to add a growth (C++ only): the counts and the comparison.
 * - The counts should not decrease. Equal counts of consecutive levels are fine.
 * - A growth is immutable and its functions may be called concurrently. Parameters are fixed when
 *   the object is created.
 * - Whether levels include the boundary nodes is not up to the growth, but to the boundary level
 *   offset (@c SGCoreAttributes::getBoundaryLevelOffset); they come on top of @f$n(\ell)@f$.
 *
 * @note A @c DeltasSparseGrid needs nested nodes: whether they are depends on the growth and the
 * node family together (see there). A @c SparseGrid takes every combination.
 *
 * @code
 * // 1, 1, 3, 7, ...: with boundary level offset 1 the usual 1, 3, 5, 9, ... Clenshaw-Curtis points
 * class StandardClenshawCurtisGrowth : public GrowthFunctionBase {
 *  public:
 *   GPCntType nInnerNodes(LvlType lvl) const override { return lvl == 0 ? 1 : (1u << lvl) - 1; }
 *   bool operator==(const GrowthFunctionBase& other) const override {
 *     return typeid(*this) == typeid(other);
 *   }
 * };
 * @endcode
 */
class GrowthFunctionBase {
 public:
  virtual ~GrowthFunctionBase() = default;

  /**
   * @brief Returns the number of inner nodes of level @p lvl.
   * @param lvl 1D level (0-based).
   * @return The count, without the boundary nodes 0 and 1.
   */
  virtual GPCntType nInnerNodes(LvlType lvl) const = 0;

  /**
   * @brief Whether both are the same growth, i.e. have the same counts on every level (used by
   * @c == of @c GrowthFunction).
   *
   * An implementation has to compare the class of @p other and every parameter. If a parameter
   * cannot be compared, return @c this @c == @c &other: then only copies of one handle are equal.
   *
   * @note Not @c = @c default: a defaulted operator compares the base classes with this one again
   * (endless recursion). Compare handles or references to @c GrowthFunctionBase: for two objects of
   * a derived class, compilers warn that the operands may be swapped (C++20).
   *
   * @param other Other growth function.
   * @return Whether both are the same growth.
   */
  virtual bool operator==(const GrowthFunctionBase& other) const = 0;
};

}  // namespace combigrid
}  // namespace sgpp
