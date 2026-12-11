// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <sgpp/combigrid/multiindices/ct_coeff_mi_closure.hpp>
#include <sgpp/combigrid/multiindices/multiindex_vector.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/multiindex_vector_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <typeinfo>

namespace sgpp {
namespace combigrid {

MIVecSGGenInstr::MIVecSGGenInstr(const LvlMIVec& miVec)
    : SGGenInstr(miVec.nDim()), miVecRef(miVec) {}

bool MIVecSGGenInstr::operator==(const SGGenInstr& other) const {
  if (typeid(other) != typeid(*this) || !SGCoreAttributes::operator==(other)) return false;
  const LvlMIVec& otherMIVec = static_cast<const MIVecSGGenInstr&>(other).miVecRef;
  if (&miVecRef == &otherMIVec || miVecRef == otherMIVec) return true;
  // The closures are generated in a canonical order: equal sets give equal sequences
  return miVecRef.downwardsClosure() == otherMIVec.downwardsClosure();
}

CTCoeffMIClosure MIVecSGGenInstr::genCTCoeffMIClosure() const {
  return CTCoeffMIClosure(miVecRef.downwardsClosure(), /*assumeDownwardsClosed=*/true,
                          getNewCTCoeffStrategyInstance());
}

}  // namespace combigrid
}  // namespace sgpp
