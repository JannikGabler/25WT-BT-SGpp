// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_indicator.hpp>
#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>

namespace sgpp {
namespace combigrid {

bool DimAdaptRefIndicator::adoptCoreAttributes(const SGCoreAttributes& coreAttributes) {
  if (coreAttributes_.has_value() && *coreAttributes_ == coreAttributes) {
    return false;
  }

  const bool reset = coreAttributes_.has_value();
  if (reset) clear();

  coreAttributes_ = coreAttributes;
  return reset;
}

}  // namespace combigrid
}  // namespace sgpp
