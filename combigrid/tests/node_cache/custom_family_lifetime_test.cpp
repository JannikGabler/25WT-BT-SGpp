// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file custom_family_lifetime_test.cpp
 * @brief Boost.Test cases for custom node families and @c NodeCache: a cached line belongs to its
 * family, not to an address, and keeps it alive.
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/unit_test.hpp>

#include <cmath>
#include <cstddef>
#include <memory>
#include <optional>
#include <sgpp/combigrid/functions/level_to_grid_point_count_functions/level_to_grid_point_count_functions.hpp>
#include <sgpp/combigrid/functions/source_functions/source_function.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/node_cache/node_cache.hpp>
#include <sgpp/combigrid/node_cache/node_line.hpp>
#include <sgpp/combigrid/node_families/equidistant_nodes.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/node_families/node_set.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <utility>

using namespace sgpp::combigrid;

namespace {

/// The nodes ((i + 1) / (n + 1))^p; the shared token tells whether an object of the family exists.
class PowerNodes : public EquidistantNodes {
 public:
  explicit PowerNodes(const double p, std::shared_ptr<int> token = nullptr,
                      const size_t keepThreshold = 0)
      : p_(p), token_(std::move(token)), keepThreshold_(keepThreshold) {}
  size_t getSuggestedNodeCacheKeepThreshold() const override { return keepThreshold_; }
  using EquidistantNodes::genNodesWithoutBoundary;
  void genNodesWithoutBoundary(const GPCntType nNodes, const std::span<double> out) const override {
    for (GPCntType i = 0; i < nNodes; i++) out[i] = std::pow((i + 1.0) / (nNodes + 1.0), p_);
  }

 private:
  double p_;
  std::shared_ptr<int> token_;
  size_t keepThreshold_;
};

/// The middle node (level 0, with boundary nodes) of a grid with the nodes of the exponent @p p,
/// whose family object is gone when the function returns (the next call may reuse its address).
double middleNodeOfAGrid(const double p) {
  const PowerNodes family(p);
  CompleteSGGenInstr genInstr(3, 2);
  genInstr.setNodeFamily(family);
  genInstr.setLvl2GPCntFunc(doublingLvl2GPCntFunction);
  const SparseGrid grid(genInstr);
  return grid.getUnitNodes(0, 0)[1];
}

}  // namespace

BOOST_AUTO_TEST_SUITE(custom_family_lifetime)

BOOST_AUTO_TEST_CASE(Every_Family_Gets_Its_Own_Nodes) {
  // All grids use the global cache, which keeps the lines of the families of earlier rounds
  for (int round = 0; round < 3; round++) {
    for (const double p : {1.0, 2.0, 3.0}) {
      BOOST_CHECK_EQUAL(middleNodeOfAGrid(p), std::pow(0.5, p));
    }
  }
}

BOOST_AUTO_TEST_CASE(Different_Families_With_Equal_Counts_Share_No_Lines) {
  NodeCache cache;
  const NodeFamily linear = PowerNodes(1.0), quadratic = PowerNodes(2.0);
  const NodeLine a = cache.getLine({linear, 7});
  const NodeLine b = cache.getLine({quadratic, 7});
  BOOST_CHECK_NE(a.nodes(true).data(), b.nodes(true).data());
  BOOST_CHECK_EQUAL(a.nodes(false)[3], 0.5);
  BOOST_CHECK_EQUAL(b.nodes(false)[3], 0.25);
  BOOST_CHECK_EQUAL(cache.nLines(), size_t{2});
  // A copy of the handle is the same family
  const NodeFamily copy = quadratic;
  BOOST_CHECK_EQUAL(cache.getLine({copy, 7}).nodes(true).data(), b.nodes(true).data());
  // Equal built-in families in different handles share their lines
  const NodeLine equi = cache.getLine({EquidistantNodes(), 7});
  BOOST_CHECK_EQUAL(cache.getLine({EquidistantNodes(), 7}).nodes(true).data(),
                    equi.nodes(true).data());
}

BOOST_AUTO_TEST_CASE(Thresholds_Change_After_The_Family_Is_Gone) {
  // Re-classifying the lines asks their families for a suggestion: the caller's objects are gone,
  // the keys of the cache keep the families alive (run with AddressSanitizer)
  NodeCache cache;
  (void)cache.getLine({PowerNodes(2.0), 7});
  (void)cache.getLine({PowerNodes(3.0), 200});
  (void)cache.getLine({PowerNodes(4.0, nullptr, 500), 300});  // suggests 500 stored nodes
  BOOST_CHECK_EQUAL(cache.nRetainedLines(), size_t{3});
  cache.setKeepThreshold(100);  // 9 stored nodes and, by its family's suggestion, 302
  BOOST_CHECK_EQUAL(cache.nRetainedLines(), size_t{2});
  cache.setReleaseThreshold(200);  // only 9
  BOOST_CHECK_EQUAL(cache.nRetainedLines(), size_t{1});
}

BOOST_AUTO_TEST_CASE(Lines_Keep_Their_Family_Alive) {
  const auto token = std::make_shared<int>();
  NodeCache cache;
  {
    std::optional<NodeFamily> family = PowerNodes(2.0, token);
    const NodeLineKey key{*family, 7};
    std::optional<NodeLine> line = cache.getLine(key);
    family.reset();
    BOOST_CHECK_GT(token.use_count(), 1);
    // The retained line is found by an equal key and can generate further lines of its family
    BOOST_CHECK_EQUAL(cache.getLine(line->key()).nodes(true).data(), line->nodes(true).data());
    BOOST_CHECK_EQUAL(cache.getLine({line->key().nodeFamily, 15}).nodes(false)[7], 0.25);
  }
  BOOST_CHECK_GT(token.use_count(), 1);  // retained by the cache
  cache.clear();
  BOOST_CHECK_EQUAL(token.use_count(), 1);  // released with the lines
}

BOOST_AUTO_TEST_CASE(Grids_And_Kept_Weights_Keep_Their_Family_Alive) {
  const auto token = std::make_shared<int>();
  NodeCache cache;
  {
    std::optional<CompleteSGGenInstr> genInstr(std::in_place, 3, 2);
    genInstr->setNodeFamily(PowerNodes(1.0, token));
    genInstr->setLvl2GPCntFunc(doublingLvl2GPCntFunction);
    const SparseGrid grid(*genInstr, cache);
    genInstr.reset();
    cache.clear();
    const SourceFunc f([](const sgpp::base::DataVector& x) { return x[0] * x[1]; });
    for (const bool keep : {false, true, true}) {
      BOOST_CHECK_CLOSE_FRACTION(quadrature(f, grid, {.useCrossCallOperatorDataCache = keep}), 0.25,
                                 1e-13);
    }
    BOOST_CHECK_GT(token.use_count(), 1);
  }
  cache.clear();
  BOOST_CHECK_EQUAL(token.use_count(), 1);
}

BOOST_AUTO_TEST_CASE(Node_Sets_Keep_Their_Family_Alive) {
  std::optional<NodeFamily> family = PowerNodes(2.0);
  NodeCache cache;
  const NodeSet set(*family, 7, true, cache);
  family.reset();
  BOOST_CHECK_EQUAL(set.nodes()[4], 0.25);  // generated after the caller's handle is gone
}

BOOST_AUTO_TEST_SUITE_END()
