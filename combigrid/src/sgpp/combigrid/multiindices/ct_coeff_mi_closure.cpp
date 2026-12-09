// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <sgpp/combigrid/multiindices/ct_coeff_mi_closure.hpp>
#include <sgpp/combigrid/multiindices/ct_coeff_strategy.hpp>
#include <sgpp/combigrid/multiindices/mi_downwards_closure.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <utility>
#include <vector>

namespace sgpp {
namespace combigrid {

CTCoeffMIClosure::CTCoeffMIClosure(const size_t nDim, std::unique_ptr<CTCoeffStrategy> strategy)
    : MIDownwardsClosure(nDim), strategy_(std::move(strategy)) {}

/// The closure's own multi-indices come after those of @p mis: their coefficients stay 0.
CTCoeffMIClosure::CTCoeffMIClosure(const LvlMIVec& mis,
                                   const std::span<const CTCoeffType> coefficients,
                                   std::unique_ptr<CTCoeffStrategy> strategy)
    : MIDownwardsClosure(mis), strategy_(std::move(strategy)) {
  assert(coefficients.size() == mis.size());

  std::vector<CTCoeffType> all(size(), 0);
  std::ranges::copy(coefficients, all.begin());
  strategy_->initialize(*this, std::move(all));
}

CTCoeffMIClosure::CTCoeffMIClosure(const LvlMIVec& mis, std::unique_ptr<CTCoeffStrategy> strategy)
    : MIDownwardsClosure(mis), strategy_(std::move(strategy)) {
  strategy_->compute(*this);
}

CTCoeffMIClosure::CTCoeffMIClosure(const CTCoeffMIClosure& other)
    : MIDownwardsClosure(other), strategy_(other.strategy_->clone()) {}

/// Clones first, so an exception from the clone leaves this object unchanged.
CTCoeffMIClosure& CTCoeffMIClosure::operator=(const CTCoeffMIClosure& other) {
  if (this == &other) return *this;
  std::unique_ptr<CTCoeffStrategy> strategy = other.strategy_->clone();
  MIDownwardsClosure::operator=(other);
  strategy_ = std::move(strategy);
  return *this;
}

std::pair<LvlMIVec, std::vector<CTCoeffType>> CTCoeffMIClosure::tensorGrids(
    const bool nonZeroOnly) const {
  const std::span<const CTCoeffType> all = coefficients();
  const size_t nTG = nonZeroOnly
                         ? all.size() - static_cast<size_t>(std::ranges::count(all, CTCoeffType{0}))
                         : all.size();

  std::pair<LvlMIVec, std::vector<CTCoeffType>> result{LvlMIVec(nDim(), nTG), {}};
  result.second.reserve(nTG);
  LvlType* out = result.first.data();

  for (size_t idx = 0; idx < all.size(); idx++) {
    if (nonZeroOnly && all[idx] == 0) continue;
    out = std::ranges::copy((*this)[idx], out).out;
    result.second.push_back(all[idx]);
  }

  return result;
}

size_t CTCoeffMIClosure::insert(const std::span<const LvlType> mi, const uint64_t hash) {
  const size_t idx = MIDownwardsClosure::insert(mi, hash);
  strategy_->inserted(*this, idx);
  return idx;
}

size_t CTCoeffMIClosure::memoryBytes() const noexcept {
  return MIDownwardsClosure::memoryBytes() + strategy_->memoryBytes();
}

}  // namespace combigrid
}  // namespace sgpp
