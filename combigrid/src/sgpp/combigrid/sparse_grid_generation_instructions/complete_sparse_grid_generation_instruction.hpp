// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file complete_sparse_grid_generation_instruction.hpp
 * @brief Generation instruction of the complete (regular) combination-technique sparse grid of a
 * maximum level.
 */
#pragma once

#include <cstddef>
#include <sgpp/combigrid/multiindices/ct_coeff_mi_closure.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/type_defs.hpp>

namespace sgpp {
namespace combigrid {

/**
 * @brief Generation instruction of the complete sparse grid of maximum level @f$L@f$: the level
 * multi-indices @f$\vec\ell@f$ with @f$\|\vec\ell\|_1 \le L@f$.
 *
 * The coefficients of the standard combination technique are known in closed form,
 * @f$c_{\vec\ell} = (-1)^{L-\|\vec\ell\|_1}\,\binom{d-1}{L-\|\vec\ell\|_1}@f$ (0 for
 * @f$\|\vec\ell\|_1 < L-d+1@f$): with the @c RegularCTCoeffStrategy (the default; exact type)
 * the generation hands them to the closure, which takes them over without lookups; any other
 * strategy computes its own.
 */
class CompleteSGGenInstr : public SGGenInstr {
 public:
  /**
   * @brief Constructs the generator.
   * @param maxLvl Maximum @f$\ell_1@f$ norm of the generated level multi-indices.
   * @param nDim   Spatial dimensionality.
   */
  CompleteSGGenInstr(LvlType maxLvl, size_t nDim);

  /// @brief Updates the maximum @f$\ell_1@f$ level.
  void setMaxLvl(LvlType maxLvl);

  /**
   * @brief Returns the multi-indices with @f$\|\vec\ell\|_1 \le L@f$ (by increasing
   * @f$\|\vec\ell\|_1@f$) with their coefficients: the closed forms for a strategy of the
   * standard combination technique (see @c SGGenInstr).
   */
  CTCoeffMIClosure genCTCoeffMIClosure() const override;

  /**
   * @brief Equal if @p other is a @c CompleteSGGenInstr with equal core attributes and the same
   * maximum level (see @c SGGenInstr::operator==).
   */
  bool operator==(const SGGenInstr& other) const override;

 private:
  LvlType maxLvl;  ///< Maximum @f$\ell_1@f$ level used by this generator.
};

}  // namespace combigrid
}  // namespace sgpp
