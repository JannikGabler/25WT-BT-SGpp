// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file thread_count_independent_operators_test.cpp
 * @brief Boost.Test cases checking that the quadrature on a @c DeltasSparseGrid and the global and
 * linear interpolation on a @c SparseGrid (and on a @c DeltasSparseGrid) give bitwise identical
 * results at every number of OpenMP threads and in repeated calls, and that they combine the
 * per-tensor-grid values in the order of the tensor grids with compensated summation.
 *
 * Configurations (thread_count_test_tools.hpp): scalar and vector-valued (m = 3) source
 * functions, boundary level offsets 0 / 1, Clenshaw-Curtis, equidistant and first-kind Chebyshev
 * nodes (deltas sparse grids only for the nested families), complete and anisotropic multi-index
 * grids (one with tensor grids of strongly different sizes), unit and shifted domains, with and
 * without the cross-call operator data cache (deltas sparse grid quadrature), and grids with
 * fewer tensor grids than threads. The quadrature on a @c SparseGrid is checked in
 * thread_count_independent_quadrature_test.cpp.
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/unit_test.hpp>

#include <algorithm>
#include <cmath>
#include <memory>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/functions/source_functions/source_function.hpp>
#include <sgpp/combigrid/functions/source_functions/vector_source_function.hpp>
#include <sgpp/combigrid/grids/deltas_sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/deltas_sparse_grid_quadrature_index.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/generic_dsg_operator_context.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/global_interpolation_context.hpp>
#include <sgpp/combigrid/miscellaneous/data_scratches/delta_weighted_sum_scratch.hpp>
#include <sgpp/combigrid/miscellaneous/data_scratches/linear_interpolation_scratch.hpp>
#include <sgpp/combigrid/operators/global_interpolation/deltas_sparse_grid_global_interpolation.hpp>
#include <sgpp/combigrid/operators/global_interpolation/global_interpolation.hpp>
#include <sgpp/combigrid/operators/linear_interpolation/deltas_sparse_grid_linear_interpolation.hpp>
#include <sgpp/combigrid/operators/linear_interpolation/linear_interpolation.hpp>
#include <sgpp/combigrid/operators/quadrature/deltas_sparse_grid_quadrature.hpp>
#include <sgpp/combigrid/operators/quadrature/deltas_sparse_grid_quadrature_options.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/tools/data_vector/normalization.hpp>
#include <sgpp/combigrid/tools/numerics/compensated_sum.hpp>
#include <sgpp/combigrid/tools/operators/global_interpolation/global_interpolation_tools.hpp>
#include <sgpp/combigrid/tools/operators/linear_interpolation/linear_interpolation_tools.hpp>
#include <sgpp/combigrid/tools/operators/quadrature/deltas_sparse_grid_quadrature_tools.hpp>
#include <sgpp/combigrid/tools/operators/weighted_sum/deltas_sparse_grid_weighted_sum_tools.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <string>
#include <vector>

#include "thread_count_test_tools.hpp"

namespace {

using sgpp::base::DataVector;
using sgpp::combigrid::DeltasSparseGrid;
using sgpp::combigrid::DeltasSparseGridQuadratureOptions;
using sgpp::combigrid::SGCoreAttributes;
using sgpp::combigrid::SGGenInstr;
using sgpp::combigrid::SourceFunc;
using sgpp::combigrid::SparseGrid;
using sgpp::combigrid::VectorSourceFunc;
using sgpp::combigrid::tools::numerics::CompensatedSum;
using thread_count_test::checkAllThreadCounts;
using thread_count_test::Config;
using thread_count_test::configs;
using thread_count_test::makeGenInstr;
using thread_count_test::N_OUTPUTS;
using thread_count_test::testFunc;
using thread_count_test::testFuncVec;
using thread_count_test::withThreads;

/// Query points in the domain: one in the interior, one with coordinates on the boundary and the
/// midpoint.
std::vector<DataVector> testPoints(const sgpp::combigrid::HyperCubeArea& domain) {
  const size_t nDim = domain.size();
  std::vector<DataVector> points(2, DataVector(nDim));
  for (size_t i = 0; i < nDim; i++) {
    const double lo = domain[i].first, width = domain[i].second - domain[i].first;
    points[0][i] = lo + width * std::fmod(0.137 + 0.311 * static_cast<double>(i), 1.0);
    points[1][i] = (i % 3 == 0) ? lo : (i % 3 == 1) ? lo + 0.5 * width : domain[i].second;
  }
  return points;
}

/// Appends the scalar value @p scalar and the m values @p vec to @p values.
void append(std::vector<double>& values, const double scalar, const DataVector& vec) {
  values.push_back(scalar);
  values.insert(values.end(), vec.begin(), vec.end());
}

/// SparseGrid: the global and the linear interpolation (scalar, then vector-valued) at every test
/// point.
std::vector<double> sgInterpolations(const SparseGrid& grid) {
  const SourceFunc f(testFunc);
  const VectorSourceFunc fVec(testFuncVec, N_OUTPUTS);
  std::vector<double> values;
  for (const DataVector& point : testPoints(grid.getCoreAttributes().getDomain())) {
    append(values, sgpp::combigrid::interpolate(f, point, grid),
           sgpp::combigrid::interpolate(fVec, point, grid));
    append(values, sgpp::combigrid::interpolateLinear(f, point, grid),
           sgpp::combigrid::interpolateLinear(fVec, point, grid));
  }
  return values;
}

/// DeltasSparseGrid: the quadrature with @p options, then the global and the linear interpolation
/// at every test point (scalar, then vector-valued each).
std::vector<double> dsgOperators(const DeltasSparseGrid& grid,
                                 const DeltasSparseGridQuadratureOptions& options) {
  const SourceFunc f(testFunc);
  const VectorSourceFunc fVec(testFuncVec, N_OUTPUTS);
  std::vector<double> values;
  append(values, sgpp::combigrid::quadrature(f, grid, options),
         sgpp::combigrid::quadrature(fVec, grid, options));
  for (const DataVector& point : testPoints(grid.getCoreAttributes().getDomain())) {
    append(values, sgpp::combigrid::interpolate(f, point, grid),
           sgpp::combigrid::interpolate(fVec, point, grid));
    append(values, sgpp::combigrid::interpolateLinear(f, point, grid),
           sgpp::combigrid::interpolateLinear(fVec, point, grid));
  }
  return values;
}

/// Compensated combination (CompensatedSum, in tensor grid order) of the per-tensor-grid values
/// @p tgValues (scalar value, then the m vector-valued ones per tensor grid) with the factors
/// @p factors (one per tensor grid): the scalar value, then the m vector-valued ones.
std::vector<double> combineInOrder(const std::vector<double>& factors,
                                   const std::vector<std::vector<double>>& tgValues) {
  std::vector<CompensatedSum<double>> sums(1 + N_OUTPUTS);
  for (size_t tgIdx = 0; tgIdx < tgValues.size(); tgIdx++) {
    for (size_t k = 0; k < sums.size(); k++) {
      sums[k].addProduct(factors[tgIdx], tgValues[tgIdx][k]);
    }
  }
  std::vector<double> result;
  for (const CompensatedSum<double>& sum : sums) result.push_back(sum.value());
  return result;
}

/// The combination coefficients of @p grid as doubles.
std::vector<double> coefficientsOf(const SparseGrid& grid) {
  std::vector<double> coefficients;
  for (const auto coefficient : grid.getCoefficients()) {
    coefficients.push_back(static_cast<double>(coefficient));
  }
  return coefficients;
}

/// SparseGrid: the global and the linear interpolation at every test point, recomputed serially
/// from the per-tensor-grid kernels (layout of sgInterpolations).
std::vector<double> sgInterpolationsInOrder(const SparseGrid& grid) {
  namespace global = sgpp::combigrid::tools::global_interpolation;
  namespace linear = sgpp::combigrid::tools::lin_interpolation;
  const SGCoreAttributes& coreAttributes = grid.getCoreAttributes();
  const sgpp::combigrid::misc::GlobalInterpContext methods(grid);
  const SourceFunc f(testFunc);
  const VectorSourceFunc fVec(testFuncVec, N_OUTPUTS);
  const size_t maxSum = grid.getMaxTGSumOverGPCntsPerDim();
  sgpp::combigrid::misc::GlobalInterpScratch globalScratch(grid.nDim(), maxSum);
  sgpp::combigrid::misc::GlobalInterpScratch globalVecScratch(grid.nDim(), maxSum, N_OUTPUTS);
  sgpp::combigrid::misc::LinInterpScratch linScratch(grid.nDim());
  sgpp::combigrid::misc::LinInterpScratch linVecScratch(grid.nDim(), N_OUTPUTS);
  const std::vector<double> coefficients = coefficientsOf(grid);

  std::vector<double> values;
  for (const DataVector& point : testPoints(coreAttributes.getDomain())) {
    const DataVector normPoint =
        sgpp::combigrid::tools::normalizeDataVector(point, coreAttributes.getDomain());
    std::vector<std::vector<double>> globalValues, linearValues;
    for (size_t tgIdx = 0; tgIdx < grid.nTG(); tgIdx++) {
      const auto tg = grid.getDomainTensorGrid(tgIdx).tensorGrid;
      const auto unitTG = grid.getUnitTensorGrid(tgIdx).tensorGrid;
      std::vector<double> global(1 + N_OUTPUTS), linear(1 + N_OUTPUTS);
      global[0] = global::processTensorGrid(f, normPoint, tg, unitTG, methods, globalScratch);
      global::processTensorGrid(fVec, normPoint, tg, unitTG, methods, globalVecScratch,
                                std::span<double>(global).subspan(1));
      linear[0] = linear::processTensorGrid(f, normPoint, unitTG, coreAttributes, linScratch);
      linear::processTensorGrid(fVec, normPoint, unitTG, coreAttributes, linVecScratch,
                                std::span<double>(linear).subspan(1));
      globalValues.push_back(global);
      linearValues.push_back(linear);
    }
    for (const auto* tgValues : {&globalValues, &linearValues}) {
      const std::vector<double> combined = combineInOrder(coefficients, *tgValues);
      values.insert(values.end(), combined.begin(), combined.end());
    }
  }
  return values;
}

/// DeltasSparseGrid: the quadrature recomputed serially from the per-delta-tensor-grid kernel
/// (compensated sum in delta tensor grid order times the domain volume; scalar, then m values).
std::vector<double> dsgQuadratureInOrder(const DeltasSparseGrid& grid) {
  namespace dsg_quad = sgpp::combigrid::tools::dsg_quadrature;
  namespace dsg_sum = sgpp::combigrid::tools::dsg_weighted_sum;
  const auto index = dsg_quad::getIndex(grid, {.useCrossCallOperatorDataCache = false});
  const sgpp::combigrid::misc::GenericDSGOperatorContext context{
      .deltasSparseGrid = grid, .weights1D = index->weights1D(), .coeffTrie = index->coeffTrie()};
  sgpp::combigrid::misc::DeltaWeightedSumScratch scratch(grid.nDim(),
                                                         grid.getMaxTGSumOverGPCntsPerDim());
  sgpp::combigrid::misc::DeltaWeightedSumScratch vecScratch(
      grid.nDim(), grid.getMaxTGSumOverGPCntsPerDim(), N_OUTPUTS);
  const SourceFunc f(testFunc);
  const VectorSourceFunc fVec(testFuncVec, N_OUTPUTS);

  std::vector<std::vector<double>> tgValues;
  for (size_t tgIdx = 0; tgIdx < grid.nTG(); tgIdx++) {
    const auto tgData = grid.getDomainTensorGrid(tgIdx);
    std::vector<double> values(1 + N_OUTPUTS);
    values[0] = dsg_sum::processDeltaTensorGrid(context, f, tgData, scratch);
    dsg_sum::processDeltaTensorGrid(context, fVec, tgData, vecScratch,
                                    std::span<double>(values).subspan(1));
    tgValues.push_back(values);
  }
  std::vector<double> result = combineInOrder(std::vector<double>(grid.nTG(), 1.0), tgValues);
  for (double& value : result) value *= grid.getCoreAttributes().getVolumeOfDomain();
  return result;
}

}  // namespace

BOOST_AUTO_TEST_SUITE(thread_count_independent_operators)

BOOST_AUTO_TEST_CASE(SparseGrid_Interpolations_Are_The_Combination_In_Tensor_Grid_Order) {
  // The operators combine the per-tensor-grid values in the order of the tensor grids with the
  // compensated dot product: recomputed here serially from the per-tensor-grid kernels and
  // compared bitwise at every thread count and in repeated calls
  for (const Config& config : configs()) {
    const std::unique_ptr<SGGenInstr> genInstr = makeGenInstr(config);
    const SparseGrid grid(*genInstr);
    checkAllThreadCounts(config.name + " nTG " + std::to_string(grid.nTG()),
                         sgInterpolationsInOrder(grid), [&]() { return sgInterpolations(grid); });
  }
}

BOOST_AUTO_TEST_CASE(DeltasSparseGrid_Operators_Are_Bitwise_Equal_At_All_Thread_Counts) {
  // The quadrature sums the per-delta-tensor-grid values (weighted with the global weights) in the
  // order of the delta tensor grids with compensated summation and multiplies the sum by the
  // domain volume (recomputed serially); the interpolations equal their 1-thread results. Checked
  // bitwise at every thread count, in repeated calls, with and without the cross-call cache
  for (const Config& config : configs()) {
    if (!config.nested) continue;
    const std::unique_ptr<SGGenInstr> genInstr = makeGenInstr(config);
    const DeltasSparseGrid grid(*genInstr);

    std::vector<double> expected;
    withThreads(1, [&]() { expected = dsgOperators(grid, {}); });
    const std::vector<double> quadInOrder = dsgQuadratureInOrder(grid);
    std::copy(quadInOrder.begin(), quadInOrder.end(), expected.begin());

    for (const bool useCache : {false, true}) {
      const DeltasSparseGridQuadratureOptions options{.useCrossCallOperatorDataCache = useCache};
      checkAllThreadCounts(
          config.name + " nTG " + std::to_string(grid.nTG()) + " cache " + std::to_string(useCache),
          expected, [&]() { return dsgOperators(grid, options); });
    }
    grid.clearCrossCallOperatorDataCache();
  }
}

BOOST_AUTO_TEST_SUITE_END()
