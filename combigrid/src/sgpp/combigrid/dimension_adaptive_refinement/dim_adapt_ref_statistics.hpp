// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file dim_adapt_ref_statistics.hpp
 * @brief Statistics of one dimension-adaptive refinement call.
 */
#pragma once

#include <cstddef>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_stop_reason.hpp>
#include <vector>

namespace sgpp {
namespace combigrid {

/**
 * @brief What one refinement call (@c SparseGridBase::refine) did: why it stopped, what it added
 * and requested, the final error estimate and ranking values, and its times.
 *
 * Counts refer to the downwards-closed multi-index set the refinement works on (the grid's whole
 * closure, @c TGSelection::All; the default selection of a @c SparseGrid, @c nTG(), is smaller).
 */
struct DimAdaptRefStatistics {
  /// Why the call stopped.
  DimAdaptRefStopReason stopReason = DimAdaptRefStopReason::NoCandidates;
  /// Number of rounds (each refines a bulk of active multi-indices).
  size_t rounds = 0;
  /// Multi-indices added by the call.
  size_t addedTensorGrids = 0;
  /// Grid points of the tensor grids of the added multi-indices (see
  /// @c DimAdaptRefCriteria::maxEvaluations).
  size_t requestedPoints = 0;
  /// Multi-indices the indicator was asked for at the start of the call (the active ones of the
  /// grid and the root, with a relative tolerance also the root's forward neighbours); an indicator
  /// that kept its data from an earlier call needs no new evaluations for them.
  size_t initialBatchSize = 0;
  /// Multi-indices of the downwards-closed set after the call.
  size_t nMI = 0;
  /// Active multi-indices after the call (the candidates of the next one).
  size_t nActive = 0;

  /// Error estimate after the call, per output: the sum of the error contributions of the active
  /// multi-indices (empty if the indicator provides none).
  std::vector<double> errorEstimate;
  /// The root's error contributions, per output (empty if the indicator provides none).
  std::vector<double> rootErrorContributions;
  /// @c DimAdaptRefCriteria::outputNorm of @ref errorEstimate: the value the tolerances compare (0
  /// if the indicator provides no error contributions).
  double errorEstimateNorm = 0.0;
  /// @c DimAdaptRefCriteria::outputNorm of @ref rootErrorContributions (0 if the indicator provides
  /// no error contributions).
  double rootErrorNorm = 0.0;
  /// The reference of the relative tolerance (0 without a relative tolerance): @ref rootErrorNorm,
  /// or the first error estimate if the root's contributions are 0 or only round-off (see
  /// @c DimAdaptRefCriteria::relTolerance). @ref errorEstimateNorm divided by it is the estimated
  /// relative accuracy.
  double relToleranceReference = 0.0;
  /// Largest ranking value of the active multi-indices after the call.
  double maxRankingValue = 0.0;

  /// Whether the indicator dropped its data at the start because the grid's core attributes
  /// differ from those of its previous call.
  bool indicatorReset = false;
  /// Memory of the indicator's data after the call (@c DimAdaptRefIndicator::memoryBytes).
  size_t indicatorMemoryBytes = 0;

  /// Wall time of the call (without the grid's own update afterwards) in seconds.
  double seconds = 0.0;
  /// Of which: preparing the call's state from the grid's closure (active flags, nodes, value
  /// buffers; at the first call on a grid also the closure's lookup index).
  double preparationSeconds = 0.0;
  /// Of which: the indicator's batch computations.
  double indicatorSeconds = 0.0;
};

}  // namespace combigrid
}  // namespace sgpp
