// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <cassert>
#include <limits>
#include <sgpp/combigrid/functions/growth_functions/doubling_growth.hpp>
#include <sgpp/combigrid/functions/growth_functions/growth_function_base.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <typeinfo>

namespace sgpp {
namespace combigrid {

/// The highest level: 2^(l + 1) wraps to 0, the result is the largest GPCntType as it should.
GPCntType DoublingGrowth::nInnerNodes(const LvlType lvl) const {
  assert(lvl < std::numeric_limits<GPCntType>::digits);
  return (GPCntType{2} << lvl) - 1;
}

bool DoublingGrowth::operator==(const GrowthFunctionBase& other) const {
  return typeid(other) == typeid(DoublingGrowth);
}

}  // namespace combigrid
}  // namespace sgpp
