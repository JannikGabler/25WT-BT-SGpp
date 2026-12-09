// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file refinement_result.hpp
 * @brief Result of the dimension-adaptive refinement engine: the new tensor grids of the grid and
 * the statistics of the call.
 */
#pragma once

#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_statistics.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <utility>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace tools {
namespace dim_adapt_ref {

/// @brief Result of @c refine: what the grid assigns (@c assignTensorGrids) and the statistics.
struct RefinementResult {
  /// Level multi-indices and coefficients of the refined grid, in no particular order (the grid
  /// sorts them): the whole set, or only the non-zero coefficients (see @c refine).
  std::pair<LvlMIVec, std::vector<CTCoeffType>> tensorGrids;
  /// Statistics of the call.
  DimAdaptRefStatistics statistics;
};

}  // namespace dim_adapt_ref
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
