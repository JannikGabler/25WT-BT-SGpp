// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file sparse_grid_generation_instruction_equality_test.cpp
 * @brief Boost.Test cases for @c SGGenInstr::operator== (pure virtual): equal class, core
 * attributes and multi-index recipe (@c CompleteSGGenInstr: maximum level, @c MIVecSGGenInstr: the
 * downwards closure of the referenced multi-index vector), comparisons through base-class
 * references, and that an
 * instruction class without its own equality stays abstract.
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/tools/context.hpp>
#include <boost/test/unit_test.hpp>

#include <memory>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <sgpp/combigrid/multiindices/mi_downwards_closure.hpp>
#include <sgpp/combigrid/multiindices/multiindex_vector.hpp>
#include <sgpp/combigrid/node_families/getter/clenshaw_curtis_nodes_getter.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/multiindex_vector_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <type_traits>
#include <utility>
#include <vector>

using namespace sgpp::combigrid;

namespace {

/// An instruction class that implements the generation but not @c operator==.
class InstrWithoutEquality : public SGGenInstr {
 public:
  InstrWithoutEquality() : SGGenInstr(1) {}
  CTCoeffMIClosure genCTCoeffMIClosure() const override { return CTCoeffMIClosure(1); }
};

/// A further subclass of a concrete instruction (inherits its operator==).
class DerivedCompleteSGGenInstr : public CompleteSGGenInstr {
 public:
  using CompleteSGGenInstr::CompleteSGGenInstr;
};

/// Equality through the base class, in both directions.
bool equal(const SGGenInstr& a, const SGGenInstr& b) {
  const bool result = (a == b);
  BOOST_CHECK_EQUAL(result, b == a);
  BOOST_CHECK_EQUAL(result, !(a != b));
  return result;
}

}  // namespace

BOOST_AUTO_TEST_SUITE(SGGenInstr_equality)

// Without operator== an instruction class cannot be instantiated: equality never falls back to
// comparing the core attributes only.
BOOST_AUTO_TEST_CASE(Instruction_Without_Equality_Is_Abstract) {
  static_assert(std::is_abstract_v<InstrWithoutEquality>);
  static_assert(!std::is_abstract_v<CompleteSGGenInstr>);
  static_assert(!std::is_abstract_v<MIVecSGGenInstr>);
}

BOOST_AUTO_TEST_CASE(Complete_SG_Gen_Instr) {
  CompleteSGGenInstr a(4, 3);
  CompleteSGGenInstr b(4, 3);
  BOOST_CHECK(equal(a, b));

  b.setMaxLvl(5);
  BOOST_CHECK(!equal(a, b));
  // Equal core attributes alone do not make two instructions equal
  BOOST_CHECK(static_cast<const SGCoreAttributes&>(a) == static_cast<const SGCoreAttributes&>(b));

  b.setMaxLvl(4);
  b.setBoundaryLevelOffset(1);
  BOOST_CHECK(!equal(a, b));
  a.setBoundaryLevelOffset(1);
  BOOST_CHECK(equal(a, b));

  BOOST_CHECK(!equal(CompleteSGGenInstr(4, 2), CompleteSGGenInstr(4, 3)));
  BOOST_CHECK(equal(CompleteSGGenInstr(0, 0), CompleteSGGenInstr(0, 0)));
}

// Equal iff the downwards closures of the inputs are equal (= the same grid is generated).
BOOST_AUTO_TEST_CASE(MIVec_SG_Gen_Instr) {
  const LvlMIVec mis{{2, 0}, {1, 1}};
  const std::vector<LvlMIVec> sameClosure{
      LvlMIVec{{2, 0}, {1, 1}},                           // same content
      LvlMIVec{{1, 1}, {2, 0}},                           // other order
      LvlMIVec{{2, 0}, {1, 1}, {2, 0}},                   // duplicate
      LvlMIVec{{0, 1}, {2, 0}, {1, 1}, {0, 0}},           // dominated multi-indices
      LvlMIVec{{0, 0}, {1, 0}, {2, 0}, {0, 1}, {1, 1}}};  // the closure itself
  const std::vector<LvlMIVec> otherClosure{LvlMIVec{{2, 0}, {1, 2}}, LvlMIVec{{2, 0}},
                                           LvlMIVec{{3, 0}, {1, 1}}, LvlMIVec(2, 0)};

  const MIVecSGGenInstr a(mis);
  BOOST_CHECK(equal(a, MIVecSGGenInstr(mis)));
  const SparseGrid reference(a);
  for (size_t i = 0; i < sameClosure.size(); i++) {
    BOOST_TEST_CONTEXT("same closure " << i) {
      const MIVecSGGenInstr b(sameClosure[i]);
      BOOST_CHECK(equal(a, b));
      BOOST_CHECK(SparseGrid(b) == reference);
    }
  }
  for (size_t i = 0; i < otherClosure.size(); i++) {
    BOOST_TEST_CONTEXT("other closure " << i) {
      BOOST_CHECK(!equal(a, MIVecSGGenInstr(otherClosure[i])));
    }
  }
  BOOST_CHECK(!equal(a, MIVecSGGenInstr(LvlMIVec{{2, 0, 0}, {1, 1, 0}})));
  BOOST_CHECK(equal(MIVecSGGenInstr(LvlMIVec(2, 0)), MIVecSGGenInstr(LvlMIVec(2, 0))));

  MIVecSGGenInstr b(sameClosure[1]);
  b.setNodeFamily(getClenshawCurtisNodes());
  BOOST_CHECK(!equal(a, b));
}

// An instruction from a downwards closure equals the one from any set with that closure (in any
// order); the instruction owns its set: it does not depend on its input after the construction.
BOOST_AUTO_TEST_CASE(MIVec_SG_Gen_Instr_From_Closure) {
  const LvlMIVec mis{{2, 0}, {1, 1}};
  const MIVecSGGenInstr a(mis);
  const SparseGrid reference(a);
  // The closure in another order than the input's closure, without and with a built index
  const LvlMIVec closed{{1, 1}, {0, 0}, {2, 0}, {0, 1}, {1, 0}};
  const MIVecSGGenInstr fromClosed(MIDownwardsClosure(closed, /*assumeDownwardsClosed=*/true));
  const MIVecSGGenInstr fromClosing(MIDownwardsClosure(LvlMIVec{{1, 1}, {2, 0}}));
  for (const MIVecSGGenInstr* const b : {&fromClosed, &fromClosing}) {
    BOOST_CHECK(equal(a, *b));
    BOOST_CHECK(SparseGrid(*b) == reference);
    BOOST_CHECK(b->genCTCoeffMIClosure().size() == 5U);
  }
  BOOST_CHECK(!equal(a, MIVecSGGenInstr(MIDownwardsClosure(LvlMIVec{{2, 0}}))));

  // Built from a temporary: the instruction keeps its own copy of the closure
  std::unique_ptr<MIVecSGGenInstr> fromTemporary;
  {
    LvlMIVec input{{1, 1}, {2, 0}};
    fromTemporary = std::make_unique<MIVecSGGenInstr>(input);
    input = LvlMIVec{{5, 5}};
  }
  BOOST_CHECK(equal(a, *fromTemporary));
  BOOST_CHECK(SparseGrid(*fromTemporary) == reference);
}

// Instructions of different classes are unequal, also with equal core attributes and the same grid.
BOOST_AUTO_TEST_CASE(Different_Classes) {
  const CompleteSGGenInstr complete(1, 2);
  const LvlMIVec mis{{1, 0}, {0, 1}};
  const MIVecSGGenInstr miVec(mis);
  BOOST_CHECK(static_cast<const SGCoreAttributes&>(complete) ==
              static_cast<const SGCoreAttributes&>(miVec));
  BOOST_CHECK(!equal(complete, miVec));
}

// The exact dynamic types are compared: an object of a further subclass is unequal to one of its
// base class in both directions, and equal to an equal object of its own class.
BOOST_AUTO_TEST_CASE(Further_Subclass_Is_Symmetric) {
  const CompleteSGGenInstr complete(3, 2);
  const DerivedCompleteSGGenInstr derived(3, 2);
  BOOST_CHECK(!equal(complete, derived));
  BOOST_CHECK(equal(derived, DerivedCompleteSGGenInstr(3, 2)));
  BOOST_CHECK(!equal(derived, DerivedCompleteSGGenInstr(4, 2)));
}

BOOST_AUTO_TEST_SUITE_END()
