// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file refinement_result.hpp
 * @brief Result of the dimension-adaptive refinement engine: the grown downwards closure with its
 * coefficients and the statistics of the call.
 */
#pragma once

#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_statistics.hpp>
#include <sgpp/combigrid/multiindices/ct_coeff_mi_closure.hpp>

namespace sgpp {
namespace combigrid {

namespace tools {
namespace dim_adapt_ref {

/// @brief Result of @c refine: the refined set (the grid takes its tensor grids from it, e.g.
/// with @c CTCoeffMIClosure::tensorGrids) and the statistics.
struct RefinementResult {
  /// The downwards closure of the grid's tensor grids plus the added multi-indices, with the
  /// coefficients of the combination technique on it.
  CTCoeffMIClosure closure;
  /// Statistics of the call.
  DimAdaptRefStatistics statistics;
};

}  // namespace dim_adapt_ref
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
