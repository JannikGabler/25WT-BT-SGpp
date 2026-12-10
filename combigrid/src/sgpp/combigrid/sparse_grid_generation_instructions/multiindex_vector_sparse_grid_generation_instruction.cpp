// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <cstddef>
#include <sgpp/base/exception/not_implemented_exception.hpp>
#include <sgpp/combigrid/multiindices/ct_coeff_mi_closure.hpp>
#include <sgpp/combigrid/multiindices/mi_downwards_closure.hpp>
#include <sgpp/combigrid/multiindices/multiindex_vector.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/multiindex_vector_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <sgpp/globaldef.hpp>
#include <typeinfo>
#include <utility>
#include <vector>

namespace sgpp {
namespace combigrid {

MIVecSGGenInstr::MIVecSGGenInstr(const LvlMIVec& miVec)
    : SGGenInstr(miVec.nDim()), miVecRef(miVec) {}

LvlMIVec MIVecSGGenInstr::genFullMIVec() const { return genFullMIVecWithCoeffs().first; }

LvlMIVec MIVecSGGenInstr::genReducedMIVec() const { return genReducedMIVecWithCoeffs().first; }

std::pair<LvlMIVec, std::vector<CTCoeffType>> MIVecSGGenInstr::genFullMIVecWithCoeffs() const {
  return internalGenMIVecWithCoeffs(true);
}

std::pair<LvlMIVec, std::vector<CTCoeffType>> MIVecSGGenInstr::genReducedMIVecWithCoeffs() const {
  return internalGenMIVecWithCoeffs(false);
}

bool MIVecSGGenInstr::operator==(const SGGenInstr& other) const {
  if (typeid(other) != typeid(*this) || !SGCoreAttributes::operator==(other)) return false;
  const LvlMIVec& otherMIVec = static_cast<const MIVecSGGenInstr&>(other).miVecRef;
  if (&miVecRef == &otherMIVec || miVecRef == otherMIVec) return true;
  // The closures are generated in a canonical order: equal sets give equal sequences
  return miVecRef.downwardsClosure() == otherMIVec.downwardsClosure();
}

CTCoeffMIClosure MIVecSGGenInstr::genCTCoeffMIClosure() const {
  return CTCoeffMIClosure(MIDownwardsClosure::ofDownwardsClosedSet(miVecRef.downwardsClosure()));
}

std::pair<LvlMIVec, std::vector<CTCoeffType>> MIVecSGGenInstr::internalGenMIVecWithCoeffs(
    const bool includeMIsWithZeroCoeff) const {
  return genCTCoeffMIClosure().tensorGrids(/*nonZeroOnly=*/!includeMIsWithZeroCoeff);
}

}  // namespace combigrid
}  // namespace sgpp
