// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <sgpp/combigrid/multiindices/ct_coeff_mi_closure.hpp>
#include <sgpp/combigrid/multiindices/mi_downwards_closure.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/multiindex_vector_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <typeinfo>
#include <utility>

namespace sgpp {
namespace combigrid {

/// The closure closes the set itself (and builds its index on the way), taking over its storage.
MIVecSGGenInstr::MIVecSGGenInstr(LvlMIVec miVec)
    : MIVecSGGenInstr(MIDownwardsClosure(std::move(miVec))) {}

/// The index is built once here (a no-op after closing), so every generated closure copies it
/// (and the coefficient computation does not rehash).
MIVecSGGenInstr::MIVecSGGenInstr(MIDownwardsClosure closure)
    : SGGenInstr(closure.nDim()), closure_(std::move(closure)) {
  closure_.ensureIndexed();
}

/// Same type and attributes, then the same set.
bool MIVecSGGenInstr::operator==(const SGGenInstr& other) const {
  return typeid(other) == typeid(*this) && SGCoreAttributes::operator==(other) &&
         closure_.sameSet(static_cast<const MIVecSGGenInstr&>(other).closure_);
}

CTCoeffMIClosure MIVecSGGenInstr::genCTCoeffMIClosure() const {
  return CTCoeffMIClosure(closure_, getNewCTCoeffStrategyInstance());
}

}  // namespace combigrid
}  // namespace sgpp
