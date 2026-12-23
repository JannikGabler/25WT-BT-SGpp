// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file quad_gain_weights_lifetime_test.cpp
 * @brief Boost.Test cases for the 1D weights @c DimAdaptRefQuadGainIndicator keeps across calls:
 * grids and node caches of earlier calls may be gone, a failing rule leaves the indicator usable,
 * copies are independent.
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/unit_test.hpp>

#include <atomic>
#include <cmath>
#include <cstddef>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_criteria.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_quad_gain_indicator.hpp>
#include <sgpp/combigrid/functions/source_functions/source_function.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/node_cache/node_cache.hpp>
#include <sgpp/combigrid/node_families/clenshaw_curtis_nodes.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/node_families/node_set.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/quadrature_rule.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <stdexcept>

using namespace sgpp::combigrid;
using sgpp::base::DataVector;

namespace {

/// The width of the cell of each node (uses the nodes); throws for more than @c throwAbove nodes.
class CellRule : public QuadRuleBase {
 public:
  void genWeights(const NodeSet& set, const std::span<double> out) const override {
    nCalls++;
    if (set.size() > throwAbove) throw std::runtime_error("no weights");
    const std::span<const double> x = set.nodes();
    for (size_t i = 0; i < x.size(); i++) {
      const double lower = (i == 0) ? 0.0 : 0.5 * (x[i - 1] + x[i]);
      const double upper = (i + 1 == x.size()) ? 1.0 : 0.5 * (x[i] + x[i + 1]);
      out[i] = upper - lower;
    }
  }
  static inline std::atomic<size_t> throwAbove{1000000};
  static inline std::atomic<size_t> nCalls{0};
};

class CellFamily : public ClenshawCurtisNodes {
 public:
  QuadRule getQuadRule() const override { return CellRule(); }
};

double func(const DataVector& x) { return std::exp(-x[0]) * std::cos(2.0 * x[1]) + x[0] * x[1]; }

/// Refines a grid of its own (complete, level @p maxLvl) on a node cache of its own; both are gone
/// when the function returns.
double refineNewGrid(DimAdaptRefQuadGainIndicator& gain, const NodeFamily& family,
                     const LvlType maxLvl, const size_t maxEvaluations) {
  NodeCache cache;
  CompleteSGGenInstr genInstr(maxLvl, 2);
  genInstr.setNodeFamily(family);
  genInstr.setBoundaryLevelOffset(1);
  SparseGrid grid(genInstr, cache);
  DimAdaptRefCriteria criteria;
  criteria.maxBulk = 4;
  criteria.maxEvaluations = maxEvaluations;
  grid.refine(gain, criteria);
  return gain.getIntegral()[0];
}

}  // namespace

BOOST_AUTO_TEST_SUITE(quad_gain_weights_lifetime)

BOOST_AUTO_TEST_CASE(Grids_And_Caches_Of_Earlier_Calls_May_Be_Gone) {
  const NodeFamily family = CellFamily();
  const SourceFunc f(func);
  DimAdaptRefQuadGainIndicator kept(f);
  for (const auto& [maxLvl, budget] : {std::pair<LvlType, size_t>{1, 100}, {0, 1000}, {3, 5000}}) {
    DimAdaptRefQuadGainIndicator fresh(f);
    BOOST_CHECK_EQUAL(refineNewGrid(kept, family, maxLvl, budget),
                      refineNewGrid(fresh, family, maxLvl, budget));
  }
  // All levels are known: no weights are computed again
  CellRule::nCalls = 0;
  refineNewGrid(kept, family, 3, 5000);
  BOOST_CHECK_EQUAL(CellRule::nCalls.load(), 0u);
}

BOOST_AUTO_TEST_CASE(A_Failing_Rule_Leaves_The_Indicator_Usable) {
  const NodeFamily family = CellFamily();
  const SourceFunc f(func);
  DimAdaptRefQuadGainIndicator failing(f), fresh(f);
  CellRule::throwAbove = 9;  // level 3 (17 nodes) fails in a later round of the call
  BOOST_CHECK_THROW(refineNewGrid(failing, family, 1, 5000), std::runtime_error);
  BOOST_CHECK_THROW(refineNewGrid(failing, family, 1, 5000), std::runtime_error);
  CellRule::throwAbove = 1000000;
  BOOST_CHECK_EQUAL(refineNewGrid(failing, family, 1, 5000), refineNewGrid(fresh, family, 1, 5000));
}

BOOST_AUTO_TEST_CASE(Copies_Are_Independent) {
  const NodeFamily family = CellFamily();
  const SourceFunc f(func);
  DimAdaptRefQuadGainIndicator original(f), fresh(f);
  refineNewGrid(original, family, 1, 500);
  DimAdaptRefQuadGainIndicator copy = original;
  BOOST_CHECK_EQUAL(copy.getIntegral()[0], original.getIntegral()[0]);
  const double expected = refineNewGrid(fresh, family, 2, 3000);
  BOOST_CHECK_EQUAL(refineNewGrid(copy, family, 2, 3000), expected);
  BOOST_CHECK_EQUAL(refineNewGrid(original, family, 2, 3000), expected);
}

BOOST_AUTO_TEST_SUITE_END()
