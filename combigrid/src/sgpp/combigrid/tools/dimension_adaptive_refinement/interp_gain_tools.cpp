// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/functions/source_functions/source_function.hpp>
#include <sgpp/combigrid/functions/source_functions/vector_source_function.hpp>
#include <sgpp/combigrid/grids/tensor_grid_view.hpp>
#include <sgpp/combigrid/miscellaneous/data_scratches/iterated_dimension.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/increment_weight_table.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/interp_gain_scratch.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/interp_gain_tools.hpp>
#include <sgpp/combigrid/tools/operators/weighted_sum/weighted_sum_tools.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace tools {
namespace dim_adapt_ref {

using misc::IteratedDim;
using misc::dim_adapt_ref::IncrementWeightTable;
using misc::dim_adapt_ref::InterpGainScratch;

namespace {

// Recomputes the weight products of the iterated dimensions j, ..., 1 after their nodes changed.
void updateWeightProducts(InterpGainScratch& scratch, size_t j, const size_t nPoints) {
  for (; j >= 1; j--) {
    const IteratedDim& it = scratch.iterDims[j];
    const double* const weights = it.weights + it.nodeIdx * nPoints;
    double* const products = scratch.weightProducts.data() + j * nPoints;
    const double* const outer = products + nPoints;

#pragma omp simd
    for (size_t p = 0; p < nPoints; p++) {
      products[p] = outer[p] * weights[p];
    }
  }
}

// Sets up the row loop at the first grid point (as @c weighted_sum::setUpIterDims).
void setUp(const TensorGridView tg, const IncrementWeightTable& table, InterpGainScratch& scratch) {
  const size_t rowDim = weighted_sum::findRowDim(tg), nPoints = table.nPoints();
  const LvlMIView lvls = tg.getLevels();
  std::vector<double>& constFactor = scratch.rowSums;  // The first P values, unused until the loop
  std::fill_n(constFactor.begin(), nPoints, 1.0);
  scratch.nIterDims = 1;

  for (size_t dim = 0; dim < tg.nDim(); dim++) {
    const std::span<const double> nodes = tg.nodesInDim(dim);
    const double* const weights = table.weights(dim, lvls[dim]);
    scratch.gp[dim] = nodes[0];

    if (dim != rowDim && nodes.size() == 1) {
      if (table.allOnes(dim, lvls[dim])) continue;  // Most dimensions of a high-dimensional grid
      for (size_t p = 0; p < nPoints; p++) {
        constFactor[p] *= weights[p];
      }
      continue;
    }
    scratch.iterDims[dim == rowDim ? 0 : scratch.nIterDims++] = {
        .dim = dim,
        .nodes = nodes.data(),
        .weights = weights,
        .nNodes = static_cast<GPCntType>(nodes.size()),
        .nodeIdx = 0};
  }
  std::copy_n(constFactor.begin(), nPoints,
              scratch.weightProducts.begin() + scratch.nIterDims * nPoints);
  updateWeightProducts(scratch, scratch.nIterDims - 1, nPoints);
  std::ranges::fill(scratch.increments, 0.0);
}

/**
 * Adds the row at the current grid point to the increments. The values enter node by node: the sums
 * of the row stay in the L1 cache (P = 64: 512 bytes per output), and the compiler vectorizes the
 * loop over the points. Pointers in locals: they stay in registers across the opaque @p evaluate.
 */
template <typename Evaluate>
void addRow(const Evaluate& evaluate, InterpGainScratch& scratch, const size_t nOutputs,
            const size_t nPoints) {
  const IteratedDim row = scratch.iterDims[0];
  double* const values = scratch.values.data();
  double* const rowSums = scratch.rowSums.data();
  std::fill_n(rowSums, nOutputs * nPoints, 0.0);

  for (size_t i = 0; i < row.nNodes; i++) {
    scratch.gp[row.dim] = row.nodes[i];
    evaluate(scratch.gp, values);
    const double* const weights = row.weights + i * nPoints;
    for (size_t k = 0; k < nOutputs; k++) {
      const double value = values[k];
      double* const sums = rowSums + k * nPoints;

#pragma omp simd
      for (size_t p = 0; p < nPoints; p++) {
        sums[p] += value * weights[p];
      }
    }
  }

  const double* const products = scratch.weightProducts.data() + nPoints;
  for (size_t k = 0; k < nOutputs; k++) {
    const double* const sums = rowSums + k * nPoints;
    double* const increments = scratch.increments.data() + k * nPoints;

#pragma omp simd
    for (size_t p = 0; p < nPoints; p++) {
      increments[p] += products[p] * sums[p];
    }
  }
}

// Moves on to the next row; false after the last one.
bool nextRow(InterpGainScratch& scratch, const size_t nPoints) {
  for (size_t j = 1; j < scratch.nIterDims; j++) {
    IteratedDim& it = scratch.iterDims[j];
    it.nodeIdx = (it.nodeIdx + 1 < it.nNodes) ? it.nodeIdx + 1 : 0;
    scratch.gp[it.dim] = it.nodes[it.nodeIdx];
    if (it.nodeIdx != 0) {
      updateWeightProducts(scratch, j, nPoints);
      return true;
    }
  }
  return false;
}

// The largest absolute value; NaN if there is one (std::max would drop it).
double maxAbs(const std::span<const double> values) {
  double result = 0.0;
  for (const double value : values) {
    if (std::isnan(value)) return value;
    result = std::max(result, std::abs(value));
  }
  return result;
}

// @p evaluate(gp, values) writes the function values at @p gp.
template <typename Evaluate>
void maxIncrementsOf(const Evaluate& evaluate, const TensorGridView tg,
                     const IncrementWeightTable& table, InterpGainScratch& scratch,
                     const std::span<double> out) {
  const size_t nPoints = table.nPoints();
  assert(scratch.increments.size() == out.size() * nPoints);

  if (tg.nGP() == 0) {
    std::ranges::fill(out, 0.0);
    return;
  }

  setUp(tg, table, scratch);
  do {
    addRow(evaluate, scratch, out.size(), nPoints);
  } while (nextRow(scratch, nPoints));

  for (size_t k = 0; k < out.size(); k++) {
    out[k] = maxAbs(std::span<const double>(scratch.increments).subspan(k * nPoints, nPoints));
  }
}

}  // namespace

std::vector<base::DataVector> uniformUnitPoints(const size_t nPoints, const size_t nDim) {
  std::vector<base::DataVector> points(nPoints, base::DataVector(nDim));
  uint64_t state = 0;

  for (base::DataVector& point : points) {
    for (double& coordinate : point) {
      state += 0x9e3779b97f4a7c15ULL;
      uint64_t z = state;
      z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
      z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
      coordinate = static_cast<double>((z ^ (z >> 31)) >> 11) * 0x1.0p-53;
    }
  }
  return points;
}

double maxIncrement(const SourceFunc& sourceFunc, const TensorGridView tg,
                    const IncrementWeightTable& table, InterpGainScratch& scratch) {
  double result = 0.0;
  maxIncrementsOf(
      [&](const base::DataVector& gp, double* const values) { *values = sourceFunc.evaluate(gp); },
      tg, table, scratch, std::span<double>(&result, 1));
  return result;
}

void maxIncrements(const VectorSourceFunc& sourceFunc, const TensorGridView tg,
                   const IncrementWeightTable& table, InterpGainScratch& scratch,
                   const std::span<double> out) {
  const size_t nOutputs = out.size();
  maxIncrementsOf(
      [&](const base::DataVector& gp, double* const values) {
        sourceFunc.evaluate(gp, std::span<double>(values, nOutputs));
      },
      tg, table, scratch, out);
}

}  // namespace dim_adapt_ref
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
