// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file multiindex_test.cpp
 * @brief Boost.Test cases for the helpers of the multi-index container @c MI.
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/unit_test.hpp>
#include <cstddef>
#include <sgpp/combigrid/type_defs.hpp>
#include <stdexcept>
#include <vector>

using sgpp::combigrid::GPMI;

BOOST_AUTO_TEST_SUITE(MI_helpers)

BOOST_AUTO_TEST_CASE(Linear_Index_Handwritten) {
  // First dimension fastest: i0 + 3 (i1 + 5 i2)
  const GPMI extents{3, 5, 2};
  BOOST_CHECK_EQUAL((GPMI{0, 0, 0}.toLinearIndex(extents)), 0u);
  BOOST_CHECK_EQUAL((GPMI{2, 0, 0}.toLinearIndex(extents)), 2u);
  BOOST_CHECK_EQUAL((GPMI{2, 1, 0}.toLinearIndex(extents)), 5u);
  BOOST_CHECK_EQUAL((GPMI{0, 0, 1}.toLinearIndex(extents)), 15u);
  BOOST_CHECK_EQUAL((GPMI{2, 4, 1}.toLinearIndex(extents)), 29u);
  BOOST_CHECK_EQUAL((GPMI{7}.toLinearIndex(GPMI{9})), 7u);
  BOOST_CHECK_EQUAL(GPMI().toLinearIndex(GPMI()), 0u);
}

BOOST_AUTO_TEST_CASE(Linear_Index_Enumerates_The_Index_Space) {
  const std::vector<GPMI> extentsOfCases{{3, 3},    {3, 5},    {5, 3},
                                         {1, 4, 1}, {2, 3, 4}, {4, 1, 3, 2}};
  for (const GPMI& extents : extentsOfCases) {
    GPMI mi(extents.nDim());
    for (size_t idx = 0; idx < extents.productofElems<size_t>(); idx++) {
      BOOST_CHECK_EQUAL(mi.toLinearIndex(extents), idx);
      for (size_t dim = 0; dim < mi.nDim() && ++mi[dim] == extents[dim]; dim++) mi[dim] = 0;
    }
  }
}

BOOST_AUTO_TEST_CASE(Linear_Index_Beyond_32_Bits) {
  // 2^20 x 2^20 points: the products must not be computed in the element type
  const GPMI extents{1u << 20, 1u << 20};
  BOOST_CHECK_EQUAL((GPMI{5, (1u << 20) - 1}.toLinearIndex(extents)),
                    ((size_t{1} << 20) - 1) * (size_t{1} << 20) + 5);
}

BOOST_AUTO_TEST_CASE(Linear_Index_Checks_The_Number_Of_Extents) {
  BOOST_CHECK_THROW((GPMI{1, 2}.toLinearIndex(GPMI{3, 4, 5})), std::logic_error);
  BOOST_CHECK_THROW((GPMI{1, 2}.toLinearIndex(GPMI{3})), std::logic_error);
}

BOOST_AUTO_TEST_SUITE_END()
