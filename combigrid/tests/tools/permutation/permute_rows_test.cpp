// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file permute_rows_test.cpp
 * @brief Boost.Test cases for @c tools::permuteRows: several arrays of different row widths and
 * element types reordered in one walk against a gathered copy (identity, one cycle, random
 * permutations, empty input).
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/unit_test.hpp>

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <random>
#include <sgpp/combigrid/tools/permutation/permute_rows.hpp>
#include <span>
#include <vector>

using sgpp::combigrid::tools::permuteRows;

namespace {

/// Row i of the result is row order[i] of @p rows (@p width entries per row).
template <typename T>
std::vector<T> gathered(const std::vector<T>& rows, const std::vector<size_t>& order,
                        const size_t width) {
  std::vector<T> result;
  for (const size_t from : order) {
    result.insert(result.end(), rows.begin() + from * width, rows.begin() + (from + 1) * width);
  }
  return result;
}

/// Permutes three arrays (width 3 of unsigned, width 1 of double and of uint8_t) in one walk.
void checkPermutation(const std::vector<size_t>& order) {
  const size_t n = order.size();
  std::vector<unsigned> wide(3 * n);
  std::iota(wide.begin(), wide.end(), 0U);
  std::vector<double> narrow(n);
  std::iota(narrow.begin(), narrow.end(), 0.5);
  std::vector<uint8_t> flags(n);
  for (size_t i = 0; i < n; i++) flags[i] = static_cast<uint8_t>(i % 7);

  const std::vector<unsigned> expectedWide = gathered(wide, order, 3);
  const std::vector<double> expectedNarrow = gathered(narrow, order, 1);
  const std::vector<uint8_t> expectedFlags = gathered(flags, order, 1);

  std::vector<uint8_t> visited;
  permuteRows(std::span<const size_t>(order), visited, std::span(wide), std::span(narrow),
              std::span(flags));
  BOOST_CHECK(wide == expectedWide);
  BOOST_CHECK(narrow == expectedNarrow);
  BOOST_CHECK(flags == expectedFlags);
}

}  // namespace

BOOST_AUTO_TEST_SUITE(tools_permute_rows)

BOOST_AUTO_TEST_CASE(identity_and_one_cycle) {
  checkPermutation({0, 1, 2, 3});
  checkPermutation({1, 2, 3, 0});
  checkPermutation({3, 0, 1, 2});
  checkPermutation({0});
}

BOOST_AUTO_TEST_CASE(random_permutations) {
  std::mt19937 rng(126);
  for (const size_t n : {2, 5, 64, 1000}) {
    std::vector<size_t> order(n);
    std::iota(order.begin(), order.end(), size_t{0});
    std::ranges::shuffle(order, rng);
    BOOST_TEST_CONTEXT("n = " << n) { checkPermutation(order); }
  }
}

BOOST_AUTO_TEST_CASE(single_array_and_empty) {
  std::vector<int> values{10, 11, 12};
  std::vector<uint8_t> visited;
  const std::vector<size_t> order{2, 0, 1};
  permuteRows(std::span<const size_t>(order), visited, std::span(values));
  BOOST_CHECK((values == std::vector<int>{12, 10, 11}));

  std::vector<int> none;
  permuteRows(std::span<const size_t>(), visited, std::span(none));
  BOOST_CHECK(none.empty());
}

BOOST_AUTO_TEST_SUITE_END()
