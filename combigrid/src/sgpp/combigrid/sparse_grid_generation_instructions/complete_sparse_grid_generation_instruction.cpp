#include <sgpp/base/exception/not_implemented_exception.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/tools/sparse_grid_generation_instructions/complete_sparse_grid_generation.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <typeinfo>
#include <utility>
#include <vector>

namespace sgpp {
namespace combigrid {

CompleteSGGenInstr::CompleteSGGenInstr(const LvlType maxLvl, const size_t nDim)
    : SGGenInstr(nDim), maxLvl(maxLvl) {}

void CompleteSGGenInstr::setMaxLvl(const LvlType maxLvl) { this->maxLvl = maxLvl; }

LvlMIVec CompleteSGGenInstr::genFullMIVec() const {
  return tools::genFullMIVecForCompleteSG(maxLvl, nDim());
}

LvlMIVec CompleteSGGenInstr::genReducedMIVec() const {
  return tools::genReducedMIVecForCompleteSG(maxLvl, nDim());
}

std::pair<LvlMIVec, std::vector<CTCoeffType>> CompleteSGGenInstr::genFullMIVecWithCoeffs() const {
  LvlMIVec miVec = genFullMIVec();
  std::vector<CTCoeffType> coeff = tools::genFullCoeffForCompleteSG(maxLvl, nDim());
  return {std::move(miVec), std::move(coeff)};
}

std::pair<LvlMIVec, std::vector<CTCoeffType>> CompleteSGGenInstr::genReducedMIVecWithCoeffs()
    const {
  const LvlMIVec miVec = genReducedMIVec();
  const std::vector<CTCoeffType> coeff = tools::genReducedCoeffForCompleteSG(maxLvl, nDim());
  return {miVec, coeff};
}

bool CompleteSGGenInstr::operator==(const SGGenInstr& other) const {
  return typeid(other) == typeid(*this) && SGCoreAttributes::operator==(other) &&
         maxLvl == static_cast<const CompleteSGGenInstr&>(other).maxLvl;
}

}  // namespace combigrid
}  // namespace sgpp