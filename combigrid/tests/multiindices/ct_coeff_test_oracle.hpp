// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file ct_coeff_test_oracle.hpp
 * @brief Test oracle of the combination coefficients of a downwards-closed multi-index set,
 * independent of the module's closure types (standard containers only).
 */
#pragma once

#include <cstddef>
#include <cstdint>
#include <sgpp/combigrid/multiindices/multiindex_vector.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <unordered_map>
#include <vector>

namespace ct_coeff_test_oracle {

/// FNV-1a hash of a multi-index (std::unordered_map key).
struct MIKeyHash {
  size_t operator()(const std::vector<sgpp::combigrid::LvlType>& mi) const noexcept {
    uint64_t hash = 1469598103934665603ULL;
    for (const sgpp::combigrid::LvlType lvl : mi) hash = (hash ^ lvl) * 1099511628211ULL;
    return static_cast<size_t>(hash);
  }
};

/**
 * Coefficients of the standard combination technique of the downwards-closed set @p mis, by
 * index: after sweep k, c(l) = c(l) - c(l + e_k) (0 if absent), starting from 1, i.e.
 * c(l) = sum over e in {0,1}^d with l + e in the set of (-1)^|e|_1.
 */
inline std::vector<sgpp::combigrid::CTCoeffType> ctCoeffsOf(
    const sgpp::combigrid::LvlMIVecView mis) {
  using Key = std::vector<sgpp::combigrid::LvlType>;
  const size_t nMI = mis.nMI(), nDim = mis.nDim();
  std::unordered_map<Key, size_t, MIKeyHash> index;
  for (size_t i = 0; i < nMI; i++) index.emplace(Key(mis[i].begin(), mis[i].end()), i);

  std::vector<sgpp::combigrid::CTCoeffType> cur(nMI, 1), next(nMI);
  for (size_t dim = 0; dim < nDim; dim++) {
    for (size_t i = 0; i < nMI; i++) {
      Key forward(mis[i].begin(), mis[i].end());
      forward[dim]++;
      const auto it = index.find(forward);
      next[i] = cur[i] - (it == index.end() ? 0 : cur[it->second]);
    }
    cur.swap(next);
  }
  return cur;
}

/// @copydoc ctCoeffsOf(sgpp::combigrid::LvlMIVecView)
inline std::vector<sgpp::combigrid::CTCoeffType> ctCoeffsOf(const sgpp::combigrid::LvlMIVec& mis) {
  return ctCoeffsOf(mis.getView());
}

}  // namespace ct_coeff_test_oracle
