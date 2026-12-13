// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <cstddef>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_batch.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_composite_product_indicator.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_context.hpp>
#include <sgpp/combigrid/tools/collections/vector_bytes.hpp>
#include <span>

namespace sgpp {
namespace combigrid {

namespace {

/// a * b, but 0 if one factor is 0 (0 * inf would be NaN; both are not negative).
double productOf(const double a, const double b) { return (a == 0.0 || b == 0.0) ? 0.0 : a * b; }

}  // namespace

/// The engine checks the composite's core attributes; each indicator keeps its own check (an
/// indicator may also be used alone or in another composite).
void DimAdaptRefCompositeProductIndicator::beginRefinement(const DimAdaptRefContext& context) {
  first_.adoptCoreAttributes(context.coreAttributes);
  second_.adoptCoreAttributes(context.coreAttributes);
  first_.beginRefinement(context);
  second_.beginRefinement(context);
}

void DimAdaptRefCompositeProductIndicator::computeBatch(const DimAdaptRefContext& context,
                                                        const DimAdaptRefBatch& batch) {
  first_.computeBatch(context, batch);

  secondValues_.assign(batch.mis.size(), 0.0);
  secondErrors_.assign(batch.mis.size() * second_.nErrorContributions(), 0.0);
  second_.computeBatch(context, {batch.mis, secondValues_, secondErrors_});

  for (size_t pos = 0; pos < batch.mis.size(); pos++) {
    batch.rankingValues[pos] = productOf(batch.rankingValues[pos], secondValues_[pos]);
  }
}

void DimAdaptRefCompositeProductIndicator::markedOld(const DimAdaptRefContext& context,
                                                     const std::span<const size_t> mis) {
  first_.markedOld(context, mis);
  second_.markedOld(context, mis);
}

void DimAdaptRefCompositeProductIndicator::endRefinement(const DimAdaptRefContext& context) {
  first_.endRefinement(context);
  second_.endRefinement(context);
}

size_t DimAdaptRefCompositeProductIndicator::memoryBytes() const {
  return first_.memoryBytes() + second_.memoryBytes() + tools::vectorBytes(secondValues_) +
         tools::vectorBytes(secondErrors_);
}

void DimAdaptRefCompositeProductIndicator::clear() {
  first_.clear();
  second_.clear();
}

}  // namespace combigrid
}  // namespace sgpp
