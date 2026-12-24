// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file linear_growth.hpp
 * @brief Linear growth: a constant number of further inner nodes per level.
 */
#pragma once

#include <sgpp/combigrid/functions/growth_functions/growth_function_base.hpp>
#include <sgpp/combigrid/type_defs.hpp>

namespace sgpp {
namespace combigrid {

/**
 * @brief Linear growth: @f$n(\ell) = \mathrm{first} + \mathrm{step} \cdot \ell@f$ inner nodes.
 *
 * The default, 1, 2, 3, ..., is the slowest growth that adds a node on every level.
 *
 * @note No built-in node family is nested for it (@p step > 0, more than a few levels), so it is
 * for the @c SparseGrid.
 */
class LinearGrowth final : public GrowthFunctionBase {
 public:
  /**
   * @brief Constructs the growth.
   * @param first Number of inner nodes of level 0.
   * @param step  Number of further inner nodes per level.
   */
  explicit LinearGrowth(GPCntType first = 1, GPCntType step = 1);

  /// @brief Returns @f$\mathrm{first} + \mathrm{step} \cdot \ell@f$ for @f$\ell@f$ = @p lvl.
  GPCntType nInnerNodes(LvlType lvl) const override;

  /// @brief Whether @p other is a @c LinearGrowth with the same parameters.
  bool operator==(const GrowthFunctionBase& other) const override;

 private:
  GPCntType first_;  ///< Number of inner nodes of level 0.
  GPCntType step_;   ///< Number of further inner nodes per level.
};

}  // namespace combigrid
}  // namespace sgpp
