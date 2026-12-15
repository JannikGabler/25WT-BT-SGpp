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
#include <optional>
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
      nNonZeroPrefix_(other.nNonZeroPrefix_),
      sumLexRanges_(other.sumLexRanges_) {}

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

/// Checked first (complete grids are generated in order; a sort of a sorted set permutes
/// nothing); the sum-lex ranges of the new order are recorded for the next call.
size_t CTCoeffMIClosure::sortLargestFirst(const std::span<const size_t> nGP) {
  assert(nGP.size() == size());

  const size_t nNonZero = static_cast<size_t>(
      std::ranges::count_if(getCoefficients(), [](const CTCoeffType c) { return c != 0; }));
  std::array<size_t, 2> nHeads{};

  if (!isLargestFirst(nGP, nNonZero, nHeads)) {
    nHeads = permuteLargestFirst(nGP, nNonZero);
  }

  nNonZeroPrefix_ = nNonZero;
  sumLexRanges_ = {std::pair{nHeads[0], nNonZero}, std::pair{nNonZero + nHeads[1], size()}};
  return nNonZero;
}

/// The non-zero coefficients first, then each part's rows (contiguous) checked on their own.
bool CTCoeffMIClosure::isLargestFirst(const std::span<const size_t> nGP, const size_t nNonZero,
                                      std::array<size_t, 2>& nHeads) const {
  const std::span<const CTCoeffType> coeffs = currentCoefficients();
  if (!std::ranges::all_of(coeffs.first(nNonZero), [](const CTCoeffType c) { return c != 0; })) {
    return false;
  }

  const std::array<size_t, 3> bounds{0, nNonZero, size()};
  for (size_t part = 0; part < 2; part++) {
    const size_t begin = bounds[part], n = bounds[part + 1] - begin;
    const std::optional<size_t> heads = tools::sparse_grid::headCountIfLargestFirst(
        getMIs().subview(begin, n), nGP.subspan(begin, n), getLvlSums().subspan(begin, n));

    if (!heads.has_value()) {
      return false;
    }

    nHeads[part] = *heads;
  }
  return true;
}

/// One order of the whole set: the indices of each part (stable partition by coefficient), each
/// part ordered with the sum-lex ranges of the previous order, then one permutation.
std::array<size_t, 2> CTCoeffMIClosure::permuteLargestFirst(const std::span<const size_t> nGP,
                                                            const size_t nNonZero) {
  const std::span<const CTCoeffType> coeffs = currentCoefficients();
  std::vector<size_t> order(size());
  for (size_t idx = 0, nonZero = 0, zero = nNonZero; idx < size(); idx++) {
    order[coeffs[idx] != 0 ? nonZero++ : zero++] = idx;
  }

  const std::array<size_t, 3> bounds{0, nNonZero, size()};
  std::array<size_t, 2> nHeads{};
  for (size_t part = 0; part < 2; part++) {
    const size_t begin = bounds[part], n = bounds[part + 1] - begin;
    nHeads[part] = tools::sparse_grid::largestFirstOrder(getMIs(), nGP, getLvlSums(), sumLexRanges_,
                                                         std::span(order).subspan(begin, n));
  }

  permute(order);
  return nHeads;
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
    tools::permuteRows(order, visited, std::span(coefficients_));
  }

  nNonZeroPrefix_ = UNSORTED;
  sumLexRanges_ = {};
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
