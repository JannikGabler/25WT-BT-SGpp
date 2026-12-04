// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file bench_architecture.cpp
 * @brief WP-103: per-call costs of the two grid architectures for dimension-adaptive refinement.
 *
 * 1. Runs a synthetic Gerstner-Griebel refinement (bulk theta = 0.5, maxBulk = 64; profit =
 *    |Delta| / new points with a product-form increment) on the prototype set (engine_proto.hpp)
 *    and times its bookkeeping (insert + incremental coefficients + admissibility).
 * 2. For prefixes of the insertion order (each prefix is downwards closed) times what one
 *    refinement call costs at its start / end with today's library:
 *    - rebuild as a user loop does today: SparseGrid(MIVecSGGenInstr) (closure + computeCTCoeffs),
 *    - new grid from (MIs, coefficients) through an owning instruction without closure /
 *      computeCTCoeffs (variant 2; also the work of an in-place "replace internals" variant),
 *    - its parts: node slots (genSGNodesHandler), the rest (meta values: sizes, TG order),
 *    - reconstructing the engine state from the grid (SG: closure of the stored MIs; DSG: none)
 *      with "maximal MIs = active",
 *    - rebuilding the operator data that a grown grid invalidates (SG weight table, DSG quad
 *      index).
 *    Checks: incremental coefficients == tools::computeCTCoeffs; new grid == rebuilt grid
 *    (MIs, coefficients) and quadrature(new) == quadrature(rebuilt) within 1e-13.
 *
 * Usage: bench_architecture <nDim> <newPointBudget> <alpha> <rho>
 */

#include <sgpp_combigrid.hpp>

#include <sgpp/combigrid/miscellaneous/data_contexts/deltas_sparse_grid_quadrature_index.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/quadrature_weight_table.hpp>
#include <sgpp/combigrid/tools/combitech_coefficients/combitech_coefficients.hpp>
#include <sgpp/combigrid/tools/parallel/parallel_exception_capture.hpp>
#include <sgpp/combigrid/tools/sparse_grid_generation/sparse_grid_node_generation.hpp>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <functional>
#include <map>
#include <queue>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

#include "engine_proto.hpp"
#include "synthetic_run.hpp"

using namespace sgpp::combigrid;  // NOLINT(build/namespaces)
using sgpp::base::DataVector;

namespace {

double timeIt(const int reps, const std::function<void()>& call) {
  std::vector<double> times;
  for (int r = 0; r < reps; r++) {
    const double t0 = now();
    call();
    times.push_back(now() - t0);
  }
  std::ranges::sort(times);
  return times[times.size() / 2];
}

/**
 * Owning generation instruction: returns a precomputed (downwards-closed) set with its
 * coefficients, without closure / computeCTCoeffs (variant 2 with zero library changes).
 */
class PrecomputedGenInstr : public SGGenInstr {
 public:
  PrecomputedGenInstr(const SGCoreAttributes& attrs, LvlMIVec mis, std::vector<CTCoeffType> c)
      : SGGenInstr(attrs.nDim()), mis_(std::move(mis)), coeffs_(std::move(c)) {
    static_cast<SGCoreAttributes&>(*this) = attrs;
  }
  LvlMIVec genFullMIVec() const override { return mis_; }
  LvlMIVec genReducedMIVec() const override { return genReducedMIVecWithCoeffs().first; }
  std::pair<LvlMIVec, std::vector<CTCoeffType>> genFullMIVecWithCoeffs() const override {
    return {mis_, coeffs_};
  }
  std::pair<LvlMIVec, std::vector<CTCoeffType>> genReducedMIVecWithCoeffs() const override {
    size_t n = 0;
    for (const CTCoeffType c : coeffs_) n += (c != 0);
    LvlMIVec out(mis_.nDim(), n);
    std::vector<CTCoeffType> c(n);
    size_t w = 0;
    for (size_t i = 0; i < coeffs_.size(); i++) {
      if (coeffs_[i] == 0) continue;
      out.setMI(w, mis_[i]);
      c[w++] = coeffs_[i];
    }
    return {std::move(out), std::move(c)};
  }
  bool operator==(const SGGenInstr& other) const override { return this == &other; }

 private:
  LvlMIVec mis_;
  std::vector<CTCoeffType> coeffs_;
};

LvlMIVec prefixVec(const proto::MISet& set, const size_t n) {
  LvlMIVec v(set.nDim(), n);
  std::copy_n(set.flat().data(), n * set.nDim(), v.data());
  return v;
}

/// Engine state reconstruction: hash index of the set (coefficients known: 0 for MIs a SparseGrid
/// does not store) + "maximal MIs = active" by marking every backward neighbour non-maximal
/// (O(nnz) lookups per MI).
size_t reconstruct(const LvlMIVec& closure) {
  const size_t nDim = closure.nDim(), n = closure.nMI();
  proto::MISet s(nDim);
  for (size_t i = 0; i < n; i++) s.insertRaw(closure.data() + i * nDim, 0);
  std::vector<char> maximal(n, 1);
  std::vector<LvlType> scratch(nDim);
  for (size_t i = 0; i < n; i++) {
    std::memcpy(scratch.data(), s.mi(i), nDim * sizeof(LvlType));
    const uint64_t h = s.hashOf(i);
    for (size_t k = 0; k < nDim; k++) {
      const LvlType old = scratch[k];
      if (old == 0) continue;
      scratch[k] = old - 1;
      const uint32_t j = s.find(scratch.data(), h - proto::term(k, old) + proto::term(k, old - 1));
      scratch[k] = old;
      if (j != proto::MISet::NONE) maximal[j] = 0;
    }
  }
  return static_cast<size_t>(std::ranges::count(maximal, 1));
}

/// Sorted (MI, coefficient) pairs of a grid, for an O(n log n) equality check.
std::vector<std::pair<std::vector<LvlType>, CTCoeffType>> content(const SparseGridBase& g) {
  std::vector<std::pair<std::vector<LvlType>, CTCoeffType>> c;
  for (size_t i = 0; i < g.nTG(); i++) {
    const LvlMIView mi = g.getLevels()[i];
    c.emplace_back(std::vector<LvlType>(mi.begin(), mi.end()), g.getCoefficients()[i]);
  }
  std::ranges::sort(c);
  return c;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc < 5) return 2;
  const size_t nDim = std::stoul(argv[1]);
  const size_t budget = std::stoul(argv[2]);
  const Synthetic ind{nDim, std::stod(argv[3]), std::stod(argv[4])};
  std::printf("# SparseGrid move-constructible: %d, DeltasSparseGrid: %d\n",
              std::is_move_constructible_v<SparseGrid>,
              std::is_move_constructible_v<DeltasSparseGrid>);

  RunResult run = runGG(ind, budget);
  size_t maxNnz = 0, sumNnz = 0;
  for (size_t i = 0; i < run.set.size(); i++) {
    size_t nnz = 0;
    for (size_t k = 0; k < nDim; k++) nnz += run.set.mi(i)[k] > 0;
    maxNnz = std::max(maxNnz, nnz);
    sumNnz += nnz;
  }
  std::printf(
      "# d=%zu: %zu MIs, %zu rounds, %zu new points, %zu requested points; nnz mean %.2f max "
      "%zu\n# GG bookkeeping (insert + coeffs + admissibility + synthetic priority): %.3f ms = "
      "%.0f ns per MI = %.1f ns per new point\n",
      nDim, run.set.size(), run.roundEnds.size(), run.newPoints, run.requestedPoints,
      static_cast<double>(sumNnz) / static_cast<double>(run.set.size()), maxNnz, 1e3 * run.seconds,
      1e9 * run.seconds / static_cast<double>(run.set.size()),
      1e9 * run.seconds / static_cast<double>(run.newPoints));

  SGCoreAttributes attrs(nDim);
  configure(attrs);
  const SourceFunc func([nDim](const DataVector& x) {
    double s = 0;
    for (size_t k = 0; k < x.size(); k++) s += x[k] * x[k];
    return std::exp(-s / static_cast<double>(nDim));
  });

  std::printf("%7s %6s %6s | %8s %8s %8s | %8s %8s %8s %8s | %8s %8s %8s | %8s %8s | %s\n",
              "nMI", "nTGsg", "rounds", "rebuild", "coeffs", "closure", "newSG", "newDSG", "nodesSG",
              "metaSG", "reconSG", "reconDSG", "nMax", "wtabSG", "idxDSG", "check");
  std::vector<size_t> prefixes;
  for (size_t n = run.set.size(); n >= 100 && prefixes.size() < 3; n /= 3) prefixes.push_back(n);
  std::ranges::reverse(prefixes);
  for (const size_t n : prefixes) {
    const LvlMIVec vec = prefixVec(run.set, n);
    // Incremental coefficients of the prefix (re-inserted) vs. computeCTCoeffs
    proto::MISet inc(nDim);
    std::vector<LvlType> scratch(nDim);
    std::vector<size_t> supp;
    for (size_t i = 0; i < n; i++) inc.insert(vec.data() + i * nDim, scratch, supp);
    const std::vector<CTCoeffType> ref = tools::computeCTCoeffs(vec);
    const bool coeffsOK = ref == inc.coeffs();
    size_t rounds = std::ranges::upper_bound(run.roundEnds, n) - run.roundEnds.begin();

    const int reps = n <= 3000 ? 9 : 5;
    MIVecSGGenInstr mivecInstr(vec);
    static_cast<SGCoreAttributes&>(mivecInstr) = attrs;
    const double tRebuild = timeIt(reps, [&] { const SparseGrid sg(mivecInstr); });
    const double tCoeffs = timeIt(reps, [&] { (void)tools::computeCTCoeffs(vec); });
    const double tClosure = timeIt(reps, [&] { (void)vec.downwardsClosure(); });
    const PrecomputedGenInstr pre(attrs, vec, inc.coeffs());
    const double tNewSG = timeIt(reps, [&] { const SparseGrid sg(pre); });
    const double tNewDSG = timeIt(reps, [&] { const DeltasSparseGrid dsg(pre); });
    const SparseGrid sgNew(pre), sgRef(mivecInstr);
    const DeltasSparseGrid dsgNew(pre);
    const double tNodes = timeIt(reps, [&] {
      (void)tools::sparse_grid_node_generation::genSGNodesHandler(attrs, sgNew.getLevels(), false,
                                                                  getGlobalNodeStorage());
    });
    const double tReduce = timeIt(reps, [&] { (void)pre.genReducedMIVecWithCoeffs(); });
    const double tMeta = std::max(0.0, tNewSG - tNodes - tReduce);
    size_t nMax = 0;
    const double tReconSG = timeIt(reps, [&] {
      nMax = reconstruct(sgNew.getLevels().downwardsClosure());
    });
    const double tReconDSG = timeIt(reps, [&] { (void)reconstruct(dsgNew.getLevels()); });
    const LvlMIVec closureOfSG = sgNew.getLevels().downwardsClosure();
    const double tReconClosure = timeIt(reps, [&] { (void)reconstruct(closureOfSG); });
    const double tClosureSG = timeIt(reps, [&] { (void)sgNew.getLevels().downwardsClosure(); });
    const double tWTab = timeIt(reps, [&] {
      const misc::QuadWeightTable table(sgNew);
      tools::parallel::ParallelExceptionCapture ex;
#pragma omp parallel
      table.computeAllRows(ex);
    });
    const double tIdx = timeIt(reps, [&] { const misc::DSGQuadIndex idx(dsgNew); });

    const bool gridOK = content(sgNew) == content(sgRef);
    const double qNew = quadrature(func, sgNew), qRef = quadrature(func, sgRef);
    const DeltasSparseGrid dsgRef(mivecInstr);
    const double qDSG = quadrature(func, dsgNew), qDSGRef = quadrature(func, dsgRef);
    const bool quadOK = std::abs(qNew - qRef) <= 1e-13 * std::abs(qRef) &&
                        std::abs(qDSG - qDSGRef) <= 1e-13 * std::abs(qDSGRef) &&
                        std::abs(qDSG - qRef) <= 1e-10 * std::abs(qRef);
    std::printf(
        "%7zu %6zu %6zu | %8.3f %8.3f %8.3f | %8.3f %8.3f %8.3f %8.3f | %8.3f %8.3f %8zu | %8.3f "
        "%8.3f | coeffs %s grid %s quad %s (%.15e; rel. dev. new SG %.1e, new DSG vs. DSG %.1e, DSG vs. "
        "SG %.1e) | reconSG = closure(SG levels) %.3f ms + index %.3f ms\n",
        n, sgNew.nTG(), rounds, 1e3 * tRebuild, 1e3 * tCoeffs, 1e3 * tClosure, 1e3 * tNewSG,
        1e3 * tNewDSG, 1e3 * tNodes, 1e3 * tMeta, 1e3 * tReconSG, 1e3 * tReconDSG, nMax,
        1e3 * tWTab, 1e3 * tIdx, coeffsOK ? "OK" : "FAIL", gridOK ? "OK" : "FAIL",
        quadOK ? "OK" : "FAIL", qRef, std::abs(qNew - qRef) / std::abs(qRef),
        std::abs(qDSG - qDSGRef) / std::abs(qDSGRef), std::abs(qDSG - qRef) / std::abs(qRef),
        1e3 * tClosureSG, 1e3 * tReconClosure);
    std::fflush(stdout);
  }
  return 0;
}
