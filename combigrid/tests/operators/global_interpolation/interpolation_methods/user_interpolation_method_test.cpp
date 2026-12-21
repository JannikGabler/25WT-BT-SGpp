// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file user_interpolation_method_test.cpp
 * @brief Boost.Test cases for user-defined interpolation methods (@c InterpolationMethodBase) in
 * the global interpolation operators of @c SparseGrid and @c DeltasSparseGrid.
 *
 * A user node family (the Clenshaw-Curtis nodes) hands out its own method: one that forwards both
 * functions to the built-in method (the operators must give the built-in results bitwise and call
 * the user method), and piecewise linear interpolation, which needs no weights (the combination of
 * its tensor products is the multilinear interpolant of @c interpolateLinear).
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/unit_test.hpp>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstddef>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/functions/level_to_grid_point_count_functions/level_to_grid_point_count_functions.hpp>
#include <sgpp/combigrid/functions/source_functions/source_function.hpp>
#include <sgpp/combigrid/functions/source_functions/vector_source_function.hpp>
#include <sgpp/combigrid/grids/deltas_sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/node_families/equidistant_nodes.hpp>
#include <sgpp/combigrid/node_families/getter/clenshaw_curtis_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/getter/equidistant_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/node_families/node_set.hpp>
#include <sgpp/combigrid/node_families/second_type_chebyshev_nodes.hpp>
#include <sgpp/combigrid/operators/global_interpolation/deltas_sparse_grid_global_interpolation.hpp>
#include <sgpp/combigrid/operators/global_interpolation/global_interpolation.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/interpolation_method.hpp>
#include <sgpp/combigrid/operators/linear_interpolation/deltas_sparse_grid_linear_interpolation.hpp>
#include <sgpp/combigrid/operators/linear_interpolation/linear_interpolation.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <string>
#include <vector>

using namespace sgpp::combigrid;
using DataVector = sgpp::base::DataVector;

namespace {

/// Counts the calls of the user methods (all threads).
struct Calls {
  std::atomic<size_t> genWeights{0};
  std::atomic<size_t> basisValues{0};
};

/// Forwards both functions to a built-in method and counts the calls.
class ForwardingMethod : public InterpolationMethodBase {
 public:
  ForwardingMethod(InterpolationMethod method, Calls& calls)
      : method_(std::move(method)), calls_(&calls) {}

  void genWeights(const NodeSet& set, const std::span<double> out) const override {
    calls_->genWeights++;
    method_->genWeights(set, out);
  }

  void basisValues(const double x, const std::span<const double> nodes,
                   const std::span<const double> weights,
                   const std::span<double> out) const override {
    calls_->basisValues++;
    method_->basisValues(x, nodes, weights, out);
  }

 private:
  InterpolationMethod method_;
  Calls* calls_;
};

/// Piecewise linear interpolation, extended linearly outside of the nodes: needs no weights.
class PiecewiseLinear : public InterpolationMethodBase {
 public:
  void genWeights(const NodeSet&, const std::span<double> out) const override {
    std::ranges::fill(out, 0.0);
  }

  void basisValues(const double x, const std::span<const double> nodes, std::span<const double>,
                   const std::span<double> out) const override {
    std::ranges::fill(out, 0.0);
    if (nodes.size() == 1) {
      out[0] = 1.0;
      return;
    }
    const auto upper = static_cast<size_t>(std::ranges::upper_bound(nodes, x) - nodes.begin());
    const size_t i = std::clamp<size_t>(upper, 1, nodes.size() - 1);
    out[i] = (x - nodes[i - 1]) / (nodes[i] - nodes[i - 1]);
    out[i - 1] = 1.0 - out[i];
  }
};

/// The Clenshaw-Curtis nodes with a forwarding method.
class ForwardingFamily : public node_families::SecondTypeChebyshevNodes {
 public:
  InterpolationMethod getInterpolationMethod() const override {
    return ForwardingMethod(SecondTypeChebyshevNodes::getInterpolationMethod(), calls);
  }
  mutable Calls calls;
};

/// The equidistant nodes with piecewise linear interpolation.
class PiecewiseLinearFamily : public node_families::EquidistantNodes {
 public:
  InterpolationMethod getInterpolationMethod() const override { return PiecewiseLinear(); }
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
void forEachConfig(NodeFamily& family, Check check) {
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
  static ForwardingFamily family;  // outlives its node lines in the global node cache
  family.calls.genWeights = 0;
  family.calls.basisValues = 0;
  forEachConfig(family, [](const std::vector<double>& user, const std::vector<double>& builtIn,
                           const std::string& context) {
    BOOST_TEST_CONTEXT(context) {
      for (size_t k = 0; k < user.size(); k++) BOOST_CHECK_EQUAL(user[k], builtIn[k]);
    }
  });
  BOOST_CHECK_GT(family.calls.genWeights.load(), 0u);
  BOOST_CHECK_GT(family.calls.basisValues.load(), 0u);
}

BOOST_AUTO_TEST_CASE(Piecewise_Linear_Method_Gives_The_Multilinear_Interpolant) {
  // With boundary nodes on all levels, the tensor products of the 1D piecewise linear interpolants
  // are the multilinear interpolants of the tensor grids
  static PiecewiseLinearFamily family;  // outlives its node lines in the global node cache
  for (const size_t nDim : {1u, 2u, 3u}) {
    for (const bool unit : {true, false}) {
      CompleteSGGenInstr genInstr(nDim == 1 ? 5 : 3, nDim);
      genInstr.setNodeFamily(&family);
      genInstr.setLvl2GPCntFunc(doublingLvl2GPCntFunction);
      genInstr.setBoundaryLevelOffset(0);
      if (!unit) genInstr.setDomain({-1.0, 2.5});
      const SparseGrid sg(genInstr);
      const DeltasSparseGrid dsg(genInstr);
      const SourceFunc f(testFunc);
      for (const DataVector& point : queryPoints(nDim, unit)) {
        BOOST_TEST_CONTEXT("d" << nDim << (unit ? " unit " : " shifted ") << point.toString()) {
          BOOST_CHECK_SMALL(interpolate(f, point, sg) - interpolateLinear(f, point, sg), 1e-13);
          BOOST_CHECK_SMALL(interpolate(f, point, dsg) - interpolateLinear(f, point, dsg), 1e-13);
        }
      }
    }
  }
}

BOOST_AUTO_TEST_SUITE_END()
