// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file dim_adapt_ref_batch.hpp
 * @brief A batch of multi-indices an indicator of the dimension-adaptive refinement computes
 * values for, with the engine-owned output buffers.
 */
#pragma once

#include <cstddef>
#include <span>

namespace sgpp {
namespace combigrid {

/**
 * @brief Multi-indices for @c DimAdaptRefIndicator::computeBatch and the buffers for its
 * results (owned by the refinement engine, valid during the call).
 *
 * The multi-indices are indices into the closure of the call's @c DimAdaptRefContext, ordered
 * largest tensor grid first (for dynamic scheduling). They are already in the set (their
 * coefficients are current).
 */
struct DimAdaptRefBatch {
  /// The multi-indices (context indices), largest tensor grid first.
  std::span<const size_t> mis;
  /// Output: one ranking value per multi-index (finite or +inf, not negative, not NaN; a scalar
  /// also for vector-valued functions, e.g. a norm over the outputs).
  std::span<double> rankingValues;
  /// Output: @c nErrorContributions() values per multi-index, multi-index after multi-index (empty
  /// if the indicator provides none): its contribution to the error estimate per output (not
  /// negative, not NaN).
  std::span<double> errorContributions;
};

}  // namespace combigrid
}  // namespace sgpp
