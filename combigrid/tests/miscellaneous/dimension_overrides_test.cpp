// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file dimension_overrides_test.cpp
 * @brief Boost.Test cases for @c DimOverrides: no values, one value for all dimensions, a list with
 * one entry per dimension; the values with defaults and lists that do not fit.
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/unit_test.hpp>

#include <cstddef>
#include <optional>
#include <sgpp/combigrid/miscellaneous/dimension_overrides/dimension_overrides.hpp>
#include <sgpp/combigrid/node_families/clenshaw_curtis_nodes.hpp>
#include <sgpp/combigrid/node_families/equidistant_nodes.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/quadrature_rule.hpp>
#include <stdexcept>
#include <string>
#include <vector>

using namespace sgpp::combigrid;

namespace {

using Strings = std::vector<std::string>;

const Strings DEFAULTS{"a", "b", "c"};

}  // namespace

BOOST_AUTO_TEST_SUITE(dimension_overrides)

BOOST_AUTO_TEST_CASE(No_Values) {
  for (const DimOverrides<std::string>& none :
       {DimOverrides<std::string>(),
        DimOverrides<std::string>(std::vector<std::optional<std::string>>())}) {
    BOOST_CHECK(none.isEmpty());
    BOOST_CHECK(!none[2]);
    BOOST_CHECK(none.valuesOr(DEFAULTS) == DEFAULTS);
    BOOST_CHECK(none.valuesOr({}).empty());
  }
}

BOOST_AUTO_TEST_CASE(One_Value_For_All_Dimensions) {
  const DimOverrides<std::string> all = "x";  // converts to the type of the values
  BOOST_CHECK(!all.isEmpty());
  BOOST_CHECK_EQUAL(all[0].value(), "x");
  BOOST_CHECK_EQUAL(all[99].value(), "x");
  BOOST_CHECK(all.valuesOr(DEFAULTS) == Strings({"x", "x", "x"}));
  BOOST_CHECK(all.valuesOr({}).empty());
}

BOOST_AUTO_TEST_CASE(One_Entry_Per_Dimension) {
  const DimOverrides<std::string> list = {"x", std::nullopt, "z"};
  BOOST_CHECK(!list.isEmpty());
  BOOST_CHECK(!list[1]);
  BOOST_CHECK(list.valuesOr(DEFAULTS) == Strings({"x", "b", "z"}));

  const DimOverrides<std::string> withoutValues = {std::nullopt, std::nullopt, std::nullopt};
  BOOST_CHECK(withoutValues.isEmpty());
  BOOST_CHECK(withoutValues.valuesOr(DEFAULTS) == DEFAULTS);
}

BOOST_AUTO_TEST_CASE(Lists_That_Do_Not_Fit) {
  const DimOverrides<std::string> list = {"x", std::nullopt};
  BOOST_CHECK_NO_THROW(list.checkNDim(2));
  for (const size_t nDim : {size_t{0}, size_t{1}, size_t{3}}) {
    BOOST_CHECK_THROW(list.checkNDim(nDim), std::invalid_argument);
    BOOST_CHECK_THROW(list.valuesOr(Strings(nDim, "a")), std::invalid_argument);
  }
}

BOOST_AUTO_TEST_CASE(Values_Are_Handles_Of_The_Same_Objects) {
  const QuadRule cc = ClenshawCurtisNodes().getQuadRule(), equi = EquidistantNodes().getQuadRule();
  const std::vector<QuadRule> rules =
      DimOverrides<QuadRule>{cc, std::nullopt, cc}.valuesOr({equi, equi, equi});
  BOOST_CHECK(rules[0] == cc && rules[1] == equi && rules[2] == cc);
}

BOOST_AUTO_TEST_SUITE_END()
