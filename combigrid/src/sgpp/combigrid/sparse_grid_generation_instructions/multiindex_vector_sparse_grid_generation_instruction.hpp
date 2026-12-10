/**
 * @file multiindex_vector_sparse_grid_generation_instruction.hpp
 * @brief Generation instruction that uses an externally supplied set of
 * level multi-indices.
 */
#ifndef COMBIGRID_MISETSGGENINSTR_HPP
#define COMBIGRID_MISETSGGENINSTR_HPP

#include <sgpp/combigrid/sparse_grid_generation_instructions/sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <utility>
#include <vector>

namespace sgpp {
namespace combigrid {

/**
 * @brief Generation instruction backed by a user-supplied multi-index set.
 *
 * Useful when the level multi-indices come from an external algorithm
 * (e.g. an adaptive refinement loop). Combination coefficients are
 * computed on demand (@ref genCTCoeffMIClosure). The generated multi-indices are the
 * downwards closure of the set in colexicographic order (the reduced variants without the zero
 * coefficients); a grid built from the instruction stores its tensor grids in its own order (see
 * @c SparseGridBase).
 *
 * @note The instruction stores a reference to @c miVec. The caller must
 * keep that vector alive for as long as this instruction is in use. A sparse
 * grid built from the instruction does not depend on either of them after
 * its construction (it copies only the @c SGCoreAttributes).
 */
class MIVecSGGenInstr : public SGGenInstr {
 public:
  /**
   * @brief Constructs the instruction wrapping the given multi-index set.
   * @param miVec Level multi-indices (referenced, not copied).
   */
  MIVecSGGenInstr(const LvlMIVec& miVec);

  /// @copydoc SGGenInstr::genFullMIVec
  LvlMIVec genFullMIVec() const override;

  /// @copydoc SGGenInstr::genReducedMIVec
  LvlMIVec genReducedMIVec() const override;

  /// @copydoc SGGenInstr::genFullMIVecWithCoeffs
  std::pair<LvlMIVec, std::vector<CTCoeffType>> genFullMIVecWithCoeffs() const override;

  /// @copydoc SGGenInstr::genReducedMIVecWithCoeffs
  std::pair<LvlMIVec, std::vector<CTCoeffType>> genReducedMIVecWithCoeffs() const override;

  /**
   * @brief Returns the downwards closure of the multi-indices (@c MIVec::downwardsClosure, in its
   * order) with the coefficients of the regular combination technique (the closure's batch
   * computation, @c RegularCTCoeffStrategy::compute).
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
  std::pair<LvlMIVec, std::vector<CTCoeffType>> internalGenMIVecWithCoeffs(
      bool includeMIsWithZeroCoeff) const;

  const LvlMIVec& miVecRef;  ///< Externally owned level multi-indices.
};

}  // namespace combigrid
}  // namespace sgpp

#endif
