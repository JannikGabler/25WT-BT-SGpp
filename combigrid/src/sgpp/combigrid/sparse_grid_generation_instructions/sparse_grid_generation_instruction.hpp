// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file sparse_grid_generation_instruction.hpp
 * @brief Abstract base class of the sparse-grid generation instructions.
 */
#pragma once

#include <cstddef>
#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <sgpp/combigrid/multiindices/ct_coeff_mi_closure.hpp>

namespace sgpp {
namespace combigrid {

/**
 * @brief Abstract base class of the generation instructions of combination-technique sparse
 * grids: the core attributes plus a recipe for the level multi-indices.
 *
 * A concrete instruction (e.g. @c CompleteSGGenInstr, @c MIVecSGGenInstr) generates the downwards
 * closure of its level multi-indices with their combination coefficients
 * (@ref genCTCoeffMIClosure): what a sparse grid stores. The grid-defining attributes and their
 * setters, including the strategy of the coefficients, are inherited from @c SGCoreAttributes; a
 * sparse grid built from an instruction stores a copy of that part only.
 */
class SGGenInstr : public SGCoreAttributes {
 public:
  /**
   * @brief Constructs a generator for an @p nDim -dimensional sparse grid.
   *
   * The core attributes are in their default state (see
   * @ref SGCoreAttributes::SGCoreAttributes).
   *
   * @param nDim Spatial dimensionality.
   */
  explicit SGGenInstr(size_t nDim) : SGCoreAttributes(nDim) {}

  /**
   * @brief Generates the downwards closure of the level multi-indices with their combination
   * coefficients: what a sparse grid stores (@c SparseGridBase).
   *
   * The closure uses the CT coefficient strategy specified in the core attributes. The strategy
   * computes the coefficients, unless the instruction knows them in closed form and hands them over
   * (e.g. @c CompleteSGGenInstr for @c RegularCTCoeffStrategy). The order of the multi-indices is
   * the instruction's; a grid sorts them into its own order.
   *
   * @return The closure with its coefficients.
   */
  virtual CTCoeffMIClosure genCTCoeffMIClosure() const = 0;

  /**
   * @brief Returns whether both instructions generate the same sparse grid by the same recipe:
   * the same concrete class, equal core attributes (@c SGCoreAttributes::operator==) and equal
   * members of the concrete class (its multi-index recipe).
   *
   * Pure virtual: every concrete instruction defines its equality (a subclass without it stays
   * abstract and cannot be instantiated), so two instructions are never considered equal because of
   * their core attributes alone. Works through base-class references. An implementation returns
   * @c false unless @p other has exactly its dynamic type (<tt>typeid</tt>, not
   * <tt>dynamic_cast</tt>: otherwise a comparison with an object of a further subclass would not be
   * symmetric), and compares the core attributes with @c SGCoreAttributes::operator==.
   *
   * @param other Instruction to compare with.
   * @return @c true if equal.
   */
  virtual bool operator==(const SGGenInstr& other) const = 0;
};

}  // namespace combigrid
}  // namespace sgpp
