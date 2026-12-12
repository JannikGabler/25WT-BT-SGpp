// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file thread_count_test_tools.hpp
 * @brief Shared configurations and helpers of the tests that check operator results bitwise
 * across OpenMP thread counts and repeated calls (thread_count_independent_*_test.cpp).
 *
 * Every operator result is compared bitwise with a serial oracle (the combination of the
 * per-tensor-grid kernels in tensor-grid order, recomputed by the test) at every thread count of
 * @ref THREAD_COUNTS, repeated at the largest: equality with one oracle implies equality across
 * thread counts and repeated calls.
 */
#pragma once

#include <omp.h>

#include <boost/test/unit_test.hpp>

#include <bit>
#include <cmath>
#include <cstdint>
#include <memory>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/functions/level_to_grid_point_count_functions/level_to_grid_point_count_functions.hpp>
#include <sgpp/combigrid/multiindices/multiindex_vector.hpp>
#include <sgpp/combigrid/node_families/getter/clenshaw_curtis_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/getter/equidistant_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/getter/first_type_chebyshev_nodes_getter.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/multiindex_vector_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <string>
#include <utility>
#include <vector>

namespace thread_count_test {

using sgpp::base::DataVector;
using sgpp::combigrid::LvlMI;
using sgpp::combigrid::LvlMIVec;
using sgpp::combigrid::LvlType;
using sgpp::combigrid::NodeFamily;
using sgpp::combigrid::SGGenInstr;

/// Number of outputs of the vector-valued source function.
constexpr size_t N_OUTPUTS = 3;
/// Thread counts: serial, two odd splits and more threads than most grids have tensor grids.
inline const std::vector<int> THREAD_COUNTS{1, 2, 3, 16};
/// Calls at the largest thread count (repeated calls).
constexpr int N_REPEATS = 2;

/// Source function with a sign change and values of different magnitudes (round-off in the
/// combination depends on the summation order).
inline double testFunc(const DataVector& x) {
  double sum = 0.0, prod = 1.0;
  for (size_t i = 0; i < x.size(); i++) {
    sum += (0.7 + 0.3 * static_cast<double>(i)) * x[i];
    prod *= std::cos(1.3 * x[i] + 0.2 * static_cast<double>(i));
  }
  return std::exp(sum) - 3.0 * prod;
}

/// Vector-valued source function (m = @ref N_OUTPUTS) built on @ref testFunc.
inline void testFuncVec(const DataVector& x, const std::span<double> out) {
  const double base = testFunc(x);
  out[0] = base;
  out[1] = std::sin(3.0 * x[0]) * base;
  out[2] = 1e3 * x[x.size() - 1] * x[x.size() - 1] - base;
}

/// A grid configuration.
struct Config {
  std::string name;
  NodeFamily* nodes;
  bool nested;
  LvlType boundary;
  bool mivec;
  size_t nDim;
  LvlType level;  // Complete grids only
  bool shifted;
  bool skewed = false;  // Multi-index grids only: see anisotropicMIs
};

/// Anisotropic multi-index set (downwards closure taken by MIVecSGGenInstr). @p skewed (d = 3):
/// tensor grids from 1 to about 4000 points (a level-11 axis, a level-4 axis and a mixed
/// multi-index), so that the largest tensor grids exceed a thread's balanced share of the points.
inline LvlMIVec anisotropicMIs(const size_t nDim, const bool skewed) {
  if (skewed) {
    BOOST_REQUIRE_EQUAL(nDim, 3);
    return LvlMIVec(std::vector<LvlMI>{LvlMI{11, 0, 0}, LvlMI{0, 0, 4}, LvlMI{2, 3, 1}});
  }
  std::vector<LvlMI> mis;
  for (size_t dim = 0; dim < nDim; dim++) {
    LvlMI heavy(nDim, 1);
    heavy[dim] = static_cast<LvlType>(5 - dim % 3);
    mis.push_back(heavy);
  }
  return LvlMIVec(mis);
}

/// The generation instruction of @p config.
inline std::unique_ptr<SGGenInstr> makeGenInstr(const Config& config) {
  std::unique_ptr<SGGenInstr> genInstr;
  if (config.mivec) {
    genInstr = std::make_unique<sgpp::combigrid::MIVecSGGenInstr>(
        anisotropicMIs(config.nDim, config.skewed));
  } else {
    genInstr = std::make_unique<sgpp::combigrid::CompleteSGGenInstr>(config.level, config.nDim);
  }
  genInstr->setNodeFamily(config.nodes);
  genInstr->setLvl2GPCntFunc(sgpp::combigrid::doublingLvl2GPCntFunction);
  genInstr->setBoundaryLevelOffset(config.boundary);
  sgpp::combigrid::HyperCubeArea domain(config.nDim, {0.0, 1.0});
  if (config.shifted) {
    for (size_t i = 0; i < config.nDim; i++) {
      domain[i] = {-0.4 + 0.1 * static_cast<double>(i), 0.9 + 0.3 * static_cast<double>(i)};
    }
  }
  genInstr->setDomain(domain);
  return genInstr;
}

/**
 * The configurations: per node family (Clenshaw-Curtis, equidistant, first-kind Chebyshev) and
 * boundary level offset (0, 1) complete grids with many tensor grids of different sizes (d4 L6:
 * 195, shifted d6 L4 / L3 at offset 1 / 0: 210 / 84, the latter with 253 152 instead of 1 055 106
 * grid points), two multi-index grids and grids with fewer tensor grids than threads (d1: 1,
 * d2 L2: 5).
 */
inline std::vector<Config> configs() {
  std::vector<Config> result;
  const std::vector<std::pair<std::string, NodeFamily*>> families{
      {"cc", sgpp::combigrid::getClenshawCurtisNodes()},
      {"equi", sgpp::combigrid::getEquidistantNodes()},
      {"cheb1", sgpp::combigrid::getFirstTypeChebyshevNodes()}};
  for (const auto& [family, nodes] : families) {
    const bool nested = family != "cheb1";
    for (const LvlType boundary : {LvlType{0}, LvlType{1}}) {
      const std::string prefix = family + " b" + std::to_string(boundary);
      const LvlType d6Level = (boundary == 0) ? 3 : 4;
      result.push_back({prefix + " complete d4 L6", nodes, nested, boundary, false, 4, 6, false});
      result.push_back({prefix + " complete d6 L" + std::to_string(d6Level) + " shifted", nodes,
                        nested, boundary, false, 6, d6Level, true});
      result.push_back({prefix + " mivec d5", nodes, nested, boundary, true, 5, 0, false});
      result.push_back(
          {prefix + " mivec skewed d3", nodes, nested, boundary, true, 3, 0, false, true});
      result.push_back({prefix + " complete d1 L5", nodes, nested, boundary, false, 1, 5, true});
      result.push_back({prefix + " complete d2 L2", nodes, nested, boundary, false, 2, 2, false});
    }
  }
  return result;
}

/// Bit pattern of @p x.
inline uint64_t bitsOf(const double x) { return std::bit_cast<uint64_t>(x); }

/// Runs @p body with @p nThreads OpenMP threads (restores the previous number afterwards).
template <typename Body>
void withThreads(const int nThreads, const Body& body) {
  const int before = omp_get_max_threads();
  omp_set_num_threads(nThreads);
  body();
  omp_set_num_threads(before);
}

/// Checks that @p actual equals @p expected bitwise.
inline void checkBitwise(const std::vector<double>& actual, const std::vector<double>& expected) {
  BOOST_REQUIRE_EQUAL(actual.size(), expected.size());
  for (size_t k = 0; k < actual.size(); k++) {
    BOOST_TEST_CONTEXT("value " << k << ": " << actual[k] << " vs. " << expected[k]) {
      BOOST_CHECK_EQUAL(bitsOf(actual[k]), bitsOf(expected[k]));
    }
  }
}

/// Checks @p compute() against the oracle @p expected at every thread count of
/// @ref THREAD_COUNTS, @ref N_REPEATS times at the largest.
template <typename Compute>
void checkAllThreadCounts(const std::string& name, const std::vector<double>& expected,
                          const Compute& compute) {
  for (const int nThreads : THREAD_COUNTS) {
    BOOST_TEST_CONTEXT(name << " threads " << nThreads) {
      withThreads(nThreads, [&]() {
        const int nRepeats = (nThreads == THREAD_COUNTS.back()) ? N_REPEATS : 1;
        for (int repeat = 0; repeat < nRepeats; repeat++) checkBitwise(compute(), expected);
      });
    }
  }
}

}  // namespace thread_count_test
