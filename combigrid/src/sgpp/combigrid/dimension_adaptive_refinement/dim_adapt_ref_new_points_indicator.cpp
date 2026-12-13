// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <cstddef>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_batch.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_context.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_new_points_indicator.hpp>
#include <sgpp/combigrid/type_defs.hpp>

namespace sgpp {
namespace combigrid {

void DimAdaptRefNewPointsIndicator::beginRefinement(const DimAdaptRefContext& context) {
  counts_.extend(context.nodeHandler, context.closure.maxLvls());
}

/// O(d) per multi-index (the batches are small next to the work of a gain indicator).
void DimAdaptRefNewPointsIndicator::computeBatch(const DimAdaptRefContext& context,
                                                 const DimAdaptRefBatch& batch) {
  counts_.extend(context.nodeHandler, context.closure.maxLvls());

  for (size_t pos = 0; pos < batch.mis.size(); pos++) {
    const LvlMIView lvls = context.closure.getMI(batch.mis[pos]);
    double product = 1.0;
    for (size_t dim = 0; dim < lvls.size(); dim++) {
      product *= static_cast<double>(counts_.count(dim, lvls[dim]));
    }
    batch.rankingValues[pos] = 1.0 / product;  // +inf for no new point
  }
}

}  // namespace combigrid
}  // namespace sgpp
