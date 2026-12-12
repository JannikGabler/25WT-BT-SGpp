// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file mi_closure_test_tools.hpp
 * @brief Helpers of the downwards-closure tests: random admissible insertion sequences, random
 * multi-index sets, brute-force set predicates and conversions.
 */
#pragma once

#include <cstddef>
#include <random>
#include <set>
#include <sgpp/combigrid/multiindices/multiindex_vector.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <vector>

namespace mi_closure_test {

using sgpp::combigrid::LvlMIVec;
using sgpp::combigrid::LvlMIView;
using sgpp::combigrid::LvlType;

using MI = std::vector<LvlType>;

inline LvlMIView viewOf(const MI& mi) { return LvlMIView(mi.data(), mi.size()); }

inline MI toMI(const LvlMIView mi) { return MI(mi.begin(), mi.end()); }

/// Whether every backward neighbour of @p mi is in @p set.
inline bool admissible(const std::set<MI>& set, const MI& mi) {
  for (size_t k = 0; k < mi.size(); k++) {
    if (mi[k] == 0) continue;
    MI back = mi;
    back[k]--;
    if (!set.contains(back)) return false;
  }
  return true;
}

/// Whether no forward neighbour of @p mi is in @p set.
inline bool maximal(const std::set<MI>& set, const MI& mi) {
  for (size_t k = 0; k < mi.size(); k++) {
    MI next = mi;
    next[k]++;
    if (set.contains(next)) return false;
  }
  return true;
}

/// Grows a random downwards-closed set of @p nMI multi-indices from the root (each step: a random
/// member plus a random unit vector, if new and admissible), in insertion order.
inline std::vector<MI> randomAdmissibleSequence(const size_t nDim, const size_t nMI,
                                                std::mt19937& rng) {
  std::vector<MI> order{MI(nDim, 0)};
  std::set<MI> set{order.front()};
  std::uniform_int_distribution<size_t> dimDist(0, nDim - 1);
  while (order.size() < nMI) {
    MI next = order[std::uniform_int_distribution<size_t>(0, order.size() - 1)(rng)];
    next[dimDist(rng)]++;
    if (set.contains(next) || !admissible(set, next)) continue;
    set.insert(next);
    order.push_back(next);
  }
  return order;
}

/// Up to @p nMI distinct random multi-indices with levels 0 ... @p maxLvl in up to @p nnz random
/// components each (not downwards closed in general; fewer if there are not that many: at most
/// 100 * nMI draws).
inline LvlMIVec randomMIs(const size_t nDim, const size_t nMI, const LvlType maxLvl,
                          const size_t nnz, std::mt19937& rng) {
  std::set<MI> seen;
  LvlMIVec result(nDim, 0);
  std::uniform_int_distribution<size_t> dimDist(0, nDim - 1);
  std::uniform_int_distribution<LvlType> lvlDist(0, maxLvl);
  for (size_t draw = 0; draw < 100 * nMI && result.size() < nMI; draw++) {
    MI mi(nDim, 0);
    for (size_t i = 0; i < nnz; i++) mi[dimDist(rng)] = lvlDist(rng);
    if (seen.insert(mi).second) result.push_back(viewOf(mi));
  }
  return result;
}

/// The multi-indices of @p mis as a set.
inline std::set<MI> toSet(const sgpp::combigrid::LvlMIVecView mis) {
  std::set<MI> set;
  for (size_t i = 0; i < mis.size(); i++) set.insert(toMI(mis[i]));
  return set;
}

/// The downwards closure of @p mis by brute force: the union of the boxes
/// @f$\{\vec{\ell}' : \vec 0 \le \vec{\ell}' \le \vec{\ell}\}@f$ of its multi-indices.
inline std::set<MI> bruteForceClosure(const sgpp::combigrid::LvlMIVecView mis) {
  std::set<MI> closure;
  for (size_t i = 0; i < mis.size(); i++) {
    const MI upper = toMI(mis[i]);
    MI cur(upper.size(), 0);
    while (true) {
      closure.insert(cur);
      size_t dim = 0;
      while (dim < cur.size() && cur[dim] == upper[dim]) cur[dim++] = 0;
      if (dim == cur.size()) break;
      cur[dim]++;
    }
  }
  return closure;
}

/// @p order[0, prefix) as an LvlMIVec.
inline LvlMIVec prefixOf(const std::vector<MI>& order, const size_t prefix) {
  LvlMIVec vec(order.front().size(), prefix);
  for (size_t i = 0; i < prefix; i++) vec.setMI(i, order[i]);
  return vec;
}

}  // namespace mi_closure_test
