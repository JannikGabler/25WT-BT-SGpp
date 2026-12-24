// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file regular_ct_coeff_strategy.hpp
 * @brief The coefficients of the standard combination technique, updated incrementally on
 * insertion (the default strategy of a @c CTCoeffMIClosure).
 */
#pragma once

#include <cstddef>
#include <sgpp/combigrid/ct_coeff_strategies/ct_coeff_strategy_base.hpp>
#include <sgpp/combigrid/multiindices/mi_downwards_closure.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <vector>

namespace sgpp {
namespace combigrid {

/**
 * @brief Coefficients of the standard combination technique on a downwards-closed set @f$I@f$:
 * @f$c_{\vec{\ell}} = \sum_{\vec{z} \in \{0,1\}^d,\ \vec{\ell}+\vec{z} \in I} (-1)^{|\vec{z}|_1}@f$
 *
 * - Insertion of @f$\vec{\ell}@f$ (@ref inserted): @f$c_{\vec{\ell}-\vec{z}} \mathrel{+}=
 *   (-1)^{|\vec{z}|_1}@f$ over its backward box (@f$\vec{z} \le \mathrm{supp}(\vec{\ell})@f$,
 *   @f$2^{\mathrm{nnz}}@f$ entries, @c tools::mi::forEachInBackwardBox).
 * - Batch (@ref compute): d sweeps over the set, one forward lookup per multi-index and sweep
 *   (dimensions in which every level is 0 are skipped).
 */
class RegularCTCoeffStrategy : public CTCoeffStrategyBase {
 public:
  void compute(const MIDownwardsClosure& closure,
               std::vector<CTCoeffType>& coefficients) const override;
  bool inserted(const MIDownwardsClosure& closure, size_t idx,
                std::span<CTCoeffType> coefficients) const override;

  /// @brief Equal to every object of exactly this class. An object of a subclass equals only
  /// itself, unless the subclass overrides the operator.
  bool operator==(const CTCoeffStrategyBase& other) const override;
};

}  // namespace combigrid
}  // namespace sgpp
