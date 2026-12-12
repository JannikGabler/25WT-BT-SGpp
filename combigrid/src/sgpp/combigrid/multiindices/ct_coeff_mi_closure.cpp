// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <numeric>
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
    : CTCoeffMIClosure(MIDownwardsClosure(std::move(mis), assumeDownwardsClosed),
                       std::move(strategy)) {}

CTCoeffMIClosure::CTCoeffMIClosure(LvlMIVec closedMIs, std::vector<CTCoeffType> coefficients,
                                   std::unique_ptr<CTCoeffStrategy> strategy)
    : CTCoeffMIClosure(MIDownwardsClosure(std::move(closedMIs), /*assumeDownwardsClosed=*/true),
                       std::move(coefficients), std::move(strategy)) {}

CTCoeffMIClosure::CTCoeffMIClosure(MIDownwardsClosure closure,
                                   std::unique_ptr<CTCoeffStrategy> strategy)
    : MIDownwardsClosure(std::move(closure)),
      strategy_(std::move(strategy)),
      coefficientsCurrent_(false) {
  computeCoefficients();
}

CTCoeffMIClosure::CTCoeffMIClosure(MIDownwardsClosure closure,
                                   std::vector<CTCoeffType> coefficients,
                                   std::unique_ptr<CTCoeffStrategy> strategy)
    : MIDownwardsClosure(std::move(closure)),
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

/// A stable partition first if a multi-index with coefficient 0 precedes one with a non-zero
/// coefficient (not for generated complete grids: their generator emits the parts in order).
size_t CTCoeffMIClosure::sortTensorGrids(const std::span<size_t> nGP,
                                         const std::span<size_t> lvlSums) {
  assert(nGP.size() == size() && lvlSums.size() == size());

  const size_t nNonZero = partitionByCoefficient(nGP, lvlSums);
  const std::array<size_t, 3> bounds{0, nNonZero, size()};
  std::vector<size_t> order;  // empty: identity

  for (size_t part = 0; part < 2; part++) {
    const size_t begin = bounds[part], n = bounds[part + 1] - begin;
    const std::vector<size_t> partOrder = tools::sparse_grid::largestFirstOrder(
        levels().getView().subview(begin, n), nGP.subspan(begin, n), lvlSums.subspan(begin, n));

    if (!partOrder.empty()) {
      if (order.empty()) {
        order.resize(size());
        std::iota(order.begin(), order.end(), size_t{0});
      }

      for (size_t i = 0; i < n; i++) {
        order[begin + i] = begin + partOrder[i];
      }
    }
  }

  if (!order.empty()) permute(order);
  nNonZeroPrefix_ = nNonZero;
  return nNonZero;
}

/// Stable: each part keeps the relative order of its multi-indices.
size_t CTCoeffMIClosure::partitionByCoefficient(const std::span<size_t> nGP,
                                                const std::span<size_t> lvlSums) {
  const std::span<const CTCoeffType> coeffs = getCoefficients();
  const auto isNonZero = [](const CTCoeffType c) { return c != 0; };
  const auto nNonZero = static_cast<size_t>(std::ranges::count_if(coeffs, isNonZero));

  if (std::ranges::all_of(coeffs.first(nNonZero), isNonZero)) {
    return nNonZero;
  }

  std::vector<size_t> order(size());
  for (size_t idx = 0, nonZero = 0, zero = nNonZero; idx < size(); idx++) {
    order[isNonZero(coeffs[idx]) ? nonZero++ : zero++] = idx;
  }
  permute(order);

  std::vector<uint8_t> visited;
  tools::permuteRows(nGP, order, visited);
  tools::permuteRows(lvlSums, order, visited);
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

  if (coefficientsCurrent_.isSet()) {
    std::vector<uint8_t> visited;
    tools::permuteRows(std::span(coefficients_), order, visited);
  }

  nNonZeroPrefix_ = UNSORTED;
}

bool CTCoeffMIClosure::operator==(const CTCoeffMIClosure& other) const {
  return MIDownwardsClosure::operator==(other) &&
         std::ranges::equal(getCoefficients(), other.getCoefficients());
}

size_t CTCoeffMIClosure::memoryBytes() const noexcept {
  return MIDownwardsClosure::memoryBytes() + coefficients_.capacity() * sizeof(CTCoeffType) +
         strategy_->memoryBytes();
}

}  // namespace combigrid
}  // namespace sgpp
