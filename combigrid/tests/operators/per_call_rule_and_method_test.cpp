// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file per_call_rule_and_method_test.cpp
 * @brief Boost.Test cases for a quadrature rule / interpolation method given to one operator call
 * (options @c rule and @c method), for all dimensions or per dimension: same results as a node
 * family with that rule / method, nothing kept in the grid, kept data of the families neither used
 * nor changed, exceptions.
 */

#define BOOST_TEST_DYN_LINK
#include <omp.h>

#include <boost/test/unit_test.hpp>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstddef>
#include <functional>
#include <limits>
#include <optional>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/functions/level_to_grid_point_count_functions/level_to_grid_point_count_functions.hpp>
#include <sgpp/combigrid/functions/source_functions/source_function.hpp>
#include <sgpp/combigrid/functions/source_functions/vector_source_function.hpp>
#include <sgpp/combigrid/grids/deltas_sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_overrides/dimension_overrides.hpp>
#include <sgpp/combigrid/node_families/clenshaw_curtis_nodes.hpp>
#include <sgpp/combigrid/node_families/equidistant_nodes.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/node_families/node_set.hpp>
#include <sgpp/combigrid/operators/global_interpolation/deltas_sparse_grid_global_interpolation.hpp>
#include <sgpp/combigrid/operators/global_interpolation/global_interpolation.hpp>
#include <sgpp/combigrid/operators/global_interpolation/global_interpolation_options.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/interpolation_method.hpp>
#include <sgpp/combigrid/operators/quadrature/deltas_sparse_grid_quadrature.hpp>
#include <sgpp/combigrid/operators/quadrature/deltas_sparse_grid_quadrature_options.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_options.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/quadrature_rule.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <stdexcept>
#include <type_traits>
#include <vector>

using namespace sgpp::combigrid;
using sgpp::base::DataVector;

namespace {

/// Throws while armed and counts the calls of genWeights.
struct Probe {
  static inline std::atomic<bool> armed{false};
  static inline std::atomic<size_t> nCalls{0};

  static void visit() {
    nCalls++;
    if (armed) throw std::runtime_error("no weights");
  }
};

/// The width of the cell of each node (any nodes; uses the nodes).
class MidpointCells : public QuadRuleBase {
 public:
  void genWeights(const NodeSet& set, const std::span<double> out) const override {
    Probe::visit();
    const std::span<const double> x = set.nodes();
    for (size_t i = 0; i < x.size(); i++) {
      const double lower = (i == 0) ? 0.0 : 0.5 * (x[i - 1] + x[i]);
      const double upper = (i + 1 == x.size()) ? 1.0 : 0.5 * (x[i] + x[i + 1]);
      out[i] = upper - lower;
    }
  }
};

/// The value of the nearest node; the weights are the nodes themselves.
class NearestNode : public InterpolationMethodBase {
 public:
  void genWeights(const NodeSet& set, const std::span<double> out) const override {
    Probe::visit();
    std::ranges::copy(set.nodes(), out.begin());
  }
  void basisValues(const double x, std::span<const double>, const std::span<const double> weights,
                   const std::span<double> out) const override {
    std::ranges::fill(out, 0.0);
    const auto nearest = std::ranges::min_element(
        weights, {}, [x](const double node) { return std::abs(node - x); });
    out[static_cast<size_t>(nearest - weights.begin())] = 1.0;
  }
};

/// The nodes of @p Base with the rule and the method above.
template <typename Base>
class FamilyWithThem : public Base {
 public:
  QuadRule getQuadRule() const override { return MidpointCells(); }
  InterpolationMethod getInterpolationMethod() const override { return NearestNode(); }
};

double func(const DataVector& x) {
  double value = 1.0;
  for (size_t k = 0; k < x.size(); k++)
    value *= std::cos(0.4 * x[k] + 0.3 * static_cast<double>(k));
  return value;
}

void vectorFunc(const DataVector& x, const std::span<double> out) {
  out[0] = func(x);
  out[1] = x[0] * func(x);
}

CompleteSGGenInstr makeGenInstr(const NodeFamily& family, const size_t nDim, const LvlType maxLvl,
                                const LvlType boundary) {
  CompleteSGGenInstr genInstr(maxLvl, nDim);
  genInstr.setNodeFamily(family);
  genInstr.setLvl2GPCntFunc(doublingLvl2GPCntFunction);
  genInstr.setBoundaryLevelOffset(boundary);
  genInstr.setDomain({-0.5, 1.25});
  return genInstr;
}

template <typename Grid>
using QuadOptions = std::conditional_t<std::is_same_v<Grid, SparseGrid>, QuadratureOptions,
                                       DeltasSparseGridQuadratureOptions>;

/// The scalar and the vector-valued quadrature.
template <typename Grid>
std::vector<double> quad(const Grid& grid, const QuadOptions<Grid>& options) {
  const DataVector values = quadrature(VectorSourceFunc(vectorFunc, 2), grid, options);
  return {quadrature(SourceFunc(func), grid, options), values[0], values[1]};
}

/// The scalar and the vector-valued global interpolation at two points.
template <typename Grid>
std::vector<double> interp(const Grid& grid, const GlobalInterpolationOptions& options) {
  std::vector<double> results;
  for (const double t : {0.31, 1.25}) {
    const DataVector point(grid.nDim(), t);
    const DataVector values = interpolate(VectorSourceFunc(vectorFunc, 2), point, grid, options);
    results.insert(results.end(),
                   {interpolate(SourceFunc(func), point, grid, options), values[0], values[1]});
  }
  return results;
}

/// Calls @p check(run, own) for both operators on @p grid: @c run(given, keep) calls the operator
/// with or without the rule / method of this file and the option to keep data.
template <typename Grid, typename Check>
void forBothOperators(const Grid& grid, const Check& check) {
  check("quadrature", [&](const bool given, const bool keep) {
    QuadOptions<Grid> options{.useCrossCallOperatorDataCache = keep};
    if (given) options.rule = MidpointCells();
    return quad(grid, options);
  });
  check("interpolate", [&](const bool given, const bool keep) {
    GlobalInterpolationOptions options{.useCrossCallOperatorDataCache = keep};
    if (given) options.method = NearestNode();
    return interp(grid, options);
  });
}

/// Calls @p check(grid, gridOfTheFamilyWithThem) over grid types, families, offsets, dimensions.
template <typename Check>
void forAllGrids(const Check& check) {
  const auto run = [&](const NodeFamily& family, const NodeFamily& withThem) {
    for (const LvlType boundary : {LvlType{0}, LvlType{1}, LvlType{2}, LvlType{1000}}) {
      for (const size_t nDim : {size_t{1}, size_t{3}}) {
        const CompleteSGGenInstr genInstr = makeGenInstr(family, nDim, 3, boundary);
        const CompleteSGGenInstr other = makeGenInstr(withThem, nDim, 3, boundary);
        BOOST_TEST_CONTEXT("d" << nDim << " b" << boundary) {
          check(SparseGrid(genInstr), SparseGrid(other));
          check(DeltasSparseGrid(genInstr), DeltasSparseGrid(other));
        }
      }
    }
  };
  run(EquidistantNodes(), FamilyWithThem<EquidistantNodes>());
  run(ClenshawCurtisNodes(), FamilyWithThem<SecondTypeChebyshevNodes>());
}

}  // namespace

BOOST_AUTO_TEST_SUITE(per_call_rule_and_method)

BOOST_AUTO_TEST_CASE(Results_Equal_Those_Of_A_Family_With_The_Rule_And_Method) {
  forAllGrids([](const auto& grid, const auto& gridOfFamily) {
    std::vector<std::vector<double>> expected;
    forBothOperators(gridOfFamily,
                     [&](const char*, const auto& run) { expected.push_back(run(false, false)); });
    size_t i = 0;
    forBothOperators(grid, [&](const char* const name, const auto& run) {
      BOOST_TEST_CONTEXT(name) {
        const std::vector<double> own = run(false, false);
        for (const bool keep : {false, true}) {
          const std::vector<double> given = run(true, keep);
          BOOST_CHECK(given == expected[i]);  // bitwise
        }
        BOOST_CHECK(run(false, false) == own);
      }
      i++;
    });
  });
}

BOOST_AUTO_TEST_CASE(Nothing_Is_Kept_And_Kept_Data_Is_Not_Touched) {
  forAllGrids([](const auto& grid, const auto&) {
    forBothOperators(grid, [&](const char* const name, const auto& run) {
      BOOST_TEST_CONTEXT(name) {
        grid.clearCrossCallOperatorDataCache();
        Probe::nCalls = 0;
        const std::vector<double> given = run(true, true);
        const size_t nCallsOfOneRun = Probe::nCalls;
        BOOST_CHECK_GT(nCallsOfOneRun, 0u);
        BOOST_CHECK(grid.getCrossCallOperatorDataCacheEntries().empty());

        // Data of the family's rule / method kept before: not used by the given one, not changed
        const std::vector<double> own = run(false, true);
        BOOST_CHECK_EQUAL(Probe::nCalls.load(), nCallsOfOneRun);
        const size_t nEntries = grid.getCrossCallOperatorDataCacheEntries().size();
        const size_t bytes = grid.getCrossCallOperatorDataCacheBytes();
        BOOST_CHECK_EQUAL(nEntries, 1u);
        BOOST_CHECK(run(true, true) == given);
        BOOST_CHECK_EQUAL(Probe::nCalls.load(), 2 * nCallsOfOneRun);  // computed for every call
        BOOST_CHECK_EQUAL(grid.getCrossCallOperatorDataCacheEntries().size(), nEntries);
        BOOST_CHECK_EQUAL(grid.getCrossCallOperatorDataCacheBytes(), bytes);
        BOOST_CHECK(run(false, true) == own);
      }
    });
  });
}

BOOST_AUTO_TEST_CASE(Exceptions_Reach_The_Caller_At_Any_Thread_Count) {
  const int before = omp_get_max_threads();
  const CompleteSGGenInstr genInstr = makeGenInstr(ClenshawCurtisNodes(), 2, 5, 1);
  const SparseGrid sg(genInstr);
  const DeltasSparseGrid dsg(genInstr);
  const auto check = [](const char* const name, const auto& run) {
    BOOST_TEST_CONTEXT(name) {
      const std::vector<double> given = run(true, false), own = run(false, true);
      for (int repeat = 0; repeat < 2; repeat++) {
        Probe::armed = true;
        BOOST_CHECK_THROW(run(true, true), std::runtime_error);
        BOOST_CHECK(run(false, true) == own);  // the families' data is unaffected
        Probe::armed = false;
        BOOST_CHECK(run(true, false) == given);
      }
    }
  };
  for (const int nThreads : {1, 16}) {
    omp_set_num_threads(nThreads);
    forBothOperators(sg, check);
    forBothOperators(dsg, check);
  }
  omp_set_num_threads(before);
}

/// Checks that @p rules / @p methods on the grids of @p families give the results of the grids of
/// @p familiesWithThem.
void checkLists(const std::vector<NodeFamily>& families,
                const std::vector<NodeFamily>& familiesWithThem,
                const DimOverrides<QuadRule>& rules,
                const DimOverrides<InterpolationMethod>& methods) {
  const auto check = [&](const auto& grid, const auto& gridOfFamilies) {
    using Grid = std::remove_cvref_t<decltype(grid)>;
    for (const bool keep : {false, true}) {
      BOOST_CHECK(quad(grid, {.useCrossCallOperatorDataCache = keep, .rule = rules}) ==
                  quad(gridOfFamilies, QuadOptions<Grid>{}));  // bitwise
      BOOST_CHECK(interp(grid, {.useCrossCallOperatorDataCache = keep, .method = methods}) ==
                  interp(gridOfFamilies, {}));
    }
    BOOST_CHECK(grid.getCrossCallOperatorDataCacheEntries().empty());
  };
  for (const LvlType boundary : {LvlType{0}, LvlType{2}, LvlType{1000}}) {
    CompleteSGGenInstr genInstr = makeGenInstr(families[0], families.size(), 4, boundary);
    genInstr.setNodeFamilies(families);
    CompleteSGGenInstr other = genInstr;
    other.setNodeFamilies(familiesWithThem);
    BOOST_TEST_CONTEXT("b" << boundary) {
      check(SparseGrid(genInstr), SparseGrid(other));
      check(DeltasSparseGrid(genInstr), DeltasSparseGrid(other));
    }
  }
}

BOOST_AUTO_TEST_CASE(Lists_With_One_Entry_Per_Dimension) {
  const NodeFamily equi = EquidistantNodes(), cc = ClenshawCurtisNodes();
  const NodeFamily equiWithThem = FamilyWithThem<EquidistantNodes>();
  const NodeFamily ccWithThem = FamilyWithThem<SecondTypeChebyshevNodes>();
  const QuadRule rule = MidpointCells();
  const InterpolationMethod method = NearestNode();

  // Dimensions with the same nodes but different rules / methods
  checkLists({equi, equi, equi}, {equiWithThem, equi, equiWithThem}, {rule, std::nullopt, rule},
             {method, std::nullopt, method});
  checkLists({cc, cc}, {cc, ccWithThem}, {std::nullopt, MidpointCells()},
             {std::nullopt, NearestNode()});
  // Mixed families, all entries given, one dimension
  checkLists({cc, equi}, {ccWithThem, equi}, {rule, std::nullopt}, {method, std::nullopt});
  checkLists({cc, equi}, {ccWithThem, equiWithThem}, {rule, rule}, {method, method});
  checkLists({cc, equi}, {ccWithThem, equiWithThem}, rule, method);
  checkLists({cc}, {ccWithThem}, {rule}, {method});
  // Rules and methods that fit one of the families only
  checkLists({cc, equi}, {cc, equi}, {cc->getQuadRule(), std::nullopt},
             {cc->getInterpolationMethod(), equi->getInterpolationMethod()});
}

BOOST_AUTO_TEST_CASE(Lists_Without_Rules_And_Lists_That_Do_Not_Fit) {
  const CompleteSGGenInstr genInstr = makeGenInstr(ClenshawCurtisNodes(), 2, 3, 1);
  const auto check = [](const auto& grid) {
    using Grid = std::remove_cvref_t<decltype(grid)>;
    // Without any entry: as without a list, so the data is kept
    const std::vector<double> ownQuad = quad(grid, QuadOptions<Grid>{});
    const std::vector<double> ownInterp = interp(grid, {});
    grid.clearCrossCallOperatorDataCache();
    BOOST_CHECK(quad(grid, {.useCrossCallOperatorDataCache = true,
                            .rule = {std::nullopt, std::nullopt}}) == ownQuad);
    BOOST_CHECK(interp(grid, {.method = {std::nullopt, std::nullopt}}) == ownInterp);
    BOOST_CHECK_EQUAL(grid.getCrossCallOperatorDataCacheEntries().size(), 2u);

    // The wrong length, also without any entry
    const QuadRule rule = MidpointCells();
    const InterpolationMethod method = NearestNode();
    BOOST_CHECK_THROW(quad(grid, {.rule = {rule}}), std::invalid_argument);
    BOOST_CHECK_THROW(quad(grid, {.rule = {rule, rule, rule}}), std::invalid_argument);
    BOOST_CHECK_THROW(quad(grid, {.rule = {std::nullopt}}), std::invalid_argument);
    BOOST_CHECK_THROW(interp(grid, {.method = {method}}), std::invalid_argument);
    BOOST_CHECK_THROW(interp(grid, {.method = {method, method, method}}), std::invalid_argument);
    BOOST_CHECK_THROW(interp(grid, {.method = {std::nullopt}}), std::invalid_argument);
  };
  check(SparseGrid(genInstr));
  check(DeltasSparseGrid(genInstr));
}

BOOST_AUTO_TEST_CASE(The_Rule_Of_The_Family_Is_Not_Needed) {
  // A family without a rule can be used with a given one
  class NoRule : public EquidistantNodes {
   public:
    QuadRule getQuadRule() const override { throw std::logic_error("no rule"); }
  };
  const CompleteSGGenInstr genInstr = makeGenInstr(NoRule(), 2, 3, 1);
  const SparseGrid sg(genInstr);
  const DeltasSparseGrid dsg(genInstr);
  BOOST_CHECK_THROW(quadrature(SourceFunc(func), sg), std::logic_error);
  const double value = quadrature(SourceFunc(func), sg, {.rule = MidpointCells()});
  BOOST_CHECK(std::isfinite(value));
  BOOST_CHECK_CLOSE_FRACTION(quadrature(SourceFunc(func), dsg, {.rule = MidpointCells()}), value,
                             1e-12);
}

BOOST_AUTO_TEST_SUITE_END()
