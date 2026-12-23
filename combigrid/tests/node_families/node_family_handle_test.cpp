// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file node_family_handle_test.cpp
 * @brief Boost.Test cases for @c NodeFamily as a value (equality) and the quadrature rules and
 * interpolation methods they return (one shared object per family, for all node sets).
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/unit_test.hpp>

#include <cmath>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/node_families/clenshaw_curtis_nodes.hpp>
#include <sgpp/combigrid/node_families/equidistant_nodes.hpp>
#include <sgpp/combigrid/node_families/first_type_chebyshev_nodes.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/node_families/node_family_base.hpp>
#include <sgpp/combigrid/node_families/second_type_chebyshev_nodes.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/default_methods/barycentric_formula.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/default_methods/first_type_chebyshev_barycentric_formula.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/default_methods/second_type_chebyshev_barycentric_formula.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/interpolation_method.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/default_rules/equidistant_quadrature_rule.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/default_rules/first_type_chebyshev_quadrature_rule.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/default_rules/second_type_chebyshev_quadrature_rule.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <type_traits>
#include <typeinfo>
#include <vector>

using namespace sgpp::combigrid;

namespace {

/// A family with a parameter, derived from a built-in one: the nodes ((i + 1) / (n + 1))^p.
class PowerNodes : public EquidistantNodes {
 public:
  explicit PowerNodes(const double p) : p_(p) {}
  using EquidistantNodes::genNodesWithoutBoundary;
  void genNodesWithoutBoundary(const GPCntType nNodes, const std::span<double> out) const override {
    for (GPCntType i = 0; i < nNodes; i++) out[i] = std::pow((i + 1.0) / (nNodes + 1.0), p_);
  }
  double p() const { return p_; }

 private:
  double p_;
};

/// @c PowerNodes that are equal if their parameters are.
class ComparablePowerNodes : public PowerNodes {
 public:
  using PowerNodes::PowerNodes;
  bool operator==(const NodeFamilyBase& other) const override {
    const auto* const o = dynamic_cast<const ComparablePowerNodes*>(&other);
    return o != nullptr && o->p() == p();
  }
};

void checkUnequal(const NodeFamily& a, const NodeFamily& b) {
  BOOST_CHECK(!(a == b));
  BOOST_CHECK(!(b == a));
}

}  // namespace

BOOST_AUTO_TEST_SUITE(NodeFamily_handle)

BOOST_AUTO_TEST_CASE(built_in_families_are_equal_by_class) {
  const NodeFamily equi = EquidistantNodes();
  const NodeFamily cheb1 = FirstTypeChebyshevNodes();
  const NodeFamily cc = ClenshawCurtisNodes();
  const NodeFamily copy = cc;
  BOOST_CHECK(copy == cc);
  BOOST_CHECK_EQUAL(&*copy, &*cc);  // copies share the object
  BOOST_CHECK(equi == EquidistantNodes());
  BOOST_CHECK(cheb1 == FirstTypeChebyshevNodes());
  // Clenshaw-Curtis nodes are the Chebyshev nodes of the second kind
  BOOST_CHECK(cc == SecondTypeChebyshevNodes());
  checkUnequal(equi, cheb1);
  checkUnequal(equi, cc);
  checkUnequal(cheb1, cc);
}

BOOST_AUTO_TEST_CASE(classes_derived_from_a_built_in_family_are_compared_as_objects) {
  // Unless they define a comparison: they may have other nodes than the built-in family
  const NodeFamily quadratic = PowerNodes(2.0);
  const NodeFamily copy = quadratic;
  BOOST_CHECK(copy == quadratic);
  checkUnequal(quadratic, PowerNodes(3.0));
  checkUnequal(quadratic, PowerNodes(2.0));  // the same value in two handles: two families
  checkUnequal(quadratic, EquidistantNodes());
}

BOOST_AUTO_TEST_CASE(custom_equality) {
  const NodeFamily quadratic = ComparablePowerNodes(2.0);
  BOOST_CHECK(quadratic == ComparablePowerNodes(2.0));
  checkUnequal(quadratic, ComparablePowerNodes(3.0));
  checkUnequal(quadratic, PowerNodes(2.0));
  checkUnequal(quadratic, EquidistantNodes());
}

BOOST_AUTO_TEST_CASE(comparison_through_base_references) {
  const EquidistantNodes equi, otherEqui;
  const ComparablePowerNodes quadratic(2.0), otherQuadratic(2.0), cubic(3.0);
  const PowerNodes withoutComparison(2.0), another(2.0);
  const auto equal = [](const NodeFamilyBase& a, const NodeFamilyBase& b) {
    BOOST_CHECK_EQUAL(a == b, b == a);
    return a == b;
  };
  BOOST_CHECK(equal(equi, otherEqui));
  BOOST_CHECK(equal(quadratic, otherQuadratic));
  BOOST_CHECK(equal(withoutComparison, withoutComparison));
  BOOST_CHECK(!equal(quadratic, cubic));
  BOOST_CHECK(!equal(quadratic, equi));
  BOOST_CHECK(!equal(withoutComparison, another));
  BOOST_CHECK(!equal(withoutComparison, equi));
}

BOOST_AUTO_TEST_CASE(a_family_has_to_define_its_comparison) {
  // Everything but the comparison
  class Incomplete : public NodeFamilyBase {
   public:
    void genNodesWithoutBoundary(GPCntType, std::span<double>) const override {}
    void genDeltaNodesWithoutBoundary(GPCntType, GPCntType, std::span<double>) const override {}
    QuadRule getQuadRule() const override { return EquidistantNodes().getQuadRule(); }
    bool isNested(Lvl2GPCntFunc) const override { return false; }
    NodeIdxLvlMapFunc getNodeIdxMapBetweenLvls(Lvl2GPCntFunc) const override { return {}; }
    NodeIdxLvlMapFunc getNodeIdxMapFromDeltaTGLvlToRegularLvl(Lvl2GPCntFunc) const override {
      return {};
    }
  };
  class Complete : public Incomplete {
   public:
    bool operator==(const NodeFamilyBase& other) const override { return this == &other; }
  };
  static_assert(std::is_abstract_v<Incomplete>);
  static_assert(!std::is_abstract_v<Complete>);
  const NodeFamily family = Complete();
  BOOST_CHECK(family == NodeFamily(family));
  checkUnequal(family, Complete());
}

BOOST_AUTO_TEST_CASE(core_attributes_compare_families_and_grids_compare_nodes) {
  const auto gridOf = [](const NodeFamily& family) {
    CompleteSGGenInstr genInstr(2, 2);
    genInstr.setNodeFamily(family);
    return SparseGrid(genInstr);
  };
  const auto check = [&](const NodeFamily& a, const NodeFamily& b, const bool sameFamily,
                         const bool sameNodes) {
    const SparseGrid gridA = gridOf(a), gridB = gridOf(b);
    BOOST_CHECK_EQUAL(gridA.getCoreAttributes() == gridB.getCoreAttributes(), sameFamily);
    BOOST_CHECK_EQUAL(gridA == gridB, sameNodes);
  };
  const NodeFamily quadratic = PowerNodes(2.0);
  check(ClenshawCurtisNodes(), SecondTypeChebyshevNodes(), true, true);
  check(ClenshawCurtisNodes(), EquidistantNodes(), false, false);
  check(quadratic, quadratic, true, true);
  check(quadratic, PowerNodes(2.0), false, true);  // two families with the same nodes
  check(quadratic, PowerNodes(3.0), false, false);
  check(ComparablePowerNodes(2.0), ComparablePowerNodes(2.0), true, true);
}

BOOST_AUTO_TEST_CASE(rule_and_method_per_family) {
  using namespace global_interpolation;  // NOLINT(build/namespaces)
  using namespace quadrature_rules;      // NOLINT(build/namespaces)
  const NodeFamily equi = EquidistantNodes();
  const NodeFamily cheb1 = FirstTypeChebyshevNodes();
  const NodeFamily cc = ClenshawCurtisNodes();

  // Copies of one shared object per family (no allocation per call)
  for (const NodeFamily& family : {equi, cheb1, cc}) {
    BOOST_CHECK(family->getQuadRule() == family->getQuadRule());
    BOOST_CHECK(family->getInterpolationMethod() == family->getInterpolationMethod());
  }

  // The rule of each family and the method of each Chebyshev family are their own classes; the
  // equidistant nodes use the default method (the generic barycentric formula)
  BOOST_CHECK(typeid(*equi->getQuadRule()) == typeid(EquidistantQuadRule));
  BOOST_CHECK(typeid(*cheb1->getQuadRule()) == typeid(FirstTypeChebyshevQuadRule));
  BOOST_CHECK(typeid(*cc->getQuadRule()) == typeid(SecondTypeChebyshevQuadRule));
  BOOST_CHECK(typeid(*equi->getInterpolationMethod()) == typeid(BarycentricFormula));
  BOOST_CHECK(typeid(*cheb1->getInterpolationMethod()) ==
              typeid(FirstTypeChebyshevBarycentricFormula));
  BOOST_CHECK(typeid(*cc->getInterpolationMethod()) ==
              typeid(SecondTypeChebyshevBarycentricFormula));
}

BOOST_AUTO_TEST_CASE(concurrent_getters_return_the_same_objects) {
  const int nThreads = 8;
  std::vector<InterpolationMethod> methods(nThreads, EquidistantNodes().getInterpolationMethod());
  std::vector<QuadRule> rules(nThreads, EquidistantNodes().getQuadRule());

#pragma omp parallel for num_threads(nThreads)
  for (int t = 0; t < nThreads; t++) {
    methods[t] = FirstTypeChebyshevNodes().getInterpolationMethod();
    rules[t] = FirstTypeChebyshevNodes().getQuadRule();
  }

  for (int t = 0; t < nThreads; t++) {
    BOOST_CHECK(methods[t] == FirstTypeChebyshevNodes().getInterpolationMethod());
    BOOST_CHECK(rules[t] == FirstTypeChebyshevNodes().getQuadRule());
  }
}

BOOST_AUTO_TEST_SUITE_END()
