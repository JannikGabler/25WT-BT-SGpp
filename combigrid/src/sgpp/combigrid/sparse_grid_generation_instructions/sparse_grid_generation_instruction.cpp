// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <cstddef>
#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <sgpp/combigrid/multiindices/ct_coeff_mi_closure.hpp>
#include <sgpp/combigrid/multiindices/mi_downwards_closure.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/sparse_grid_generation_instruction.hpp>
#include <utility>

namespace sgpp {
namespace combigrid {

SGGenInstr::SGGenInstr(const size_t nDim) : SGCoreAttributes(nDim) {}

CTCoeffMIClosure SGGenInstr::genCTCoeffMIClosure() const {
  auto [mis, coefficients] = genFullMIVecWithCoeffs();
  return CTCoeffMIClosure(MIDownwardsClosure::ofDownwardsClosedSet(std::move(mis)),
                          std::move(coefficients));
}

}  // namespace combigrid
}  // namespace sgpp
