// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <cstddef>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_batch.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_context.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_tg_point_count_indicator.hpp>

namespace sgpp {
namespace combigrid {

void DimAdaptRefTGPointCountIndicator::computeBatch(const DimAdaptRefContext& context,
                                                    const DimAdaptRefBatch& batch) {
  for (size_t pos = 0; pos < batch.mis.size(); pos++) {
    batch.rankingValues[pos] = 1.0 / static_cast<double>(context.nGP[batch.mis[pos]]);
  }
}

}  // namespace combigrid
}  // namespace sgpp
