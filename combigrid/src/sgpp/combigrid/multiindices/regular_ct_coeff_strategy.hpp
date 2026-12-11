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
#include <memory>
#include <sgpp/combigrid/multiindices/ct_coeff_strategy.hpp>
#include <sgpp/combigrid/multiindices/mi_downwards_closure.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <vector>

namespace sgpp {
namespace combigrid {

/**
 * @brief Coefficients of the standard combination technique on a downwards-closed set @f$I@f$:
 * @f$c_{\vec{\ell}} = \sum_{\vec{z} \in \{0,1\}^d,\ \vec{\ell}+\vec{z} \in I} (-1)^{|\vec{z}|_1}@f$
 * (equal to @c tools::computeCTCoeffs of the set).
 *
 * - Insertion of @f$\vec{\ell}@f$ (@ref inserted): @f$c_{\vec{\ell}-\vec{z}} \mathrel{+}=
 *   (-1)^{|\vec{z}|_1}@f$ over its backward box (@f$\vec{z} \le \mathrm{supp}(\vec{\ell})@f$,
 *   @f$2^{\mathrm{nnz}}@f$ entries, visited in Gray-code order: one component changes per step,
 *   so every hash is O(1) from the previous one).
 * - Batch (@ref compute): d sweeps over the set, one forward lookup per multi-index and sweep
 *   (dimensions in which every level is 0 are skipped).
 * - Initialization from known coefficients (@ref initialize): taken over as they are.
 */
class RegularCTCoeffStrategy : public CTCoeffStrategy {
 public:
  void initialize(const MIDownwardsClosure& closure,
                  std::vector<CTCoeffType> coefficients) override;
  void compute(const MIDownwardsClosure& closure) override;
  void inserted(const MIDownwardsClosure& closure, size_t idx) override;
  void permute(std::span<const size_t> order) override;
  std::span<const CTCoeffType> coefficients(const MIDownwardsClosure& closure) override;
  size_t memoryBytes() const noexcept override;
  std::unique_ptr<CTCoeffStrategy> clone() const override;
  std::unique_ptr<CTCoeffStrategy> cloneWithoutState() const override;

 private:
  /// @brief Writes the dimensions of the non-zero components of @p mi into @ref support_.
  void collectSupport(LvlMIView mi);

  /// @brief Adds @f$(-1)^{|\vec{z}|_1}@f$ to the coefficients of the backward box of @p idx
  /// without @p idx itself (needs @ref support_ of @p idx).
  void addToBackwardBox(const MIDownwardsClosure& closure, size_t idx);

  std::vector<CTCoeffType> coefficients_;  ///< Per multi-index: its coefficient.
  std::vector<LvlType> probe_;             ///< Scratch: a member of the backward box.
  std::vector<size_t> support_;            ///< Scratch: the non-zero dimensions.
};

}  // namespace combigrid
}  // namespace sgpp
