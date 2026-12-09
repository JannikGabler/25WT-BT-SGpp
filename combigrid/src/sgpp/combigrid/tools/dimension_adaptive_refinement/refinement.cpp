// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_criteria.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_indicator.hpp>
#include <sgpp/combigrid/grids/sparse_grid_base.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/refinement.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/refinement_engine.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/refinement_result.hpp>

namespace sgpp {
namespace combigrid {

namespace tools {
namespace dim_adapt_ref {

RefinementResult refine(const SparseGridBase& grid, const bool storesZeroCoeffs,
                        DimAdaptRefIndicator& indicator, const DimAdaptRefCriteria& criteria) {
  return RefinementEngine(grid, storesZeroCoeffs, indicator, criteria).run();
}

}  // namespace dim_adapt_ref
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
