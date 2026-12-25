// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/constants.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_batch.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_context.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_interp_gain_indicator.hpp>
#include <sgpp/combigrid/functions/norms/default_norms.hpp>
#include <sgpp/combigrid/functions/source_functions/source_function.hpp>
#include <sgpp/combigrid/functions/source_functions/vector_source_function.hpp>
#include <sgpp/combigrid/grids/tensor_grid_view.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/interp_gain_scratch.hpp>
#include <sgpp/combigrid/tools/collections/vector_bytes.hpp>
#include <sgpp/combigrid/tools/data_vector/normalization.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/interp_gain_tools.hpp>
#include <sgpp/combigrid/tools/parallel/for_each_with_scratch.hpp>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace sgpp {
namespace combigrid {

using misc::dim_adapt_ref::InterpGainScratch;

namespace {

// Throws if the points have different sizes or a coordinate is not finite.
void checkPoints(const std::vector<base::DataVector>& points) {
  for (const base::DataVector& point : points) {
    if (point.size() != points[0].size()) {
      throw std::invalid_argument("DimAdaptRefInterpGainIndicator: points of different sizes");
    }
    if (!std::ranges::all_of(point, [](const double x) { return std::isfinite(x); })) {
      throw std::invalid_argument("DimAdaptRefInterpGainIndicator: coordinate not finite");
    }
  }
}

// @p points on the unit hypercube; the built-in points if there are none.
std::vector<base::DataVector> toUnitPoints(const std::vector<base::DataVector>& points,
                                           const HyperCubeArea& domain) {
  if (points.empty()) {
    return tools::dim_adapt_ref::uniformUnitPoints(constants::dim_adapt_ref::N_INTERP_GAIN_POINTS,
                                                   domain.size());
  }

  std::vector<base::DataVector> unitPoints;
  unitPoints.reserve(points.size());
  for (const base::DataVector& point : points) {
    unitPoints.push_back(tools::normalizeDataVector(point, domain));
  }
  return unitPoints;
}

}  // namespace

DimAdaptRefInterpGainIndicator::DimAdaptRefInterpGainIndicator(const size_t nOutputs,
                                                               std::vector<base::DataVector> points)
    : nOutputs_(nOutputs),
      rankingNorm_(maxNorm()),
      givenPoints_(std::move(points)),
      values_(nOutputs) {
  checkPoints(givenPoints_);
}

DimAdaptRefInterpGainIndicator::DimAdaptRefInterpGainIndicator(const SourceFunc& sourceFunc,
                                                               std::vector<base::DataVector> points)
    : DimAdaptRefInterpGainIndicator(1, std::move(points)) {
  scalarFunc_ = &sourceFunc;
}

DimAdaptRefInterpGainIndicator::DimAdaptRefInterpGainIndicator(const VectorSourceFunc& sourceFunc,
                                                               std::vector<base::DataVector> points)
    : DimAdaptRefInterpGainIndicator(sourceFunc.nOutputs(), std::move(points)) {
  vectorFunc_ = &sourceFunc;
}

// Called once on m zeros: a norm for another number of outputs throws here, not in a refinement.
void DimAdaptRefInterpGainIndicator::setOutputNorm(VectorNorm norm) {
  if (!norm) {
    throw std::invalid_argument("DimAdaptRefInterpGainIndicator: empty output norm");
  }

  const std::vector<double> zeros(nOutputs_, 0.0);
  norm(zeros);
  rankingNorm_ = std::move(norm);
}

// The domain is that of the kept data: with another one, the engine called @ref clear before.
void DimAdaptRefInterpGainIndicator::beginRefinement(const DimAdaptRefContext& context) {
  if (unitPoints_.empty()) {
    unitPoints_ = toUnitPoints(givenPoints_, context.coreAttributes.getDomain());
  }
}

// Nothing is kept of a batch that throws, nor a NaN (the engine rejects it). The ranking norm runs
// serially (a user norm need not be thread-safe).
void DimAdaptRefInterpGainIndicator::computeBatch(const DimAdaptRefContext& context,
                                                  const DimAdaptRefBatch& batch) {
  const size_t m = nOutputs_;
  fresh_.clear();
  for (size_t pos = 0; pos < batch.mis.size(); pos++) {
    const double* const known = std::as_const(values_).find(context, batch.mis[pos]);
    if (known != nullptr) {
      std::copy_n(known, m, batch.errorContributions.begin() + pos * m);
    } else {
      fresh_.push_back(pos);
    }
  }

  if (!fresh_.empty()) {
    weights_.extend(context.coreAttributes, context.nodeHandler, unitPoints_);
    computeFresh(context, batch);
  }
  for (const size_t pos : fresh_) {
    const std::span<const double> errors = batch.errorContributions.subspan(pos * m, m);
    if (std::ranges::none_of(errors, [](const double e) { return std::isnan(e); })) {
      values_.insert(context, batch.mis[pos], errors);
    }
  }

  for (size_t pos = 0; pos < batch.mis.size(); pos++) {
    batch.rankingValues[pos] = rankingNorm_(batch.errorContributions.subspan(pos * m, m));
  }
}

// One dispatch per tensor grid; the batch is sorted, so the largest ones come first.
void DimAdaptRefInterpGainIndicator::computeFresh(const DimAdaptRefContext& context,
                                                  const DimAdaptRefBatch& batch) const {
  tools::parallel::forEachWithScratch(
      fresh_.size(),
      [&]() { return InterpGainScratch(context.closure.nDim(), unitPoints_.size(), nOutputs_); },
      [&](const size_t i, InterpGainScratch& scratch) {
        const size_t pos = fresh_[i];
        const TensorGridView tg = context.getDomainTensorGrid(batch.mis[pos]);
        const auto errors = batch.errorContributions.subspan(pos * nOutputs_, nOutputs_);

        if (vectorFunc_ != nullptr) {
          tools::dim_adapt_ref::maxIncrements(*vectorFunc_, tg, weights_, scratch, errors);
        } else {
          errors[0] = tools::dim_adapt_ref::maxIncrement(*scalarFunc_, tg, weights_, scratch);
        }
      });
}

void DimAdaptRefInterpGainIndicator::endRefinement(const DimAdaptRefContext&) {
  if (vectorFunc_ != nullptr) {
    vectorFunc_->finishOperatorCall();
  } else {
    scalarFunc_->finishOperatorCall();
  }
}

size_t DimAdaptRefInterpGainIndicator::memoryBytes() const {
  size_t bytes = values_.memoryBytes() + weights_.memoryBytes() + tools::vectorBytes(fresh_) +
                 tools::vectorBytes(givenPoints_) + tools::vectorBytes(unitPoints_);
  for (const std::vector<base::DataVector>* const points : {&givenPoints_, &unitPoints_}) {
    for (const base::DataVector& point : *points) bytes += point.capacity() * sizeof(double);
  }
  return bytes;
}

void DimAdaptRefInterpGainIndicator::clear() {
  unitPoints_.clear();
  weights_.clear();
  values_.clear();
  std::vector<size_t>().swap(fresh_);
}

}  // namespace combigrid
}  // namespace sgpp
