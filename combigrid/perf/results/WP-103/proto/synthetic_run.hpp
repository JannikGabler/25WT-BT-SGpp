// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file synthetic_run.hpp
 * @brief WP-103 prototype: a synthetic Gerstner-Griebel run (bulk theta = 0.5, maxBulk = 64,
 * profit = |Delta| / new points, product-form |Delta| = prod_k (k+1)^-alpha rho^(l_k - 1) over
 * l_k > 0) on the prototype set; CC nodes, doubling growth, boundary offset 1, [0, 1]^d.
 */
#pragma once

#include <sgpp_combigrid.hpp>

#include <chrono>
#include <cmath>
#include <cstring>
#include <queue>
#include <utility>
#include <vector>

#include "engine_proto.hpp"

namespace {

using namespace sgpp::combigrid;  // NOLINT(build/namespaces)

double now() {
  return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch())
      .count();
}

void configure(SGCoreAttributes& attrs) {
  attrs.setDomain(std::pair<double, double>{0.0, 1.0});
  attrs.setNodeFamily(getClenshawCurtisNodes());
  attrs.setLvl2GPCntFunc(doublingLvl2GPCntFunction);
  attrs.setBoundaryLevelOffset(1);
}

/// Total 1D node count at offset 1 with doubling growth, and the nested new nodes.
size_t nNodes(const LvlType l) { return l == 0 ? 1 : (size_t{2} << l) + 1; }
size_t nNew(const LvlType l) { return l == 0 ? 1 : nNodes(l) - nNodes(l - 1); }

struct RunResult {
  proto::MISet set;
  std::vector<size_t> roundEnds;
  double seconds = 0;
  size_t newPoints = 0, requestedPoints = 0;
};

struct Synthetic {
  size_t nDim;
  double alpha, rho;
  double delta(const LvlType* l) const {
    double v = 1;
    for (size_t k = 0; k < nDim; k++)
      if (l[k] > 0) v *= std::pow(static_cast<double>(k + 1), -alpha) * std::pow(rho, l[k] - 1);
    return v;
  }
  double priority(const LvlType* l) const {
    double pts = 1;
    for (size_t k = 0; k < nDim; k++) pts *= static_cast<double>(nNew(l[k]));
    return delta(l) / pts;
  }
};

/// Admissible: every backward neighbour of m is in the set and old (not active).
bool admissible(const proto::MISet& set, const std::vector<char>& active, std::vector<LvlType>& m,
                const uint64_t hm) {
  for (size_t j = 0; j < set.nDim(); j++) {
    if (m[j] == 0) continue;
    const LvlType old = m[j];
    m[j] = old - 1;
    const uint32_t b = set.find(m.data(), hm - proto::term(j, old) + proto::term(j, old - 1));
    m[j] = old;
    if (b == proto::MISet::NONE || active[b]) return false;
  }
  return true;
}

RunResult runGG(const Synthetic& ind, const size_t budget) {
  const size_t nDim = ind.nDim;
  RunResult r{proto::MISet(nDim), {}, 0, 0, 0};
  std::vector<char> active;
  std::vector<double> prio;
  using Entry = std::pair<double, uint32_t>;
  std::priority_queue<Entry> heap;
  std::vector<LvlType> scratch(nDim), m(nDim);
  std::vector<size_t> supp;
  const double t0 = now();

  const auto add = [&](const LvlType* l) {
    const uint32_t idx = r.set.insert(l, scratch, supp);
    active.push_back(1);
    prio.push_back(ind.priority(l));
    heap.push({prio.back(), idx});
    size_t nw = 1, rq = 1;
    for (size_t k = 0; k < nDim; k++) nw *= nNew(l[k]), rq *= nNodes(l[k]);
    r.newPoints += nw;
    r.requestedPoints += rq;
  };

  std::vector<LvlType> root(nDim, 0);
  add(root.data());
  std::vector<uint32_t> bulk;
  while (!heap.empty() && r.newPoints < budget) {
    const double best = heap.top().first;
    bulk.clear();
    while (!heap.empty() && heap.top().first >= 0.5 * best && bulk.size() < 64) {
      bulk.push_back(heap.top().second);
      heap.pop();
    }
    for (const uint32_t b : bulk) active[b] = 0;
    for (const uint32_t b : bulk) {
      for (size_t k = 0; k < nDim; k++) {
        std::memcpy(m.data(), r.set.mi(b), nDim * sizeof(LvlType));
        const LvlType old = m[k];
        m[k] = old + 1;
        const uint64_t hm = r.set.hashOf(b) - proto::term(k, old) + proto::term(k, old + 1);
        if (r.set.find(m.data(), hm) != proto::MISet::NONE) continue;
        if (!admissible(r.set, active, m, hm)) continue;
        add(m.data());
      }
    }
    r.roundEnds.push_back(r.set.size());
  }
  r.seconds = now() - t0;
  return r;
}

}  // namespace
