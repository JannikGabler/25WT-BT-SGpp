// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file proto_engine.hpp
 * @brief WP-118 prototype of the refinement engine on DenseClosure (dense keys only), same
 * algorithm as tools::dim_adapt_ref::DimAdaptRefEngine for the budget / maxLevel / bulk criteria
 * (no tolerance, no time limit; the synthetic indicator is inlined, no virtual hooks).
 *
 * Differences that are the point of the prototype:
 * - one set type (dense levels + hash index), coefficients a separate vector (composition);
 * - no forward lookup before a candidate (an active multi-index never has a forward neighbour in
 *   the set: optional via checkForward to measure its cost);
 * - candidates are (dimension) only: no candidate key buffers; the point count of a candidate is
 *   O(1) from its parent's (n(l + 1) / n(l) in one dimension);
 * - optional: the state (closure, coefficients, active flags, counts) is handed in / kept, so a
 *   call on a grid that kept it needs no reconstruction.
 */
#pragma once

#include <algorithm>
#include <cmath>
#include <cstring>
#include <limits>
#include <sgpp/combigrid/grids/sparse_grid_base.hpp>
#include <sgpp/combigrid/miscellaneous/sparse_grid_nodes/sparse_grid_nodes_handler.hpp>
#include <sgpp/combigrid/tools/sparse_grid_generation/sparse_grid_node_generation.hpp>
#include <utility>
#include <vector>

#include "dense_closure.hpp"

namespace wp118 {

using sgpp::combigrid::SGCoreAttributes;
using sgpp::combigrid::SparseGridBase;

struct ProtoCriteria {
  size_t maxTensorGrids = std::numeric_limits<size_t>::max();
  size_t maxEvaluations = std::numeric_limits<size_t>::max();
  LvlType maxLevel = std::numeric_limits<LvlType>::max();
  double bulkThreshold = 0.5;
  size_t maxBulk = 64;
};

/// The refinement state a grid could keep between calls.
struct ProtoState {
  explicit ProtoState(size_t d) : set(d) {}
  DenseClosure set;
  std::vector<CTCoeffType> coeffs;
  std::vector<uint8_t> active;
};

struct ProtoTimes {
  double indicatorSeconds = 0.0;
  size_t rounds = 0;
};

class ProtoEngine {
 public:
  ProtoEngine(const SparseGridBase& grid, const ProtoCriteria& c, bool checkForward)
      : grid_(grid),
        c_(c),
        d_(grid.nDim()),
        checkForward_(checkForward),
        st_(grid.nDim()),
        nodes_(grid.getNodeStorage()) {}

  /// Reconstructs the state from the grid's (non-zero) tensor grids.
  void reconstruct() {
    std::vector<CTCoeffType> in(grid_.getCoefficients().begin(), grid_.getCoefficients().end());
    closureOf(grid_.getLevels(), in, st_.set, st_.coeffs, st_.active);
    afterStateKnown();
  }

  /// Takes a kept state over (no reconstruction).
  void adopt(ProtoState&& state) {
    st_ = std::move(state);
    afterStateKnown();
  }

  /// Runs the call; @return the final state (for keeping).
  ProtoState& run() {
    computeInitialBatch();
    while (!stop()) runRound();
    return st_;
  }

  /// The result as the grid would assign it (non-zero coefficients).
  std::pair<LvlMIVec, std::vector<CTCoeffType>> tensorGrids(bool withZero) const {
    size_t n = 0;
    for (CTCoeffType c : st_.coeffs) n += withZero || c != 0;
    std::pair<LvlMIVec, std::vector<CTCoeffType>> r{LvlMIVec(d_, n), {}};
    LvlType* out = r.first.data();
    for (uint32_t i = 0; i < st_.set.size(); i++) {
      if (!withZero && st_.coeffs[i] == 0) continue;
      std::memcpy(out, st_.set.data(i), d_ * sizeof(LvlType));
      out += d_;
      r.second.push_back(st_.coeffs[i]);
    }
    return r;
  }

  const ProtoTimes& times() const { return times_; }
  size_t added() const { return added_; }

 private:
  void afterStateKnown() {
    updateNodes();
    counts_.resize(st_.set.size());
    for (uint32_t i = 0; i < st_.set.size(); i++) {
      size_t p = 1;
      const LvlType* mi = st_.set.data(i);
      for (size_t k = 0; k < d_; k++) p *= cnt_[k][mi[k]];
      counts_[i] = p;
    }
    ranking_.assign(st_.set.size(), 0.0);
    errors_.assign(st_.set.size(), 0.0);
    root_ = st_.set.find(std::vector<LvlType>(d_, 0).data(), 0);
  }

  void updateNodes() {
    bool covered = nodes_.nDim() == d_;
    LvlMIVec wanted(d_, 1);
    for (size_t k = 0; k < d_; k++) {
      const LvlType l = st_.set.maxLvl(k);
      wanted(0, k) = std::max(l, std::min<LvlType>(l + 1, c_.maxLevel));
      covered = covered && nodes_.maxLvl(k) >= wanted(0, k);
    }
    if (covered) return;
    nodes_ = sgpp::combigrid::tools::sparse_grid_node_generation::genSGNodesHandler(
        grid_.getCoreAttributes(), wanted, false, grid_.getNodeStorage());
    cnt_.assign(d_, {});
    for (size_t k = 0; k < d_; k++)
      for (LvlType l = 0; l <= nodes_.maxLvl(k); l++) cnt_[k].push_back(nodes_.nNodes(k, l));
  }

  /// Synthetic indicator of the WP-103 / WP-105 micro run (same operations in the same order).
  void indicator(uint32_t i) {
    double delta = 1.0, newPoints = 1.0;
    const LvlType* mi = st_.set.data(i);
    for (size_t k = 0; k < d_; k++) {
      if (mi[k] == 0) continue;
      delta *= std::pow(0.25, static_cast<double>(mi[k]) - 1.0) / static_cast<double>(k + 1);
      const double lvl = mi[k];
      newPoints *= (lvl == 0 ? 1.0 : double((size_t{2} << mi[k]) + 1)) -
                   (mi[k] - 1 == 0 ? 1.0 : double((size_t{2} << (mi[k] - 1)) + 1));
    }
    ranking_[i] = delta / newPoints;
    errors_[i] = delta;
  }

  void computeBatch(std::vector<uint32_t>& mis) {
    std::ranges::sort(mis, [this](uint32_t a, uint32_t b) {
      return counts_[a] != counts_[b] ? counts_[a] > counts_[b] : a < b;
    });
    const auto t0 = std::chrono::steady_clock::now();
    for (uint32_t i : mis) indicator(i);
    times_.indicatorSeconds +=
        std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
    for (uint32_t i : mis)
      if (st_.active[i] != 0 && refinable(i)) push(i);
  }

  void computeInitialBatch() {
    std::vector<uint32_t> mis;
    for (uint32_t i = 0; i < st_.set.size(); i++)
      if (st_.active[i]) mis.push_back(i);
    if (!st_.active[root_]) mis.push_back(root_);
    computeBatch(mis);
  }

  bool refinable(uint32_t i) const {
    const LvlType* mi = st_.set.data(i);
    bool below = false;
    for (size_t k = 0; k < d_; k++) {
      if (mi[k] > c_.maxLevel) return false;
      below = below || mi[k] < c_.maxLevel;
    }
    return below;
  }

  // Heap with the lexicographic tie-break (dim 0 most significant, smaller first).
  bool after(const std::pair<double, uint32_t>& a, const std::pair<double, uint32_t>& b) const {
    if (a.first != b.first) return a.first < b.first;
    const LvlType *x = st_.set.data(b.second), *y = st_.set.data(a.second);
    return std::lexicographical_compare(x, x + d_, y, y + d_);
  }
  void push(uint32_t i) {
    heap_.push_back({ranking_[i], i});
    std::ranges::push_heap(heap_, [this](auto& a, auto& b) { return after(a, b); });
  }
  uint32_t pop() {
    std::ranges::pop_heap(heap_, [this](auto& a, auto& b) { return after(a, b); });
    const uint32_t i = heap_.back().second;
    heap_.pop_back();
    return i;
  }

  bool stop() {
    if (budgetStop_) return true;
    if (heap_.empty()) return true;
    if (added_ >= c_.maxTensorGrids) return true;
    if (requested_ >= c_.maxEvaluations) return true;
    return false;
  }

  void runRound() {
    bulk_.clear();
    const double thr = c_.bulkThreshold > 0 ? c_.bulkThreshold * heap_.front().first : 0.0;
    while (!heap_.empty() && bulk_.size() < c_.maxBulk && heap_.front().first >= thr)
      bulk_.push_back(pop());
    newMIs_.clear();
    size_t pos = 0, nOld = 0;
    while (pos < bulk_.size() && refineOne(bulk_[pos])) pos++, nOld++;
    for (; pos < bulk_.size(); pos++) push(bulk_[pos]);
    if (nOld == 0) return;
    times_.rounds++;
    if (newMIs_.empty()) return;
    updateNodes();
    computeBatch(newMIs_);
  }

  bool refineOne(uint32_t i) {
    st_.active[i] = 0;
    collect(i);
    size_t pts = 0;
    for (const auto& [k, p] : cand_) pts += p;
    if (cand_.size() > c_.maxTensorGrids - added_ || pts > c_.maxEvaluations - requested_) {
      budgetStop_ = true;
      st_.active[i] = 1;
      return false;
    }
    for (const auto& [k, p] : cand_) {
      const uint32_t j = st_.set.insertNeighbour(i, k, st_.set.data(i)[k] + 1);
      st_.coeffs.push_back(0);
      addCTIncrement(st_.set, j, st_.coeffs, probe_, supp_);
      st_.active.push_back(1);
      counts_.push_back(p);
      ranking_.push_back(0.0);
      errors_.push_back(0.0);
      requested_ += p;
      newMIs_.push_back(j);
    }
    added_ += cand_.size();
    return true;
  }

  /// Admissible forward neighbours of @p i: (dimension, point count).
  void collect(uint32_t i) {
    cand_.clear();
    const LvlType* mi = st_.set.data(i);
    supp_.clear();
    for (uint32_t k = 0; k < d_; k++)
      if (mi[k] != 0) supp_.push_back(k);
    probe_.assign(mi, mi + d_);
    for (uint32_t k = 0; k < d_; k++) {
      const LvlType l = probe_[k] + 1;
      if (l > c_.maxLevel) continue;
      if (checkForward_ && st_.set.findNeighbour(i, k, l) != DenseClosure::NONE) continue;
      assert(st_.set.findNeighbour(i, k, l) == DenseClosure::NONE);
      const uint64_t h = changedHash(st_.set.hash(i), k, l - 1, l);
      probe_[k] = l;
      bool ok = true;
      for (const uint32_t j : supp_) {  // backward neighbours of the candidate except in k
        if (j == k) continue;
        const LvlType lj = probe_[j];
        probe_[j] = lj - 1;
        const uint32_t b = st_.set.find(probe_.data(), changedHash(h, j, lj, lj - 1));
        probe_[j] = lj;
        if (b == DenseClosure::NONE || st_.active[b] != 0) {
          ok = false;
          break;
        }
      }
      probe_[k] = l - 1;
      if (ok) cand_.push_back({k, counts_[i] / cnt_[k][l - 1] * cnt_[k][l]});
    }
  }

  const SparseGridBase& grid_;
  ProtoCriteria c_;
  size_t d_;
  bool checkForward_;
  ProtoState st_;
  sgpp::combigrid::misc::SGNodesHandler nodes_;
  std::vector<std::vector<size_t>> cnt_;
  std::vector<size_t> counts_;
  std::vector<double> ranking_, errors_;
  std::vector<std::pair<double, uint32_t>> heap_;
  std::vector<uint32_t> bulk_, newMIs_, supp_;
  std::vector<LvlType> probe_;
  std::vector<std::pair<uint32_t, size_t>> cand_;
  uint32_t root_ = 0;
  bool budgetStop_ = false;
  size_t added_ = 0, requested_ = 0;
  ProtoTimes times_;
};

}  // namespace wp118
