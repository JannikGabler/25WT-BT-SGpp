// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <cstddef>
#include <sgpp/base/exception/not_implemented_exception.hpp>
#include <sgpp/combigrid/multiindices/multiindex_vector.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/multiindex_vector_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/tools/combitech_coefficients/combitech_coefficients.hpp>
#include <sgpp/combigrid/tools/sparse_grid_generation/extensive_sparse_grid_generation.hpp>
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

std::pair<LvlMIVec, std::vector<CTCoeffType>> MIVecSGGenInstr::internalGenMIVecWithCoeffs(
    const bool includeMIsWithZeroCoeff) const {
  LvlMIVec miVec = miVecRef.downwardsClosure();
  std::vector<CTCoeffType> coeffs = tools::computeCTCoeffs(miVec);
  const size_t nMI = miVec.nMI();

  size_t writeIdx = 0;
  for (size_t readIdx = 0; readIdx < nMI; readIdx++) {
    if (includeMIsWithZeroCoeff || coeffs[readIdx] != 0) {
      miVec.moveMI(writeIdx, readIdx);
      coeffs[writeIdx] = std::move(coeffs[readIdx]);
      writeIdx++;
    }
  }

  miVec.resize(writeIdx);
  miVec.shrink_to_fit();
  coeffs.resize(writeIdx);
  coeffs.shrink_to_fit();

  // Partition the tensor grids such that all tensor grids with a CT coeff of zero are at the front.
  tools::extensive_sparse_grid_generation::partitionForExtensiveSG(miVec, coeffs);

  return {std::move(miVec), std::move(coeffs)};
}

}  // namespace combigrid
}  // namespace sgpp
