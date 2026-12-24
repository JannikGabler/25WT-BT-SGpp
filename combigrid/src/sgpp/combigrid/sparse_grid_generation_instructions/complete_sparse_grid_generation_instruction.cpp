// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <cstddef>
#include <memory>
#include <sgpp/combigrid/ct_coeff_strategies/ct_coeff_strategy.hpp>
#include <sgpp/combigrid/ct_coeff_strategies/regular_ct_coeff_strategy.hpp>
#include <sgpp/combigrid/multiindices/ct_coeff_mi_closure.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/tools/sparse_grid_generation_instructions/complete_sparse_grid_generation.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <typeinfo>
#include <utility>

namespace sgpp {
namespace combigrid {

CompleteSGGenInstr::CompleteSGGenInstr(const LvlType maxLvl, const size_t nDim)
    : SGGenInstr(nDim), maxLvl(maxLvl) {}

void CompleteSGGenInstr::setMaxLvl(const LvlType maxLvl) { this->maxLvl = maxLvl; }

// The closed forms are the coefficients of the standard combination technique: handed over only
// to its strategy (exact type), any other strategy computes its own.
CTCoeffMIClosure CompleteSGGenInstr::genCTCoeffMIClosure() const {
  LvlMIVec mis = tools::genCompleteSGMIs(maxLvl, nDim());

  // The closed form only for exactly the regular strategy (not for a class derived from it)
  if (getCTCoeffStrategy() == RegularCTCoeffStrategy()) {
    return CTCoeffMIClosure(std::move(mis), tools::genCompleteSGCoeffs(maxLvl, nDim()),
                            getCTCoeffStrategy());
  } else {
    return CTCoeffMIClosure(std::move(mis), /*assumeDownwardsClosed=*/true, getCTCoeffStrategy());
  }
}

bool CompleteSGGenInstr::operator==(const SGGenInstr& other) const {
  return typeid(other) == typeid(*this) && SGCoreAttributes::operator==(other) &&
         maxLvl == static_cast<const CompleteSGGenInstr&>(other).maxLvl;
}

}  // namespace combigrid
}  // namespace sgpp
