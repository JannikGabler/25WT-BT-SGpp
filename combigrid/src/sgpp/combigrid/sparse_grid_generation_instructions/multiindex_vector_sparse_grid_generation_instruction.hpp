// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file multiindex_vector_sparse_grid_generation_instruction.hpp
 * @brief Generation instruction of a sparse grid with an externally supplied set of level
 * multi-indices.
 */
#pragma once

#include <sgpp/combigrid/multiindices/ct_coeff_mi_closure.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/type_defs.hpp>

namespace sgpp {
namespace combigrid {

/**
 * @brief Generation instruction of the sparse grid of a user-supplied multi-index set: its
 * downwards closure with the coefficients computed by the closure's strategy.
 *
 * Useful when the level multi-indices come from an external algorithm (e.g. an adaptive
 * refinement loop). The input may contain dominated multi-indices and duplicates; only its
 * downwards closure matters.
 *
 * @warning The instruction stores a reference to @c miVec. The caller must keep that vector alive
 * for as long as this instruction is in use. A sparse grid built from the instruction does not
 * depend on either of them after its construction (it copies only the @c SGCoreAttributes).
 */
class MIVecSGGenInstr : public SGGenInstr {
 public:
  /**
   * @brief Constructs the instruction wrapping the given multi-index set.
   * @param miVec Level multi-indices (referenced, not copied).
   */
  MIVecSGGenInstr(const LvlMIVec& miVec);

  /**
   * @brief Returns the downwards closure of the multi-indices (@c MIVec::downwardsClosure, in its
   * colexicographic order) with the coefficients computed by the strategy (for the default
   * @c RegularCTCoeffStrategy: its batch computation).
   */
  CTCoeffMIClosure genCTCoeffMIClosure() const override;

  /**
   * @brief Equal if @p other is a @c MIVecSGGenInstr with equal core attributes whose referenced
   * multi-index vector has the same downwards closure (see @c SGGenInstr::operator==).
   *
   * The generated multi-indices depend only on that closure (it is enumerated in a canonical
   * order), so equal instructions generate the same sparse grid: the order of the input, duplicates
   * and dominated multi-indices do not matter.
   *
   * @note Cost: @c O(nMI * nDim) if both vectors are the same object or contain the same
   * multi-indices in the same order; otherwise both downwards closures are generated (as by the
   * generation of the grid) and compared.
   */
  bool operator==(const SGGenInstr& other) const override;

 private:
  const LvlMIVec& miVecRef;  ///< Externally owned level multi-indices.
};

}  // namespace combigrid
}  // namespace sgpp
