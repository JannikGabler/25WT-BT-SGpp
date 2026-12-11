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
#include <sgpp/combigrid/tools/permutation/permute_rows.hpp>
#include <sgpp/combigrid/tools/sparse_grid/tensor_grid_order.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <utility>
#include <vector>

namespace sgpp {
namespace combigrid {

CTCoeffMIClosure::CTCoeffMIClosure(const size_t nDim, std::unique_ptr<CTCoeffStrategy> strategy)
    : MIDownwardsClosure(nDim),
      strategy_(std::move(strategy)),
      coefficientsCurrent_(true),
      nNonZeroPrefix_(0) {}  // the empty set is sorted

CTCoeffMIClosure::CTCoeffMIClosure(LvlMIVec mis, const bool assumeDownwardsClosed,
                                   std::unique_ptr<CTCoeffStrategy> strategy)
    : MIDownwardsClosure(std::move(mis), assumeDownwardsClosed),
      strategy_(std::move(strategy)),
      coefficientsCurrent_(false) {
  computeCoefficients();
}

CTCoeffMIClosure::CTCoeffMIClosure(LvlMIVec closedMIs, std::vector<CTCoeffType> coefficients,
                                   std::unique_ptr<CTCoeffStrategy> strategy)
    : MIDownwardsClosure(std::move(closedMIs), /*assumeDownwardsClosed=*/true),
      strategy_(std::move(strategy)),
      coefficients_(std::move(coefficients)),
      coefficientsCurrent_(true) {
  assert(coefficients_.size() == size());
}

CTCoeffMIClosure::CTCoeffMIClosure(const CTCoeffMIClosure& other)
    : MIDownwardsClosure(other),
      strategy_(other.strategy_->clone()),
      coefficients_(other.coefficients_),
      coefficientsCurrent_(other.coefficientsCurrent_),
      nNonZeroPrefix_(other.nNonZeroPrefix_) {}

/// Copies into temporaries first, so an exception leaves this object unchanged.
CTCoeffMIClosure& CTCoeffMIClosure::operator=(const CTCoeffMIClosure& other) {
  if (this == &other) return *this;

  CTCoeffMIClosure copy(other);
  *this = std::move(copy);
  return *this;
}

/// Runs under the closure's once flag: concurrent readers wait, a throwing computation leaves
/// the coefficients outdated.
void CTCoeffMIClosure::computeCoefficients() const {
  coefficientsCurrent_.callOnce([this]() { strategy_->compute(*this, coefficients_); });
}

/// The two parts are sorted separately and concatenated; one permutation reorders everything.
size_t CTCoeffMIClosure::sortTensorGrids(const std::span<const size_t> nGP,
                                         const std::span<const size_t> lvlSums) {
  assert(nGP.size() == size() && lvlSums.size() == size());

  const std::span<const CTCoeffType> coeffs = coefficients();
  std::vector<size_t> nonZero, zero;
  nonZero.reserve(size());
  for (size_t idx = 0; idx < size(); idx++) (coeffs[idx] != 0 ? nonZero : zero).push_back(idx);
  const size_t nNonZero = nonZero.size();

  const LvlMIVecView view = levels().getView();
  std::vector<size_t> order =
      tools::sparse_grid::canonicalOrder(view, nGP, lvlSums, std::move(nonZero));
  if (!zero.empty()) {
    const std::vector<size_t> rest =
        tools::sparse_grid::canonicalOrder(view, nGP, lvlSums, std::move(zero));
    order.insert(order.end(), rest.begin(), rest.end());
  }

  bool identity = true;
  for (size_t idx = 0; identity && idx < order.size(); idx++) identity = order[idx] == idx;
  if (!identity) permute(order);
  nNonZeroPrefix_ = nNonZero;
  return nNonZero;
}

/// An outdated set stays outdated (the strategy is not asked; the next read computes everything);
/// the new entry keeps the coefficients in step with the set either way.
size_t CTCoeffMIClosure::insert(const std::span<const LvlType> mi, const uint64_t hash) {
  const size_t idx = MIDownwardsClosure::insert(mi, hash);
  nNonZeroPrefix_ = UNSORTED;
  coefficients_.push_back(0);
  if (coefficientsCurrent_.isSet() && !strategy_->inserted(*this, idx, coefficients_)) {
    coefficientsCurrent_.reset(false);
  }
  return idx;
}

void CTCoeffMIClosure::permute(const std::span<const size_t> order) {
  MIDownwardsClosure::permute(order);
  if (coefficientsCurrent_.isSet()) tools::permuteEntries(coefficients_, order);
  nNonZeroPrefix_ = UNSORTED;
}

bool CTCoeffMIClosure::operator==(const CTCoeffMIClosure& other) const {
  return MIDownwardsClosure::operator==(other) &&
         std::ranges::equal(coefficients(), other.coefficients());
}

size_t CTCoeffMIClosure::memoryBytes() const noexcept {
  return MIDownwardsClosure::memoryBytes() + coefficients_.capacity() * sizeof(CTCoeffType) +
         strategy_->memoryBytes();
}

}  // namespace combigrid
}  // namespace sgpp
