// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file nested_growths_test.cpp
 * @brief Boost.Test cases for deltas sparse grids with every kind of nested combination of node
 * family and growth function, and for the errors of the others.
 *
 * The oracle is the @c SparseGrid of the same instruction, which does not depend on nestedness: the
 * operators of both grids give the same results up to round-off.
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/tools/context.hpp>
#include <boost/test/unit_test.hpp>

#include <algorithm>
#include <cmath>
#include <functional>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_criteria.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_quad_gain_indicator.hpp>
#include <sgpp/combigrid/functions/growth_functions/doubling_growth.hpp>
#include <sgpp/combigrid/functions/growth_functions/growth_function.hpp>
#include <sgpp/combigrid/functions/growth_functions/linear_growth.hpp>
#include <sgpp/combigrid/functions/source_functions/source_function.hpp>
#include <sgpp/combigrid/grids/deltas_sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/node_cache/node_cache.hpp>
#include <sgpp/combigrid/node_families/clenshaw_curtis_nodes.hpp>
#include <sgpp/combigrid/node_families/equidistant_nodes.hpp>
#include <sgpp/combigrid/node_families/first_type_chebyshev_nodes.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/node_families/node_family_base.hpp>
#include <sgpp/combigrid/node_families/node_set.hpp>
#include <sgpp/combigrid/operators/global_interpolation/deltas_sparse_grid_global_interpolation.hpp>
#include <sgpp/combigrid/operators/global_interpolation/global_interpolation.hpp>
#include <sgpp/combigrid/operators/linear_interpolation/deltas_sparse_grid_linear_interpolation.hpp>
#include <sgpp/combigrid/operators/linear_interpolation/linear_interpolation.hpp>
#include <sgpp/combigrid/operators/quadrature/deltas_sparse_grid_quadrature.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/quadrature_rule.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <stdexcept>
#include <string>
#include <typeinfo>
#include <vector>

#include "../functions/growth_functions/growth_test_tools.hpp"

using namespace sgpp::combigrid;
using growth_test_tools::FuncGrowth;
using sgpp::base::DataVector;

namespace {

GPCntType doubling(const LvlType lvl) { return (2u << lvl) - 1; }
/// 1, 1, 3, 7, ...: with boundary level offset 1 the usual 1, 3, 5, 9, ... points; level 1 adds
/// the boundary nodes only.
GPCntType standardClenshawCurtis(const LvlType lvl) { return lvl == 0 ? 1 : (1u << lvl) - 1; }
/// 1, 3, 7, 7, 15, 15, ...: the smallest doubling count that is at least 2 l + 1.
GPCntType slow(const LvlType lvl) {
  GPCntType n = 1;
  while (n < 2 * lvl + 1) n = 2 * n + 1;
  return n;
}
/// 1, 1, 3, 3, 7, 7, ...: every second level adds no nodes.
GPCntType slower(const LvlType lvl) { return doubling(lvl / 2); }
/// 2, 8, 26, ...: every cell is divided into three.
GPCntType tripling(const LvlType lvl) { return lvl == 0 ? 2 : 3 * tripling(lvl - 1) + 2; }
/// 1, 3, 9, 27, ...: nested for first-type Chebyshev nodes.
GPCntType timesThree(const LvlType lvl) { return lvl == 0 ? 1 : 3 * timesThree(lvl - 1); }
/// 1, 3, 7, 8, ...: nested for equidistant nodes up to level 2 only.
GPCntType nestedUpToLevel2(const LvlType lvl) { return lvl <= 2 ? doubling(lvl) : 5 + lvl; }
/// 7, 3, 1, 1, ...
GPCntType decreasing(const LvlType lvl) { return lvl < 2 ? doubling(2 - lvl) : 1; }

double smooth(const DataVector& x) {
  double s = 0.3;
  for (size_t k = 0; k < x.size(); k++) s += static_cast<double>(k + 1) * x[k];
  return std::exp(-s) + std::cos(s);
}

/// The nodes (i / (n + 1))^1.7 with nothing but the nodes, a rule (midpoint cells) and the
/// comparison: nested as equidistant ones, but only up to round-off, found out by the defaults of
/// the base class.
class PowerNodes : public NodeFamilyBase {
 public:
  class CellRule : public QuadRuleBase {
   public:
    void genWeights(const NodeSet& set, const std::span<double> out) const override {
      const std::span<const double> x = set.nodes();
      for (size_t i = 0; i < x.size(); i++) {
        const double lower = i == 0 ? 0.0 : (x[i - 1] + x[i]) / 2;
        const double upper = i + 1 == x.size() ? 1.0 : (x[i] + x[i + 1]) / 2;
        out[i] = upper - lower;
      }
    }
  };

  void genInnerNodes(const std::span<double> out) const override {
    const auto nNodes = static_cast<double>(out.size());
    for (size_t i = 0; i < out.size(); i++) {
      out[i] = std::pow(static_cast<double>(i + 1) / (nNodes + 1.0), 1.7);
    }
  }
  QuadRule getQuadRule() const override { return CellRule(); }
  bool operator==(const NodeFamilyBase& other) const override {
    return typeid(*this) == typeid(other);
  }
};

/// Power nodes with an own delta generator that takes every second node (right for the doubling
/// growth only) and does not check the counts.
class UncheckedDeltaNodes : public PowerNodes {
 public:
  void genDeltaNodes(const GPCntType nInnerNodes, GPCntType,
                     const std::span<double> out) const override {
    const DataVector nodes = NodeFamilyBase::genInnerNodes(nInnerNodes);
    for (size_t i = 0; i < out.size(); i++) out[i] = nodes[std::min(2 * i, nodes.size() - 1)];
  }
};

struct Config {
  std::string name;
  NodeFamily family;
  FuncGrowth::Func growth;
  LvlType maxLvl;
};

std::vector<Config> nestedConfigs() {
  std::vector<Config> configs{{"cheb1 timesThree", FirstTypeChebyshevNodes(), timesThree, 3}};
  const std::vector<std::pair<std::string, NodeFamily>> families{
      {"cc", ClenshawCurtisNodes()}, {"equi", EquidistantNodes()}, {"power", PowerNodes()}};
  for (const auto& [name, family] : families) {
    // High levels amplify the round-off of the global interpolation (not the cc nodes)
    configs.push_back({name + " doubling", family, doubling, name == "cc" ? 4u : 3u});
    configs.push_back(
        {name + " standardCC", family, standardClenshawCurtis, name == "cc" ? 5u : 4u});
    configs.push_back({name + " slow", family, slow, 5});
    configs.push_back({name + " slower", family, slower, 6});
    configs.push_back({name + " tripling", family, tripling, name == "cc" ? 2u : 1u});
  }
  return configs;
}

void checkClose(const double actual, const double expected, const std::string& what) {
  BOOST_TEST_CONTEXT(what << ": " << actual << " vs. " << expected) {
    BOOST_CHECK_SMALL(actual - expected, 1e-11 * std::max(1.0, std::abs(expected)));
  }
}

/// The three operators give the same on both grid types.
void checkSameResults(const DeltasSparseGrid& dsg, const SparseGrid& sg) {
  const SourceFunc f(smooth);
  checkClose(quadrature(f, dsg), quadrature(f, sg), "quadrature");
  for (const double start : {-0.93, -0.7}) {
    DataVector point(sg.nDim());
    for (size_t k = 0; k < point.size(); k++) point[k] = start + 0.57 * static_cast<double>(k);
    checkClose(interpolate(f, point, dsg), interpolate(f, point, sg), "interpolate");
    checkClose(interpolateLinear(f, point, dsg), interpolateLinear(f, point, sg),
               "interpolateLinear");
  }
}

/// Every node of the finest level of each dimension is stored in one level only.
void checkNodesArePartitioned(const DeltasSparseGrid& dsg, const SparseGrid& sg) {
  for (size_t dim = 0; dim < sg.nDim(); dim++) {
    size_t nNodes = 0;
    for (LvlType lvl = 0; lvl <= sg.maxLvl(dim); lvl++) nNodes += dsg.nNodes(dim, lvl);
    BOOST_CHECK_EQUAL(nNodes, sg.nNodes(dim, sg.maxLvl(dim)));
  }
}

/// Checks that @p action throws std::invalid_argument with a message containing all @p parts.
void checkNotNested(const std::function<void()>& action, const std::vector<std::string>& parts) {
  try {
    action();
    BOOST_ERROR("no exception");
  } catch (const std::invalid_argument& e) {
    const std::string message = e.what();
    for (const std::string& part : parts) {
      BOOST_CHECK_MESSAGE(message.find(part) != std::string::npos,
                          "'" << part << "' is missing in: " << message);
    }
  }
}

/// Adds @p nTensorGrids multi-indices per call.
DimAdaptRefCriteria budget(const size_t nTensorGrids) {
  DimAdaptRefCriteria criteria;
  criteria.maxTensorGrids = nTensorGrids;
  criteria.maxBulk = 4;
  return criteria;
}

}  // namespace

BOOST_AUTO_TEST_SUITE(nested_growths)

BOOST_AUTO_TEST_CASE(Deltas_Sparse_Grid_Equals_Sparse_Grid) {
  for (const Config& config : nestedConfigs()) {
    for (const size_t nDim : {1u, 3u}) {
      for (const LvlType offset : {0u, 1u, 2u, 1000u}) {
        BOOST_TEST_CONTEXT(config.name << ", d" << nDim << ", offset " << offset) {
          CompleteSGGenInstr genInstr(config.maxLvl, nDim);
          genInstr.setNodeFamily(config.family);
          genInstr.setGrowthFunction(FuncGrowth(config.growth));
          genInstr.setBoundaryLevelOffset(offset);
          genInstr.setDomain({-1, 2});
          NodeCache cache;
          const SparseGrid sg(genInstr, cache);
          const DeltasSparseGrid dsg(genInstr, cache);
          checkNodesArePartitioned(dsg, sg);
          checkSameResults(dsg, sg);
        }
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(Mixed_Families_And_Growths_Per_Dimension) {
  // Equal neighbours with different maximum levels, equal dimensions that are no neighbours
  CompleteSGGenInstr genInstr(4, 5);
  genInstr.setNodeFamilies({ClenshawCurtisNodes(), ClenshawCurtisNodes(), FirstTypeChebyshevNodes(),
                            PowerNodes(), ClenshawCurtisNodes()});
  genInstr.setGrowthFunctions({FuncGrowth(standardClenshawCurtis),
                               FuncGrowth(standardClenshawCurtis), FuncGrowth(timesThree),
                               FuncGrowth(slower), DoublingGrowth()});
  genInstr.setDomain({-1, 2});
  for (const LvlType offset : {0u, 1u, 3u}) {
    BOOST_TEST_CONTEXT("offset " << offset) {
      genInstr.setBoundaryLevelOffset(offset);
      const SparseGrid sg(genInstr);
      const DeltasSparseGrid dsg(genInstr);
      checkNodesArePartitioned(dsg, sg);
      checkSameResults(dsg, sg);
    }
  }
}

BOOST_AUTO_TEST_CASE(Non_Nested_Combinations_Throw) {
  const auto construct = [](const NodeFamily& family, const GrowthFunction& growth,
                            const LvlType maxLvl) {
    CompleteSGGenInstr genInstr(maxLvl, 3);
    genInstr.setNodeFamilyForDim(family, 1);
    genInstr.setGrowthFunctionForDim(growth, 1);
    BOOST_CHECK_NO_THROW(SparseGrid{genInstr});
    const DeltasSparseGrid grid(genInstr);
  };
  const std::vector<NodeFamily> families{EquidistantNodes(), ClenshawCurtisNodes(),
                                         FirstTypeChebyshevNodes(), PowerNodes()};
  for (const NodeFamily& family : families) {
    BOOST_TEST_CONTEXT(typeid(*family).name()) {
      checkNotNested([&]() { construct(family, LinearGrowth(), 3); },
                     {"dimension 1", "level 0 (count 1)", "level 1 (count 2)"});
      checkNotNested(
          [&]() { construct(family, FuncGrowth(decreasing), 3); },
          {"dimension 1", "level 0 (count 7)", "level 1 (count 3; the growth function decreases)"});
      BOOST_CHECK_NO_THROW(construct(family, LinearGrowth(), 0));  // One level: nothing to nest
    }
  }
  checkNotNested([&]() { construct(FirstTypeChebyshevNodes(), DoublingGrowth(), 2); },
                 {"dimension 1", "level 1 (count 3)", "level 2 (count 7)"});
  checkNotNested([&]() { construct(ClenshawCurtisNodes(), FuncGrowth(timesThree), 2); },
                 {"dimension 1", "level 1 (count 3)", "level 2 (count 9)"});
  // Only the levels of the grid count
  BOOST_CHECK_NO_THROW(construct(EquidistantNodes(), FuncGrowth(nestedUpToLevel2), 2));
  checkNotNested([&]() { construct(EquidistantNodes(), FuncGrowth(nestedUpToLevel2), 3); },
                 {"dimension 1", "level 2 (count 7)", "level 3 (count 8)"});
}

BOOST_AUTO_TEST_CASE(Delta_Generator_Without_Check) {
  // The grid does not rely on the generator to notice that the nodes are not nested, neither with
  // new lines nor with lines the cache holds already
  NodeCache cache;
  CompleteSGGenInstr genInstr(3, 2);
  genInstr.setNodeFamily(UncheckedDeltaNodes());
  genInstr.setDomain({-1, 2});
  checkSameResults(DeltasSparseGrid(genInstr, cache), SparseGrid(genInstr, cache));

  genInstr.setGrowthFunction(LinearGrowth());
  cache.getLine(
      {.nodeFamily = UncheckedDeltaNodes(), .nInnerNodes = 2, .nInnerNodesOfCoarserSet = 1});
  checkNotNested([&]() { const DeltasSparseGrid grid(genInstr, cache); },
                 {"dimension 0", "level 0 (count 1)", "level 1 (count 2)"});

  // Refinement: nested up to level 2 only
  CompleteSGGenInstr startInstr(1, 2);
  startInstr.setNodeFamily(UncheckedDeltaNodes());
  startInstr.setGrowthFunctionForDim(FuncGrowth(nestedUpToLevel2), 1);
  DeltasSparseGrid grid(startInstr);
  const SourceFunc f(smooth);
  DimAdaptRefQuadGainIndicator indicator(f);
  checkNotNested([&]() { grid.refine(indicator, budget(30)); },
                 {"dimension 1", "level 2 (count 7)", "level 3 (count 8)"});
}

BOOST_AUTO_TEST_CASE(Refinement_With_Custom_Growths) {
  // Both grid types grow the same set; the operators agree afterwards
  const SourceFunc f(smooth);
  for (const FuncGrowth::Func growth : {standardClenshawCurtis, slow, slower}) {
    for (const NodeFamily& family : {NodeFamily(ClenshawCurtisNodes()), NodeFamily(PowerNodes())}) {
      CompleteSGGenInstr genInstr(1, 3);
      genInstr.setNodeFamily(family);
      genInstr.setGrowthFunction(FuncGrowth(growth));
      genInstr.setBoundaryLevelOffset(1);
      genInstr.setDomain({-1, 2});
      SparseGrid sg(genInstr);
      DeltasSparseGrid dsg(genInstr);
      BOOST_TEST_CONTEXT(typeid(*family).name() << ", n(3) = " << growth(3)) {
        DimAdaptRefQuadGainIndicator indicator(f), dsgIndicator(f);
        for (int call = 0; call < 4; call++) {  // Kept levels and new ones
          BOOST_CHECK_GT(sg.refine(indicator, budget(6)).addedTensorGrids, size_t{0});
          dsg.refine(dsgIndicator, budget(6));
          BOOST_CHECK(dsg.getCTCoeffMIClosure().sameSet(sg.getCTCoeffMIClosure()));
          checkNodesArePartitioned(dsg, sg);
          checkSameResults(dsg, sg);
        }
      }
    }
  }
}

BOOST_AUTO_TEST_CASE(Refinement_To_A_Level_That_Is_Not_Nested_Throws) {
  const SourceFunc f(smooth);
  CompleteSGGenInstr genInstr(1, 2);
  genInstr.setGrowthFunctionForDim(FuncGrowth(nestedUpToLevel2), 1);
  DeltasSparseGrid grid(genInstr);
  DimAdaptRefQuadGainIndicator indicator(f);
  BOOST_CHECK_NO_THROW(grid.refine(indicator, budget(1)));
  checkNotNested([&]() { grid.refine(indicator, budget(30)); },
                 {"dimension 1", "level 2 (count 7)", "level 3 (count 8)"});
  // The grid may only be destroyed; the indicator stays usable
  SparseGrid sg(genInstr);
  BOOST_CHECK_NO_THROW(sg.refine(indicator, budget(30)));
}

BOOST_AUTO_TEST_SUITE_END()
