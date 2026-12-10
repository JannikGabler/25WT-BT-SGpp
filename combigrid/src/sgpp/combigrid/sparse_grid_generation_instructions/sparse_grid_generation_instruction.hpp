/**
 * @file sparse_grid_generation_instruction.hpp
 * @brief Abstract base class for sparse-grid generation instructions.
 *
 * A "generation instruction" carries everything needed to materialize a
 * combination-technique sparse grid: the grid-defining core attributes (@c SGCoreAttributes:
 * domain, node families, growth functions, boundary level offset) and the algorithmic recipe that
 * produces the level multi-indices and their combination coefficients.
 */
#pragma once

#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <sgpp/combigrid/multiindices/ct_coeff_mi_closure.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <utility>
#include <vector>

namespace sgpp {
namespace combigrid {

/**
 * @brief Abstract base class for combination-technique sparse-grid
 * generators.
 *
 * Concrete subclasses (e.g. @c CompleteSGGenInstr,
 * @c MIVecSGGenInstr) implement @ref genReducedMIVec and
 * @ref genReducedMIVecWithCoeffs to produce the level multi-indices and the
 * matching combination coefficients of a specific combination scheme. The grid-defining
 * attributes and their setters are inherited from @c SGCoreAttributes; a sparse grid built from
 * an instruction stores a copy of that part only.
 */
class SGGenInstr : public SGCoreAttributes {
 public:
  /***********
  Constructors
  ***********/
  /**
   * @brief Constructs a generator for an @p nDim -dimensional sparse grid.
   *
   * The core attributes are in their default state (see
   * @ref SGCoreAttributes::SGCoreAttributes).
   *
   * @param nDim Spatial dimensionality.
   */
  explicit SGGenInstr(size_t nDim);

  /*********************
  Sparse grid generation
  *********************/
  /**
   * TODO: Document
   * Includes all multi-indices (even those with a CT coefficient of 0).
   */
  virtual LvlMIVec genFullMIVec() const = 0;

  /**
   * TODO: Document
   * Differs from genFullMIVec by only including multi-indices with a CT coefficient unequal to 0.
   */
  virtual LvlMIVec genReducedMIVec() const = 0;

  /**
   * TODO: Document
   * Includes all multi-indices (even those with a CT coefficient of 0).
   */
  virtual std::pair<LvlMIVec, std::vector<CTCoeffType>> genFullMIVecWithCoeffs() const = 0;

  /**
   * TODO: Document
   * Differs from genFullMIVecWithCoeffs by only including multi-indices with a CT coefficient
   * unequal to 0.
   */
  virtual std::pair<LvlMIVec, std::vector<CTCoeffType>> genReducedMIVecWithCoeffs() const = 0;

  /**
   * @brief Returns the downwards closure of the multi-indices with their combination
   * coefficients: what a sparse grid stores (@c SparseGridBase).
   *
   * The default takes over @ref genFullMIVecWithCoeffs (a closed set by definition) without
   * lookups; an instruction overrides it if it can hand over its closure more cheaply (e.g.
   * @c MIVecSGGenInstr: closure + coefficients by the closure's strategy).
   */
  virtual CTCoeffMIClosure genCTCoeffMIClosure() const;

  /********
  Operators
  ********/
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
