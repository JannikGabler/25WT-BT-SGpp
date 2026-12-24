// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file invalid_arguments_test.cpp
 * @brief Boost.Test cases for the size checks of the operators: an evaluation point without exactly
 * one coordinate per dimension and a result without exactly one entry per output are refused with
 * @c std::invalid_argument by every interpolation operator, before the source function is called.
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/unit_test.hpp>
#include <cstddef>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/functions/source_functions/source_function.hpp>
#include <sgpp/combigrid/functions/source_functions/vector_source_function.hpp>
#include <sgpp/combigrid/grids/deltas_sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/operators/global_interpolation/deltas_sparse_grid_global_interpolation.hpp>
#include <sgpp/combigrid/operators/global_interpolation/global_interpolation.hpp>
#include <sgpp/combigrid/operators/linear_interpolation/deltas_sparse_grid_linear_interpolation.hpp>
#include <sgpp/combigrid/operators/linear_interpolation/linear_interpolation.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <span>
#include <stdexcept>
#include <vector>

using namespace sgpp::combigrid;
using sgpp::base::DataVector;

namespace {

constexpr size_t N_OUTPUTS = 2;

/// Checks both interpolation operators on @p grid (scalar and vector-valued).
template <typename Grid>
void checkRefusesWrongSizes(const Grid& grid) {
  size_t nCalls = 0;
  const SourceFunc f([&nCalls](const DataVector&) {
    nCalls++;
    return 1.0;
  });
  const VectorSourceFunc fVec(
      [&nCalls](const DataVector&, const std::span<double> out) {
        nCalls++;
        for (double& value : out) value = 1.0;
      },
      N_OUTPUTS);
  std::vector<double> out(N_OUTPUTS), tooLong(N_OUTPUTS + 1);
  const std::span<double> outSpan(out), tooLongSpan(tooLong);

  for (const size_t size : {size_t{0}, grid.nDim() - 1, grid.nDim() + 1}) {
    BOOST_TEST_CONTEXT("point of size " << size) {
      const DataVector point(size, 0.25);
      BOOST_CHECK_THROW(interpolate(f, point, grid), std::invalid_argument);
      BOOST_CHECK_THROW(interpolate(fVec, point, grid), std::invalid_argument);
      BOOST_CHECK_THROW(interpolate(fVec, point, grid, outSpan), std::invalid_argument);
      BOOST_CHECK_THROW(interpolateLinear(f, point, grid), std::invalid_argument);
      BOOST_CHECK_THROW(interpolateLinear(fVec, point, grid), std::invalid_argument);
      BOOST_CHECK_THROW(interpolateLinear(fVec, point, grid, outSpan), std::invalid_argument);
    }
  }
  const DataVector point(grid.nDim(), 0.25);
  BOOST_CHECK_THROW(interpolate(fVec, point, grid, tooLongSpan), std::invalid_argument);
  BOOST_CHECK_THROW(interpolateLinear(fVec, point, grid, tooLongSpan), std::invalid_argument);
  BOOST_CHECK_EQUAL(nCalls, 0u);

  // The same grid still works
  BOOST_CHECK_CLOSE(interpolate(f, point, grid), 1.0, 1e-10);
  BOOST_CHECK_CLOSE(interpolateLinear(f, point, grid), 1.0, 1e-10);
}

}  // namespace

BOOST_AUTO_TEST_SUITE(Operators_invalid_arguments)

BOOST_AUTO_TEST_CASE(Wrong_Sizes_Are_Refused) {
  for (const size_t nDim : {2u, 3u}) {
    const CompleteSGGenInstr genInstr(2, nDim);
    checkRefusesWrongSizes(SparseGrid(genInstr));
    checkRefusesWrongSizes(DeltasSparseGrid(genInstr));
  }
}

BOOST_AUTO_TEST_SUITE_END()
