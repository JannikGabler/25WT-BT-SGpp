// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file dim_adapt_ref_stop_reason.hpp
 * @brief Why a dimension-adaptive refinement call stopped.
 */
#pragma once

namespace sgpp {
namespace combigrid {

/// @brief Why a dimension-adaptive refinement call stopped (@c DimAdaptRefStatistics).
enum class DimAdaptRefStopReason {
  /// The absolute or relative tolerance was reached (and at least @c minTensorGrids
  /// multi-indices were added).
  Tolerance,
  /// No active multi-index can be refined any more (every forward neighbour exceeds
  /// @c maxLevel).
  NoCandidates,
  /// @c maxTensorGrids multi-indices were added, or the next refinement would exceed it.
  MaxTensorGrids,
  /// @c maxEvaluations points were requested, or the next refinement would exceed it.
  MaxEvaluations,
  /// @c maxSeconds elapsed (checked between rounds).
  MaxSeconds
};

}  // namespace combigrid
}  // namespace sgpp
