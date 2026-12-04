// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file indicator_proto.cpp
 * @brief WP-103: an indicator evaluates tensor grids of arbitrary multi-indices without the grid.
 *
 * The engine owns a node handler for (dimension, level) up to the set's maximum + 1 (headroom for
 * candidates; built by tools::sparse_grid_node_generation::genSGNodesHandler from one MI of the
 * maximal levels, lines from the global NodeStorage); the indicator owns its 1D weights per slot
 * (NodeFamily::getQuadRule(n, includeBoundary)) and runs the SG quadrature's per-tensor-grid
 * kernel (weighted_sum::setUpIterDims + sumOverRows) on TensorGridViews into the engine's slots.
 * Check: sum_l c_l Q_l == quadrature(f, grid) and textbookQuadrature(f, grid) of the SparseGrid of
 * the same set. Timing (1 thread): all Q_l vs. one quadrature call on the grid.
 *
 * Usage: indicator_proto <nDim> <newPointBudget> <alpha> <rho>
 */

#include <sgpp_combigrid.hpp>

#include <sgpp/combigrid/miscellaneous/data_scratches/quadrature_scratch.hpp>
#include <sgpp/combigrid/miscellaneous/operators/value_types/scalar_values.hpp>
#include <sgpp/combigrid/tools/operators/weighted_sum/weighted_sum_tools.hpp>
#include <sgpp/combigrid/tools/sparse_grid_generation/sparse_grid_node_generation.hpp>

#include <cmath>
#include <cstdio>
#include <string>
#include <vector>

#include "engine_proto.hpp"
#include "synthetic_run.hpp"

using sgpp::base::DataVector;

int main(int argc, char** argv) {
  if (argc < 5) return 2;
  const size_t nDim = std::stoul(argv[1]);
  const Synthetic ind{nDim, std::stod(argv[3]), std::stod(argv[4])};
  const RunResult run = runGG(ind, std::stoul(argv[2]));
  const proto::MISet& set = run.set;
  const size_t n = set.size();

  SGCoreAttributes attrs(nDim);
  configure(attrs);
  const SourceFunc func([nDim](const DataVector& x) {
    double s = 0;
    for (size_t k = 0; k < x.size(); k++) s += x[k] * x[k];
    return std::exp(-s / static_cast<double>(nDim));
  });

  // Engine-owned slots: levels 0 .. max + 1 per dimension (headroom for the next candidates)
  LvlMIVec maxVec(nDim, 1);
  for (size_t i = 0; i < n; i++)
    for (size_t k = 0; k < nDim; k++) maxVec(0, k) = std::max(maxVec(0, k), set.mi(i)[k] + 1);
  const double t0 = now();
  const misc::SGNodesHandler slots = tools::sparse_grid_node_generation::genSGNodesHandler(
      attrs, maxVec, false, getGlobalNodeStorage());
  // Indicator-owned weights per slot
  std::vector<std::vector<double>> weights(slots.nSlots());
  for (size_t k = 0; k < nDim; k++) {
    for (LvlType l = 0; l <= slots.maxLvl(k); l++) {
      std::vector<double>& w = weights[slots.slotIdx(k, l)];
      w.resize(slots.nNodes(k, l));
      attrs.getNodeFamilyForDim(k)
          ->getQuadRule(slots.nNodes(k, l), l >= attrs.getBoundaryLevelOffset())
          ->genWeightsInplace(w);
    }
  }
  const double tSetup = now() - t0;

  // Q_l of every MI of the set (as the indicator would per candidate batch)
  misc::QuadratureScratch scratch(nDim);
  std::vector<double> q(n);
  size_t points = 0;
  const double t1 = now();
  for (size_t i = 0; i < n; i++) {
    const LvlMIView mi(set.mi(i), nDim);
    const TensorGridView tg(mi, slots.firstSlotOfDim().data(), slots.domainSlots().data(), &slots);
    for (size_t k = 0; k < nDim; k++)
      scratch.rows.weightsOfDim[k] = weights[slots.slotIdx(k, mi[k])].data();
    tools::weighted_sum::setUpIterDims(tg, scratch.rows);
    q[i] = tools::weighted_sum::sumOverRows(misc::ScalarValues(func), scratch.rows);
    points += tg.nGP();
  }
  const double tQ = now() - t1;
  long double estimateL = 0;  // extended-precision sum (the library uses compensated sums)
  for (size_t i = 0; i < n; i++) estimateL += static_cast<long double>(set.coeffs()[i]) * q[i];
  const double estimate = static_cast<double>(estimateL);

  // Reference: the SparseGrid of the same set (the library's closure + coefficients)
  LvlMIVec vec(nDim, n);
  std::copy_n(set.flat().data(), n * nDim, vec.data());
  MIVecSGGenInstr instr(vec);
  static_cast<SGCoreAttributes&>(instr) = attrs;
  const SparseGrid sg(instr);
  const double t2 = now();
  const double qOp = quadrature(func, sg);
  const double tOp = now() - t2;
  const double qText = textbookQuadrature(func, sg);
  std::printf(
      "d=%zu: %zu MIs (SG: %zu TGs), %zu points over all MIs | setup (slots + weights) %.3f ms, "
      "all Q_l %.3f ms (%.1f ns per point), quadrature(sg) %.3f ms | sum c Q = %.15e, "
      "quadrature %.15e (rel. dev. %.1e), textbook %.15e (rel. dev. %.1e)\n",
      nDim, n, sg.nTG(), points, 1e3 * tSetup, 1e3 * tQ, 1e9 * tQ / static_cast<double>(points),
      1e3 * tOp, estimate, qOp, std::abs(estimate - qOp) / std::abs(qOp), qText,
      std::abs(estimate - qText) / std::abs(qText));
  return 0;
}
