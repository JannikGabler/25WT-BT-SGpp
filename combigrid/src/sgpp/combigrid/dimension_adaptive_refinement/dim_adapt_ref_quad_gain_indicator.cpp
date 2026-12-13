// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <limits>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_batch.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_context.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_quad_gain_indicator.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/quad_gain_scratch.hpp>
#include <sgpp/combigrid/tools/collections/vector_bytes.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/batch_loop.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/quad_gain_tools.hpp>
#include <sgpp/combigrid/tools/numerics/compensated_sum_tools.hpp>
#include <span>
#include <vector>

namespace sgpp {
namespace combigrid {

using misc::dim_adapt_ref::QuadGainScratch;

namespace {

constexpr double UNKNOWN = std::numeric_limits<double>::quiet_NaN();

}  // namespace

/// Largest tensor grids first, for the dynamic schedule of the batch loop.
void DimAdaptRefQuadGainIndicator::beginRefinement(const DimAdaptRefContext& context) {
  volume_ = context.coreAttributes.getVolumeOfDomain();
  qOfIdx_.clear();
  prepare(context);
  gatherKnownValues(context);

  std::ranges::sort(fresh_, [&](const size_t a, const size_t b) {
    return context.nGP[a] != context.nGP[b] ? context.nGP[a] > context.nGP[b] : a < b;
  });
  computeValues(context, fresh_);
}

/**
 * Only the new multi-indices of a round need Q (their backward boxes are older: computed at the
 * start or in an earlier round). Q and the increment are computed in one work item; the increment
 * reads only values that no work item of the batch writes (a batch member is never in the
 * backward box of another: its backward neighbours are old, the batch members active).
 */
void DimAdaptRefQuadGainIndicator::computeBatch(const DimAdaptRefContext& context,
                                                const DimAdaptRefBatch& batch) {
  prepare(context);
  fresh_.clear();
  for (const size_t idx : batch.mis) {
    if (std::isnan(qOfIdx_[idx])) fresh_.push_back(idx);
  }

  tools::dim_adapt_ref::forEachInBatch<QuadGainScratch>(
      context, batch.mis,
      [&](const size_t pos, QuadGainScratch& scratch) {
        const size_t idx = batch.mis[pos];
        if (std::isnan(qOfIdx_[idx])) {
          qOfIdx_[idx] = tools::dim_adapt_ref::tensorGridQuadrature(
              sourceFunc_, context.getDomainTensorGrid(idx), weights_, scratch.rows);
        }
        const double delta =
            tools::dim_adapt_ref::backwardBoxDifference(context.closure, idx, qOfIdx_, scratch);
        batch.rankingValues[pos] = volume_ * std::abs(delta);
        batch.errorContributions[pos] = volume_ * std::abs(delta);
      },
      context.closure.nDim());

  for (const size_t idx : fresh_) {
    values_.insert(context, idx, qOfIdx_[idx]);
  }
}

/// The engine computed the coefficients before the last batch (serially), so reading them here is
/// safe for lazy strategies too.
void DimAdaptRefQuadGainIndicator::endRefinement(const DimAdaptRefContext& context) {
  assert(qOfIdx_.size() == context.closure.size());

  integral_ = volume_ * tools::numerics::compensatedDotProduct<double>(
                            context.closure.getCoefficients(), qOfIdx_);
  std::vector<double>().swap(qOfIdx_);

  sourceFunc_.finishOperatorCall();
}

size_t DimAdaptRefQuadGainIndicator::memoryBytes() const {
  return values_.memoryBytes() + weights_.memoryBytes() + tools::vectorBytes(qOfIdx_) +
         tools::vectorBytes(fresh_);
}

void DimAdaptRefQuadGainIndicator::clear() {
  values_.clear();
  weights_.clear();
  std::vector<double>().swap(qOfIdx_);
  std::vector<size_t>().swap(fresh_);
  integral_ = UNKNOWN;
}

void DimAdaptRefQuadGainIndicator::gatherKnownValues(const DimAdaptRefContext& context) {
  fresh_.clear();

  for (size_t idx = 0; idx < context.closure.size(); idx++) {
    const double* const value = values_.find(context, idx);
    if (value != nullptr) {
      qOfIdx_[idx] = *value;
    } else {
      fresh_.push_back(idx);
    }
  }
}

void DimAdaptRefQuadGainIndicator::computeValues(const DimAdaptRefContext& context,
                                                 const std::span<const size_t> mis) {
  tools::dim_adapt_ref::forEachInBatch<QuadGainScratch>(
      context, mis,
      [&](const size_t pos, QuadGainScratch& scratch) {
        qOfIdx_[mis[pos]] = tools::dim_adapt_ref::tensorGridQuadrature(
            sourceFunc_, context.getDomainTensorGrid(mis[pos]), weights_, scratch.rows);
      },
      context.closure.nDim());

  for (const size_t idx : mis) {
    values_.insert(context, idx, qOfIdx_[idx]);
  }
}

/// Weights and rules are obtained serially, before a parallel loop reads them (they may throw).
void DimAdaptRefQuadGainIndicator::prepare(const DimAdaptRefContext& context) {
  weights_.extend(context.coreAttributes, context.nodeHandler, context.closure.maxLvls());
  qOfIdx_.resize(context.closure.size(), UNKNOWN);
}

}  // namespace combigrid
}  // namespace sgpp
