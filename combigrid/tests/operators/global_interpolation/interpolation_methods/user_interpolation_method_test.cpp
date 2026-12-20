// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file user_interpolation_method_test.cpp
 * @brief Boost.Test cases for user-defined @c InterpolationMethod subclasses in the global
 * interpolation operators of @c SparseGrid and @c DeltasSparseGrid.
 *
 * A user node family (the Clenshaw-Curtis nodes) hands out its own methods: one that forwards
 * @c interpolate and @c basisValues to the built-in method (the operators must give the
 * built-in results bitwise and call the override), and one that only provides @c interpolate
 * (the default @c basisValues probes it with unit vectors: the built-in results up to
 * round-off).
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/unit_test.hpp>

#include <atomic>
#include <cmath>
#include <cstddef>
#include <map>
#include <memory>
#include <mutex>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/functions/level_to_grid_point_count_functions/level_to_grid_point_count_functions.hpp>
#include <sgpp/combigrid/functions/source_functions/source_function.hpp>
#include <sgpp/combigrid/functions/source_functions/vector_source_function.hpp>
#include <sgpp/combigrid/grids/deltas_sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/node_cache/node_cache.hpp>
#include <sgpp/combigrid/node_cache/node_line.hpp>
#include <sgpp/combigrid/node_cache/node_line_key.hpp>
#include <sgpp/combigrid/node_families/getter/clenshaw_curtis_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/getter/equidistant_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/node_families/second_type_chebyshev_nodes.hpp>
#include <sgpp/combigrid/operators/global_interpolation/deltas_sparse_grid_global_interpolation.hpp>
#include <sgpp/combigrid/operators/global_interpolation/global_interpolation.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/interpolation_method.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <string>
#include <vector>

using namespace sgpp::combigrid;
using DataVector = sgpp::base::DataVector;

namespace {

/// A user method around a built-in one: forwards @c interpolate and (unless @p probing) the
/// one-pass @c basisValues, counting the calls of the latter.
class UserMethod : public InterpolationMethod {
 public:
  UserMethod(const InterpolationMethod& method, std::atomic<size_t>& basisValuesCalls)
      : method_(method), basisValuesCalls_(basisValuesCalls) {}

  double interpolate(const double pos, const std::span<const double> nodes,
                     const std::span<const double> values) const override {
    return method_.interpolate(pos, nodes, values);
  }
  using InterpolationMethod::interpolate;

  void basisValues(const double pos, const std::span<const double> nodes,
                   const std::span<double> out) const override {
    basisValuesCalls_++;
    method_.basisValues(pos, nodes, out);
  }

 private:
  const InterpolationMethod& method_;
  std::atomic<size_t>& basisValuesCalls_;
};

/// As @c UserMethod, without the @c basisValues override (the default probes @c interpolate).
class ProbedUserMethod : public InterpolationMethod {
 public:
  explicit ProbedUserMethod(const InterpolationMethod& method) : method_(method) {}

  double interpolate(const double pos, const std::span<const double> nodes,
                     const std::span<const double> values) const override {
    return method_.interpolate(pos, nodes, values);
  }
  using InterpolationMethod::interpolate;

 private:
  const InterpolationMethod& method_;
};

/// The Clenshaw-Curtis nodes with user methods (@c UserMethod, or @c ProbedUserMethod if
/// @p probing).
class UserNodeFamily : public node_families::SecondTypeChebyshevNodes {
 public:
  explicit UserNodeFamily(const bool probing) : probing_(probing) {}

  std::shared_ptr<const InterpolationMethod> getInterpolationMethod(
      const GPCntType nNodes, const bool includeBoundary) const override {
    const std::shared_ptr<const InterpolationMethod> builtIn =
        SecondTypeChebyshevNodes::getInterpolationMethod(nNodes, includeBoundary);
    const std::lock_guard<std::mutex> lock(mutex_);
    std::unique_ptr<InterpolationMethod>& method = methods_[builtIn];
    if (method == nullptr) {
      method = probing_ ? std::unique_ptr<InterpolationMethod>(new ProbedUserMethod(*builtIn))
                        : std::make_unique<UserMethod>(*builtIn, basisValuesCalls);
    }
    // The family owns its methods
    return std::shared_ptr<const InterpolationMethod>(std::shared_ptr<void>(), method.get());
  }

  mutable std::atomic<size_t> basisValuesCalls{0};  ///< Calls of UserMethod::basisValues

 private:
  const bool probing_;
  mutable std::mutex mutex_;
  /// Per built-in method (kept alive by the key): the user method around it
  mutable std::map<std::shared_ptr<const InterpolationMethod>, std::unique_ptr<InterpolationMethod>>
      methods_;
};

double testFunc(const DataVector& x) {
  double result = 0.25;
  for (size_t i = 0; i < x.size(); i++) result += std::exp(-x[i]) * std::sin(2.0 * x[i] + 0.3 * i);
  return result;
}

void testFuncVec(const DataVector& x, const std::span<double> out) {
  out[0] = testFunc(x);
  out[1] = std::cos(x[0] + x[x.size() - 1]);
}

CompleteSGGenInstr makeGenInstr(NodeFamily* const nodeFamily, const LvlType maxLvl,
                                const size_t nDim, const LvlType boundary, const bool unit) {
  CompleteSGGenInstr genInstr(maxLvl, nDim);
  genInstr.setNodeFamily(nodeFamily);
  genInstr.setLvl2GPCntFunc(doublingLvl2GPCntFunction);
  genInstr.setBoundaryLevelOffset(boundary);
  if (!unit) genInstr.setDomain({-1.0, 2.5});
  return genInstr;
}

/// Query points inside the domain, one on a node (the centre).
std::vector<DataVector> queryPoints(const size_t nDim, const bool unit) {
  const double lo = unit ? 0.0 : -1.0, hi = unit ? 1.0 : 2.5;
  std::vector<DataVector> points;
  for (const double t : {0.137, 0.5, 0.811, 0.97}) {
    DataVector point(nDim);
    for (size_t i = 0; i < nDim; i++) point[i] = lo + (hi - lo) * std::fmod(t + 0.21 * i, 1.0);
    points.push_back(point);
  }
  return points;
}

/// The scalar and the 2 vector-valued results of the operator on @p grid at @p point.
template <typename Grid>
std::vector<double> results(const Grid& grid, const DataVector& point) {
  std::vector<double> out(3);
  out[0] = interpolate(SourceFunc(testFunc), point, grid);
  interpolate(VectorSourceFunc(testFuncVec, 2), point, grid, std::span<double>(out).subspan(1));
  return out;
}

/// Calls @p check(user, builtIn, context) with the results of both grid types on grids of the
/// user family and of the built-in family, over dimensions, levels, boundaries, domains, points.
template <typename Check>
void forEachConfig(UserNodeFamily& family, Check check) {
  for (const size_t nDim : {1u, 2u, 3u}) {
    for (const LvlType boundary : {0u, 1u}) {
      for (const bool unit : {true, false}) {
        const LvlType maxLvl = nDim == 1 ? 6 : 4;
        const CompleteSGGenInstr userInstr = makeGenInstr(&family, maxLvl, nDim, boundary, unit);
        const CompleteSGGenInstr builtInInstr =
            makeGenInstr(getClenshawCurtisNodes(), maxLvl, nDim, boundary, unit);
        const SparseGrid userSG(userInstr), builtInSG(builtInInstr);
        const DeltasSparseGrid userDSG(userInstr), builtInDSG(builtInInstr);
        for (const DataVector& point : queryPoints(nDim, unit)) {
          const std::string context = "d" + std::to_string(nDim) + " b" + std::to_string(boundary) +
                                      (unit ? " unit " : " shifted ") + point.toString();
          check(results(userSG, point), results(builtInSG, point), "SG " + context);
          check(results(userDSG, point), results(builtInDSG, point), "DSG " + context);
        }
      }
    }
  }
}

}  // namespace

BOOST_AUTO_TEST_SUITE(user_interpolation_method)

BOOST_AUTO_TEST_CASE(Forwarding_User_Method_Gives_The_Built_In_Results) {
  UserNodeFamily family(false);
  forEachConfig(family, [](const std::vector<double>& user, const std::vector<double>& builtIn,
                           const std::string& context) {
    BOOST_TEST_CONTEXT(context) {
      for (size_t k = 0; k < user.size(); k++) BOOST_CHECK_EQUAL(user[k], builtIn[k]);
    }
  });
  BOOST_CHECK_GT(family.basisValuesCalls.load(), 0u);
}

BOOST_AUTO_TEST_CASE(User_Method_With_Default_Basis_Values) {
  UserNodeFamily family(true);
  forEachConfig(family, [](const std::vector<double>& user, const std::vector<double>& builtIn,
                           const std::string& context) {
    BOOST_TEST_CONTEXT(context) {
      // Probing with unit vectors differs from the one-pass weights by round-off (Lebesgue
      // constants of the CC levels used here stay below 4)
      for (size_t k = 0; k < user.size(); k++) BOOST_CHECK_SMALL(user[k] - builtIn[k], 1e-12);
    }
  });
}

BOOST_AUTO_TEST_CASE(Methods_Take_Views_Of_Node_Lines_And_Buffers) {
  // All methods take views: the nodes of a cache line and the values inside a larger buffer
  // give bitwise the results of the same data as vectors (scalar, multi-output, weights)
  constexpr size_t N_OUTPUTS = 3;
  for (NodeFamily* const family : {getClenshawCurtisNodes(), getEquidistantNodes()}) {
    for (const GPCntType nInner : {1u, 3u, 7u, 15u}) {
      NodeCache cache;
      const NodeLine line = cache.getLine(NodeLineKey{.nodeFamily = family, .nInnerNodes = nInner});
      const std::span<const double> nodes = line.nodes(true);
      const std::vector<double> nodeVector(nodes.begin(), nodes.end());
      const size_t n = nodes.size();
      std::vector<double> buffer(1 + n * N_OUTPUTS + 1);
      for (size_t i = 0; i < buffer.size(); i++) buffer[i] = std::sin(0.7 * static_cast<double>(i));
      const std::span<const double> values =
          std::span<const double>(buffer).subspan(1, n * N_OUTPUTS);
      const std::vector<double> valueVector(values.begin(), values.end());
      const std::span<const double> scalarValues = values.first(n);
      const std::vector<double> scalarVector(scalarValues.begin(), scalarValues.end());
      const std::shared_ptr<const InterpolationMethod> methodPtr =
          family->getInterpolationMethod(static_cast<GPCntType>(n), true);
      const InterpolationMethod& method = *methodPtr;

      for (const double pos : {0.137, 0.5, 0.93}) {
        BOOST_TEST_CONTEXT("n " << n << " pos " << pos) {
          BOOST_CHECK_EQUAL(method.interpolate(pos, nodes, scalarValues),
                            method.interpolate(pos, nodeVector, scalarVector));
          std::vector<double> outBuffer(N_OUTPUTS + 2, -1.0), expected(N_OUTPUTS);
          method.interpolate(pos, nodes, values, N_OUTPUTS,
                             std::span<double>(outBuffer).subspan(1, N_OUTPUTS));
          method.interpolate(pos, nodeVector, valueVector, N_OUTPUTS, expected);
          BOOST_CHECK_EQUAL(outBuffer.front(), -1.0);
          BOOST_CHECK_EQUAL(outBuffer.back(), -1.0);
          for (size_t k = 0; k < N_OUTPUTS; k++) BOOST_CHECK_EQUAL(outBuffer[1 + k], expected[k]);
          std::vector<double> weights(n), weightsOfVector(n);
          method.basisValues(pos, nodes, weights);
          method.basisValues(pos, nodeVector, weightsOfVector);
          for (size_t i = 0; i < n; i++) BOOST_CHECK_EQUAL(weights[i], weightsOfVector[i]);
        }
      }
    }
  }
}

BOOST_AUTO_TEST_SUITE_END()
