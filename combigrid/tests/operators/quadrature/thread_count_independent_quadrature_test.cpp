// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file thread_count_independent_quadrature_test.cpp
 * @brief Boost.Test cases checking that @c quadrature on a @c SparseGrid combines the
 * per-tensor-grid estimates in the order of the tensor grids, bitwise at every number of OpenMP
 * threads and in repeated calls.
 *
 * Configurations (thread_count_test_tools.hpp): scalar and vector-valued (m = 3) source
 * functions, boundary level offsets 0 / 1, Clenshaw-Curtis, equidistant and first-kind Chebyshev
 * nodes, complete and anisotropic multi-index grids (one with tensor grids of strongly different
 * sizes, whose largest exceed a thread's balanced share), unit and shifted domains, with and
 * without the cross-call operator data cache, and grids with fewer tensor grids than threads.
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/unit_test.hpp>

#include <memory>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/functions/source_functions/source_function.hpp>
#include <sgpp/combigrid/functions/source_functions/vector_source_function.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/node_weight_table.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/quadrature_context.hpp>
#include <sgpp/combigrid/miscellaneous/data_scratches/quadrature_scratch.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_options.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/tools/numerics/compensated_sum_tools.hpp>
#include <sgpp/combigrid/tools/operators/quadrature/quadrature_tools.hpp>
#include <sgpp/combigrid/tools/parallel/parallel_exception_capture.hpp>
#include <span>
#include <string>
#include <vector>

#include "../thread_count_test_tools.hpp"

namespace {

using sgpp::base::DataVector;
using sgpp::combigrid::QuadratureOptions;
using sgpp::combigrid::SGGenInstr;
using sgpp::combigrid::SourceFunc;
using sgpp::combigrid::SparseGrid;
using sgpp::combigrid::VectorSourceFunc;
using sgpp::combigrid::tools::numerics::compensatedDotProduct;
using sgpp::combigrid::tools::numerics::compensatedDotProducts;
using thread_count_test::N_OUTPUTS;
using thread_count_test::testFunc;
using thread_count_test::testFuncVec;

/// Scalar and vector-valued quadrature of one grid with one option (m + 1 values).
std::vector<double> quadratures(const SparseGrid& grid, const QuadratureOptions& options) {
  const SourceFunc f(testFunc);
  const VectorSourceFunc fVec(testFuncVec, N_OUTPUTS);
  std::vector<double> values{sgpp::combigrid::quadrature(f, grid, options)};
  const DataVector vec = sgpp::combigrid::quadrature(fVec, grid, options);
  values.insert(values.end(), vec.begin(), vec.end());
  return values;
}

/// Per tensor grid (in their order): the scalar and the m vector-valued estimates of the
/// per-tensor-grid kernel on the unit hypercube (without coefficient).
std::vector<std::vector<double>> tensorGridEstimates(const SparseGrid& grid) {
  namespace quad_tools = sgpp::combigrid::tools::quadrature;
  const sgpp::combigrid::misc::NodeWeightTable table(
      grid, &sgpp::combigrid::tools::quadrature::genWeightsOfFamily);
  sgpp::combigrid::tools::parallel::ParallelExceptionCapture exceptions;
  table.computeAllRows(exceptions);
  exceptions.rethrowIfFailed();
  const sgpp::combigrid::misc::QuadratureContext context{.sparseGrid = grid, .weightTable = table};
  sgpp::combigrid::misc::QuadratureScratch scratch(grid.nDim());
  sgpp::combigrid::misc::QuadratureScratch vecScratch(grid.nDim(), N_OUTPUTS);
  const SourceFunc f(testFunc);
  const VectorSourceFunc fVec(testFuncVec, N_OUTPUTS);

  std::vector<std::vector<double>> estimates;
  for (size_t tgIdx = 0; tgIdx < grid.nTG(); tgIdx++) {
    const auto tgData = grid.getDomainTensorGrid(tgIdx);
    std::vector<double> values(1 + N_OUTPUTS);
    values[0] = quad_tools::processTensorGrid(context, f, tgData.tensorGrid, scratch);
    quad_tools::processTensorGrid(context, fVec, tgData.tensorGrid, vecScratch,
                                  std::span<double>(values).subspan(1));
    estimates.push_back(values);
  }
  return estimates;
}

/// Volume times the compensated combination (tools::numerics::compensatedDotProduct(s)) of the
/// estimates in tensor grid order: the scalar value, then the m vector-valued ones.
std::vector<double> combineInOrder(const SparseGrid& grid,
                                   const std::vector<std::vector<double>>& estimates,
                                   const double volume) {
  std::vector<double> scalar, vec;
  for (const std::vector<double>& tgValues : estimates) {
    scalar.push_back(tgValues[0]);
    vec.insert(vec.end(), tgValues.begin() + 1, tgValues.end());
  }
  std::vector<double> result(1 + N_OUTPUTS);
  result[0] = compensatedDotProduct<double>(grid.getCoefficients(), scalar);
  compensatedDotProducts<double>(grid.getCoefficients(), vec, std::span<double>(result).subspan(1));
  for (double& value : result) value *= volume;
  return result;
}

}  // namespace

BOOST_AUTO_TEST_SUITE(thread_count_independent_quadrature)

BOOST_AUTO_TEST_CASE(Result_Is_The_Combination_In_Tensor_Grid_Order_At_All_Thread_Counts) {
  // The operator combines the per-tensor-grid estimates in the order of the tensor grids with the
  // compensated dot product and multiplies the sum by the domain volume: recomputed here serially
  // from the per-tensor-grid kernel and compared bitwise at every thread count, in repeated calls
  // and with and without the cross-call operator data cache
  for (const thread_count_test::Config& config : thread_count_test::configs()) {
    const std::unique_ptr<SGGenInstr> genInstr = thread_count_test::makeGenInstr(config);
    const SparseGrid grid(*genInstr);
    const std::vector<double> expected =
        combineInOrder(grid, tensorGridEstimates(grid), genInstr->getVolumeOfDomain());

    for (const bool useCache : {false, true}) {
      const QuadratureOptions options{.useCrossCallOperatorDataCache = useCache};
      thread_count_test::checkAllThreadCounts(
          config.name + " nTG " + std::to_string(grid.nTG()) + " cache " + std::to_string(useCache),
          expected, [&]() { return quadratures(grid, options); });
    }
    grid.clearCrossCallOperatorDataCache();
  }
}

BOOST_AUTO_TEST_SUITE_END()
