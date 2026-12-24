// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <sgpp/combigrid/functions/growth_functions/growth_function_base.hpp>
#include <sgpp/combigrid/functions/growth_functions/linear_growth.hpp>
#include <sgpp/combigrid/type_defs.hpp>

namespace sgpp {
namespace combigrid {

LinearGrowth::LinearGrowth(const GPCntType first, const GPCntType step)
    : first_(first), step_(step) {}

GPCntType LinearGrowth::nInnerNodes(const LvlType lvl) const { return first_ + step_ * lvl; }

bool LinearGrowth::operator==(const GrowthFunctionBase& other) const {
  const auto* const linear = dynamic_cast<const LinearGrowth*>(&other);
  return linear != nullptr && first_ == linear->first_ && step_ == linear->step_;
}

}  // namespace combigrid
}  // namespace sgpp
