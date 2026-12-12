// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file multiindex_vector_sparse_grid_generation_instruction.hpp
 * @brief Generation instruction of a sparse grid with a user-supplied set of level multi-indices
 * (owned as its downwards closure).
 */
#pragma once

#include <sgpp/combigrid/multiindices/ct_coeff_mi_closure.hpp>
#include <sgpp/combigrid/multiindices/mi_downwards_closure.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/type_defs.hpp>

namespace sgpp {
namespace combigrid {

/**
 * @brief Generation instruction of the sparse grid of a user-supplied multi-index set: its
 * downwards closure with the coefficients computed by the closure's strategy.
 *
 * Useful when the level multi-indices come from an external algorithm (e.g. an adaptive
 * refinement loop). The instruction owns the downwards closure of the set (an
 * @c MIDownwardsClosure with its lookup index, built at construction); every
 * @ref genCTCoeffMIClosure copies it into the grid's closure (no rehash). Constructed from an
 * @c LvlMIVec, the input may contain dominated multi-indices and duplicates (only its downwards
 * closure matters); the instruction takes its storage.
 *
 * @code
 * MIVecSGGenInstr genInstr(LvlMIVec{{3, 0}, {1, 2}});  // closure: 9 multi-indices
 * genInstr.setNodeFamily(getClenshawCurtisNodes());
 * const SparseGrid grid(genInstr);
 * @endcode
 */
class MIVecSGGenInstr : public SGGenInstr {
 public:
  /**
   * @brief Constructs the instruction of the downwards closure of @p miVec (@c MIDownwardsClosure
   * closes it: the distinct multi-indices of @p miVec, then the missing backward neighbours).
   * @param miVec Level multi-indices (any set; its storage is taken: pass an rvalue to avoid a
   *              copy).
   */
  explicit MIVecSGGenInstr(LvlMIVec miVec);

  /**
   * @brief Constructs the instruction of the downwards-closed set @p closure.
   * @param closure The set (moved in; its index is built here unless it is built already).
   */
  explicit MIVecSGGenInstr(MIDownwardsClosure closure);

  /**
   * @brief Returns the closure of the instruction (a copy of its set, in the closure's order:
   * the input's distinct multi-indices, then the added backward neighbours) with the
   * coefficients computed by the strategy (for the default @c RegularCTCoeffStrategy: its batch
   * computation).
   */
  CTCoeffMIClosure genCTCoeffMIClosure() const override;

  /**
   * @brief Equal if @p other is a @c MIVecSGGenInstr with equal core attributes and the same
   * downwards closure (as sets: the order of the multi-indices does not matter; see
   * @c SGGenInstr::operator==).
   *
   * The grid of an instruction depends only on its set (the grid sorts its tensor grids into a
   * canonical order), so equal instructions generate the same sparse grid.
   *
   * @note Cost: @c O(nMI * nDim) (one hash lookup per multi-index).
   */
  bool operator==(const SGGenInstr& other) const override;

 private:
  MIDownwardsClosure closure_;  ///< The downwards-closed set, with its index built.
};

}  // namespace combigrid
}  // namespace sgpp
