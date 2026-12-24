// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file doubling_growth.hpp
 * @brief Doubling growth: @f$2^{\ell + 1} - 1@f$ inner nodes on level @f$\ell@f$.
 */
#pragma once

#include <sgpp/combigrid/functions/growth_functions/growth_function_base.hpp>
#include <sgpp/combigrid/type_defs.hpp>

namespace sgpp {
namespace combigrid {

/**
 * @brief Doubling growth: @f$n(\ell) = 2^{\ell + 1} - 1@f$ inner nodes, i.e. 1, 3, 7, 15, ...
 *
 * Every level halves the distance of equidistant nodes. Equidistant and Clenshaw-Curtis nodes are
 * nested for this growth, first-type Chebyshev nodes are not. Levels up to 31 have a count that
 * fits into a 32 bit @c GPCntType.
 */
class DoublingGrowth final : public GrowthFunctionBase {
 public:
  /// @brief Returns @f$2^{\ell + 1} - 1@f$ for @f$\ell@f$ = @p lvl.
  GPCntType nInnerNodes(LvlType lvl) const override;

  /// @brief Whether @p other is a @c DoublingGrowth, too.
  bool operator==(const GrowthFunctionBase& other) const override;
};

}  // namespace combigrid
}  // namespace sgpp
