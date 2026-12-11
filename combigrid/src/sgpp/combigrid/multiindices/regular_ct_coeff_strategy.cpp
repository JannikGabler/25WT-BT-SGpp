// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <bit>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <sgpp/combigrid/constants.hpp>
#include <sgpp/combigrid/miscellaneous/hashing/mi_hash.hpp>
#include <sgpp/combigrid/multiindices/mi_downwards_closure.hpp>
#include <sgpp/combigrid/multiindices/regular_ct_coeff_strategy.hpp>
#include <sgpp/combigrid/tools/permutation/permute_rows.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace sgpp {
namespace combigrid {

void RegularCTCoeffStrategy::initialize(const MIDownwardsClosure& closure,
                                        std::vector<CTCoeffType> coefficients) {
  assert(coefficients.size() == closure.size());
  coefficients_ = std::move(coefficients);
}

/**
 * After sweep k the coefficients are the alternating sums over the unit box of the first k
 * dimensions: c_k(l) = c_{k-1}(l) - c_{k-1}(l + e_k) (0 if absent), starting from 1. Each sweep is
 * parallel above a threshold (as @c tools::computeCTCoeffs); the index is built before, so the
 * lookups in the region cannot throw.
 */
void RegularCTCoeffStrategy::compute(const MIDownwardsClosure& closure) {
  const size_t nMI = closure.size();

  const bool parallel = nMI >= constants::ct_coefficients::MIN_MIS_FOR_CONCURRENCY;
  closure.ensureIndexed();
  coefficients_.assign(nMI, 1);
  std::vector<CTCoeffType> next(nMI);

  for (size_t dim = 0; dim < closure.nDim(); dim++) {
    if (closure.maxLvl(dim) == 0) continue;  // no forward neighbours in this dimension

#pragma omp parallel for schedule(static) if (parallel)
    for (size_t idx = 0; idx < nMI; idx++) {
      const size_t fwd = closure.forwardNeighbour(idx, dim);
      next[idx] = coefficients_[idx] -
                  (fwd == MIDownwardsClosure::NOT_FOUND ? CTCoeffType{0} : coefficients_[fwd]);
    }
    coefficients_.swap(next);
  }
}

/// A new multi-index starts with coefficient 1; its backward box gets the alternating updates.
void RegularCTCoeffStrategy::inserted(const MIDownwardsClosure& closure, const size_t idx) {
  assert(idx == coefficients_.size() && idx + 1 == closure.size());

  collectSupport(closure[idx]);

  if (support_.size() >= 63) throw std::length_error("multi-index with too many components");

  coefficients_.push_back(1);
  addToBackwardBox(closure, idx);
}

void RegularCTCoeffStrategy::collectSupport(const LvlMIView mi) {
  support_.clear();
  for (size_t dim = 0; dim < mi.size(); dim++) {
    if (mi[dim] != 0) support_.push_back(dim);
  }
}

/**
 * Gray-code walk over the subsets z of supp(l): step g toggles bit ctz(g) (component support[bit]
 * goes down by one when the bit turns on, up when it turns off), the parity alternates, and the
 * probe's hash follows from the previous one.
 */
void RegularCTCoeffStrategy::addToBackwardBox(const MIDownwardsClosure& closure, const size_t idx) {
  const LvlMIView mi = closure[idx];
  const uint64_t nSubsets = uint64_t{1} << support_.size();

  probe_.assign(mi.begin(), mi.end());
  uint64_t h = closure.hash(idx);
  CTCoeffType parity = 1;

  for (uint64_t g = 1; g < nSubsets; g++) {
    const auto bit = static_cast<size_t>(std::countr_zero(g));
    const bool on = (((g ^ (g >> 1)) >> bit) & 1) != 0;
    const size_t dim = support_[bit];
    const LvlType newLvl = on ? probe_[dim] - 1 : probe_[dim] + 1;

    h = misc::mi_hash::changedHash(h, dim, probe_[dim], newLvl);
    probe_[dim] = newLvl;
    parity = -parity;
    const size_t j = closure.find(probe_, h);
    assert(j != MIDownwardsClosure::NOT_FOUND);  // downwards closed
    coefficients_[j] += parity;
  }
}

void RegularCTCoeffStrategy::permute(const std::span<const size_t> order) {
  tools::permuteEntries(coefficients_, order);
}

std::span<const CTCoeffType> RegularCTCoeffStrategy::coefficients(
    const MIDownwardsClosure& closure) {
  assert(coefficients_.size() == closure.size());
  return coefficients_;
}

size_t RegularCTCoeffStrategy::memoryBytes() const noexcept {
  return coefficients_.capacity() * sizeof(CTCoeffType) + probe_.capacity() * sizeof(LvlType) +
         support_.capacity() * sizeof(size_t);
}

std::unique_ptr<CTCoeffStrategy> RegularCTCoeffStrategy::clone() const {
  return std::make_unique<RegularCTCoeffStrategy>(*this);
}

std::unique_ptr<CTCoeffStrategy> RegularCTCoeffStrategy::cloneWithoutState() const {
  return std::make_unique<RegularCTCoeffStrategy>();
}

}  // namespace combigrid
}  // namespace sgpp
