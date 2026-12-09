// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <cstddef>
#include <sgpp/combigrid/constants.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_context.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/batch_loop.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/tensor_grid_point_counter.hpp>
#include <span>

namespace sgpp {
namespace combigrid {

namespace tools {
namespace dim_adapt_ref {

bool runsInParallel(const DimAdaptRefContext& context, const std::span<const size_t> mis) noexcept {
  if (mis.size() < 2) return false;
  size_t points = 0;
  for (const size_t idx : mis) {
    points = saturatingAdd(points, context.nGP(idx));
    if (points >= constants::dim_adapt_ref::MIN_BATCH_POINTS_FOR_CONCURRENCY) return true;
  }
  return false;
}

}  // namespace dim_adapt_ref
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
