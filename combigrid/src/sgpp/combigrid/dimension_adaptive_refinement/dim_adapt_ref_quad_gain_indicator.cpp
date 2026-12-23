// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <limits>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_batch.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_context.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_quad_gain_indicator.hpp>
#include <sgpp/combigrid/functions/norms/default_norms.hpp>
#include <sgpp/combigrid/functions/source_functions/source_function.hpp>
#include <sgpp/combigrid/functions/source_functions/vector_source_function.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/quad_gain_scratch.hpp>
#include <sgpp/combigrid/tools/collections/vector_bytes.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/batch_loop.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/quad_gain_tools.hpp>
#include <sgpp/combigrid/tools/numerics/compensated_sum_tools.hpp>
#include <sgpp/combigrid/tools/operators/quadrature/quadrature_tools.hpp>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace sgpp {
namespace combigrid {

using misc::dim_adapt_ref::QuadGainScratch;

namespace {

constexpr double UNKNOWN = std::numeric_limits<double>::quiet_NaN();

}  // namespace

DimAdaptRefQuadGainIndicator::DimAdaptRefQuadGainIndicator(const SourceFunc& sourceFunc)
    : scalarFunc_(&sourceFunc),
      nOutputs_(1),
      rankingNorm_(maxNorm()),
      values_(1),
      weights_(&tools::quadrature::genWeightsOfFamily),
      integral_(1, UNKNOWN) {}

DimAdaptRefQuadGainIndicator::DimAdaptRefQuadGainIndicator(const VectorSourceFunc& sourceFunc)
    : vectorFunc_(&sourceFunc),
      nOutputs_(sourceFunc.nOutputs()),
      rankingNorm_(maxNorm()),
      values_(sourceFunc.nOutputs()),
      weights_(&tools::quadrature::genWeightsOfFamily),
      integral_(sourceFunc.nOutputs(), UNKNOWN) {}

/// Called once on m zeros: a norm for another number of outputs throws here, not in a refinement.
void DimAdaptRefQuadGainIndicator::setOutputNorm(VectorNorm norm) {
  if (!norm) {
    throw std::invalid_argument("DimAdaptRefQuadGainIndicator: empty output norm");
  }

  const std::vector<double> zeros(nOutputs_, 0.0);
  norm(zeros);
  rankingNorm_ = std::move(norm);
}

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
 * start or in an earlier round). Q and the increments are computed in one work item; the increment
 * reads only values that no work item of the batch writes (a batch member is never in the
 * backward box of another: its backward neighbours are old, the batch members active). The ranking
 * norm runs serially afterwards (a user norm need not be thread-safe; O(batch size * m)).
 */
void DimAdaptRefQuadGainIndicator::computeBatch(const DimAdaptRefContext& context,
                                                const DimAdaptRefBatch& batch) {
  prepare(context);
  fresh_.clear();
  for (const size_t idx : batch.mis) {
    if (unknown(idx)) fresh_.push_back(idx);
  }

  const size_t m = nOutputs_;
  // TODO: Simplify call code for better readability (e.g. define the arguments as variables before
  // the call)
  tools::dim_adapt_ref::forEachInBatch<QuadGainScratch>(
      batch.mis,
      [&](const size_t pos, QuadGainScratch& scratch) {
        const size_t idx = batch.mis[pos];
        if (unknown(idx)) computeQ(context, idx, scratch);
        computeErrors(context, idx, scratch, batch.errorContributions.subspan(pos * m, m));
      },
      context.closure.nDim(), vectorFunc_ != nullptr ? m : 0);

  for (size_t pos = 0; pos < batch.mis.size(); pos++) {
    batch.rankingValues[pos] = rankingNorm_(batch.errorContributions.subspan(pos * m, m));
  }
  keepValues(context, fresh_);
}

/// The engine computed the coefficients before the last batch (serially), so reading them here is
/// safe for lazy strategies too.
void DimAdaptRefQuadGainIndicator::endRefinement(const DimAdaptRefContext& context) {
  assert(qOfIdx_.size() == context.closure.size() * nOutputs_);

  base::DataVector integral(nOutputs_);
  tools::numerics::compensatedDotProducts<double>(context.closure.getCoefficients(), qOfIdx_,
                                                  std::span<double>(integral.data(), nOutputs_));
  for (double& value : integral) value *= volume_;
  integral_ = std::move(integral);

  std::vector<double>().swap(qOfIdx_);

  if (vectorFunc_ != nullptr) {
    vectorFunc_->finishOperatorCall();
  } else {
    scalarFunc_->finishOperatorCall();
  }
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
  integral_.setAll(UNKNOWN);
}

void DimAdaptRefQuadGainIndicator::gatherKnownValues(const DimAdaptRefContext& context) {
  fresh_.clear();

  for (size_t idx = 0; idx < context.closure.size(); idx++) {
    const double* const value = values_.find(context, idx);
    if (value != nullptr) {
      std::copy_n(value, nOutputs_, qOfIdx_.begin() + idx * nOutputs_);
    } else {
      fresh_.push_back(idx);
    }
  }
}

void DimAdaptRefQuadGainIndicator::computeValues(const DimAdaptRefContext& context,
                                                 const std::span<const size_t> mis) {
  tools::dim_adapt_ref::forEachInBatch<QuadGainScratch>(
      mis,
      [&](const size_t pos, QuadGainScratch& scratch) { computeQ(context, mis[pos], scratch); },
      context.closure.nDim(), vectorFunc_ != nullptr ? nOutputs_ : 0);

  keepValues(context, mis);
}

/// One dispatch per tensor grid; the per-point loops are the scalar / vector kernels.
void DimAdaptRefQuadGainIndicator::computeQ(const DimAdaptRefContext& context, const size_t idx,
                                            QuadGainScratch& scratch) {
  if (vectorFunc_ != nullptr) {
    // TODO: Simplify call code for better readability (e.g. define the arguments as variables
    // before the call)
    tools::dim_adapt_ref::tensorGridQuadrature(
        *vectorFunc_, context.getDomainTensorGrid(idx), weights_, scratch.rows,
        std::span<double>(qOfIdx_).subspan(idx * nOutputs_, nOutputs_));
  } else {
    qOfIdx_[idx] = tools::dim_adapt_ref::tensorGridQuadrature(
        *scalarFunc_, context.getDomainTensorGrid(idx), weights_, scratch.rows);
  }
}

void DimAdaptRefQuadGainIndicator::computeErrors(const DimAdaptRefContext& context,
                                                 const size_t idx, QuadGainScratch& scratch,
                                                 const std::span<double> errors) const {
  tools::dim_adapt_ref::backwardBoxDifference(context.closure, idx, qOfIdx_, scratch, errors);
  for (double& error : errors) error = volume_ * std::abs(error);
}

void DimAdaptRefQuadGainIndicator::keepValues(const DimAdaptRefContext& context,
                                              const std::span<const size_t> mis) {
  for (const size_t idx : mis) {
    values_.insert(context, idx,
                   std::span<const double>(qOfIdx_).subspan(idx * nOutputs_, nOutputs_));
  }
}

/**
 * The weights of new levels are computed serially, before the parallel loop reads them. Computed by
 * the threads of the loop on their first use, the buffers of long rules stay in the threads' malloc
 * arenas: refining a 2-dimensional grid with a budget of 16 million points took 30 % more memory and
 * 3 % more time (16 threads).
 */
void DimAdaptRefQuadGainIndicator::prepare(const DimAdaptRefContext& context) {
  weights_.extend(context.coreAttributes, context.nodeHandler);
  weights_.computeAllRowsSerially();
  qOfIdx_.resize(context.closure.size() * nOutputs_, UNKNOWN);
}

}  // namespace combigrid
}  // namespace sgpp
