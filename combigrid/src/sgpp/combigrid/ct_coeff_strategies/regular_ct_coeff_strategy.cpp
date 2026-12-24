// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <cassert>
#include <cstddef>
#include <sgpp/combigrid/constants.hpp>
#include <sgpp/combigrid/ct_coeff_strategies/regular_ct_coeff_strategy.hpp>
#include <sgpp/combigrid/multiindices/mi_downwards_closure.hpp>
#include <sgpp/combigrid/tools/multiindex/backward_box.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <typeinfo>
#include <vector>

namespace sgpp {
namespace combigrid {

/**
 * After sweep k the coefficients are the alternating sums over the unit box of the first k
 * dimensions: c_k(l) = c_{k-1}(l) - c_{k-1}(l + e_k) (0 if absent), starting from 1. Each sweep is
 * parallel above @c constants::ct_coefficients::MIN_MIS_FOR_CONCURRENCY; the index is built before,
 * so the lookups in the region cannot throw.
 */
void RegularCTCoeffStrategy::compute(const MIDownwardsClosure& closure,
                                     std::vector<CTCoeffType>& coefficients) const {
  const size_t nMI = closure.size();

  const bool parallel = nMI >= constants::ct_coefficients::MIN_MIS_FOR_CONCURRENCY;
  closure.ensureIndexed();
  coefficients.assign(nMI, 1);
  std::vector<CTCoeffType> next(nMI);

  for (size_t dim = 0; dim < closure.nDim(); dim++) {
    if (closure.maxLvl(dim) == 0) continue;  // no forward neighbours in this dimension

    const CTCoeffType* const cur = coefficients.data();
    CTCoeffType* const nxt = next.data();
#pragma omp parallel for schedule(static) if (parallel)
    for (size_t idx = 0; idx < nMI; idx++) {
      const size_t fwd = closure.forwardNeighbour(idx, dim);
      nxt[idx] = cur[idx] - (fwd == MIDownwardsClosure::NOT_FOUND ? CTCoeffType{0} : cur[fwd]);
    }
    coefficients.swap(next);
  }
}

/// A new multi-index starts with coefficient 0 and gets + 1, its backward box the alternating
/// updates.
bool RegularCTCoeffStrategy::inserted(const MIDownwardsClosure& closure, const size_t idx,
                                      const std::span<CTCoeffType> coefficients) const {
  assert(idx + 1 == closure.size() && coefficients.size() == closure.size());
  assert(coefficients[idx] == 0);

  thread_local std::vector<LvlType> probe;  // An allocation per call: 5 % slower insertions
  probe.resize(closure.nDim());
  tools::mi::forEachInBackwardBox(closure, idx, probe,
                                  [&](const size_t j, const int sign) { coefficients[j] += sign; });
  return true;
}

bool RegularCTCoeffStrategy::operator==(const CTCoeffStrategyBase& other) const {
  if (typeid(*this) != typeid(RegularCTCoeffStrategy)) return this == &other;
  return typeid(other) == typeid(RegularCTCoeffStrategy);
}

}  // namespace combigrid
}  // namespace sgpp
