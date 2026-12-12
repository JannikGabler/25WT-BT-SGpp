// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <cstddef>
#include <sgpp/combigrid/multiindices/ct_coeff_mi_closure.hpp>
#include <sgpp/combigrid/multiindices/mi_downwards_closure.hpp>
#include <sgpp/combigrid/multiindices/multiindex_vector.hpp>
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

/// Same type and attributes, then the same set: equal sizes and every multi-index found.
bool MIVecSGGenInstr::operator==(const SGGenInstr& other) const {
  if (typeid(other) != typeid(*this) || !SGCoreAttributes::operator==(other)) {
    return false;
  }

  const MIDownwardsClosure& otherClosure = static_cast<const MIVecSGGenInstr&>(other).closure_;
  if (closure_.nDim() != otherClosure.nDim() || closure_.size() != otherClosure.size()) {
    return false;
  }

  for (size_t idx = 0; idx < closure_.size(); idx++) {
    if (otherClosure.find(closure_.getMI(idx)) == MIDownwardsClosure::NOT_FOUND) {
      return false;
    }
  }
  return true;
}

CTCoeffMIClosure MIVecSGGenInstr::genCTCoeffMIClosure() const {
  return CTCoeffMIClosure(closure_, getNewCTCoeffStrategyInstance());
}

}  // namespace combigrid
}  // namespace sgpp
