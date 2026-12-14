// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file mi_record_map_test.cpp
 * @brief Boost.Test cases for @c misc::dim_adapt_ref::MIRecordMap: insert, overwrite, lookup by
 * (context, index) and by dense multi-index, the same records from another numbering of the same
 * multi-indices, other dimensionalities, clear; records of several values.
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/unit_test.hpp>

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_context.hpp>
#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/mi_record_map.hpp>
#include <sgpp/combigrid/miscellaneous/sparse_grid_nodes/sparse_grid_node_handler.hpp>
#include <sgpp/combigrid/multiindices/ct_coeff_mi_closure.hpp>
#include <sgpp/combigrid/node_storage/node_storage_getter.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <vector>

using sgpp::combigrid::CTCoeffMIClosure;
using sgpp::combigrid::DimAdaptRefContext;
using sgpp::combigrid::LvlMIView;
using sgpp::combigrid::LvlType;
using sgpp::combigrid::SGCoreAttributes;
using sgpp::combigrid::misc::SGNodeHandler;
using sgpp::combigrid::misc::dim_adapt_ref::MIRecordMap;

namespace {

using MI = std::vector<LvlType>;

LvlMIView viewOf(const MI& mi) { return LvlMIView(mi.data(), mi.size()); }

/// The box {0, ..., 2} x {0, 1} x {0, ..., 3} x {0, 1} in lexicographic order (dimension 0 most
/// significant): downwards closed in every prefix.
std::vector<MI> boxOrder() {
  std::vector<MI> order;
  for (LvlType a = 0; a <= 2; a++)
    for (LvlType b = 0; b <= 1; b++)
      for (LvlType c = 0; c <= 3; c++)
        for (LvlType d = 0; d <= 1; d++) order.push_back({a, b, c, d});
  return order;
}

/// A context over @p closure (no nodes: the record map uses only the multi-indices).
struct ContextOf {
  explicit ContextOf(const CTCoeffMIClosure& closure)
      : attributes(closure.nDim()),
        nodes(sgpp::combigrid::getGlobalNodeStorage(), /*deltaNodes=*/false),
        active(closure.size(), 0),
        nGP(closure.size(), 1),
        context{attributes, closure, nodes, active, nGP} {}
  SGCoreAttributes attributes;
  SGNodeHandler nodes;
  std::vector<uint8_t> active;
  std::vector<size_t> nGP;
  DimAdaptRefContext context;
};

}  // namespace

BOOST_AUTO_TEST_SUITE(dim_adapt_ref_mi_record_map)

BOOST_AUTO_TEST_CASE(record_map) {
  const size_t nDim = 4;
  const std::vector<MI> order = boxOrder();
  CTCoeffMIClosure closure(nDim);
  for (const MI& mi : order) closure.insert(viewOf(mi));
  const ContextOf set(closure);

  MIRecordMap<double> map;
  BOOST_CHECK(map.find(set.context, 0) == nullptr);
  for (size_t idx = 0; idx < closure.size(); idx += 2)
    map.insert(set.context, idx, 1.5 * static_cast<double>(idx));
  BOOST_CHECK_EQUAL(map.size(), (closure.size() + 1) / 2);
  for (size_t idx = 0; idx < closure.size(); idx++) {
    const double* record = map.find(set.context, idx);
    BOOST_CHECK_EQUAL(record != nullptr, idx % 2 == 0);
    if (record != nullptr) BOOST_CHECK_EQUAL(*record, 1.5 * static_cast<double>(idx));
    BOOST_CHECK_EQUAL(map.find(closure.getMI(idx)), record);
  }
  // The same multi-indices in another closure (other numbering) find the same records
  std::vector<MI> sorted = order;
  std::ranges::sort(sorted, [](const MI& a, const MI& b) {  // colexicographic: admissible too
    return std::ranges::lexicographical_compare(a.rbegin(), a.rend(), b.rbegin(), b.rend());
  });
  CTCoeffMIClosure reordered(nDim);
  for (const MI& mi : sorted) reordered.insert(viewOf(mi));
  const ContextOf other(reordered);
  for (size_t idx = 0; idx < reordered.size(); idx++) {
    BOOST_CHECK_EQUAL(map.find(other.context, idx), map.find(reordered.getMI(idx)));
  }
  // Overwrite; multi-indices of another dimensionality are absent
  map.insert(set.context, 0, -1.0);
  BOOST_CHECK_EQUAL(*map.find(set.context, 0), -1.0);
  BOOST_CHECK_EQUAL(map.size(), (closure.size() + 1) / 2);
  BOOST_CHECK(map.find(viewOf(MI{0, 0})) == nullptr);
  BOOST_CHECK_GT(map.memoryBytes(), 0U);
  map.clear();
  BOOST_CHECK_EQUAL(map.size(), 0U);
  BOOST_CHECK(map.find(set.context, 0) == nullptr);
  // After clear another dimensionality may be used
  map.insert(viewOf(MI{1, 2}), 3.0);
  BOOST_CHECK_EQUAL(*map.find(viewOf(MI{1, 2})), 3.0);
}

BOOST_AUTO_TEST_CASE(record_map_with_several_values_per_record) {
  const std::vector<MI> order = boxOrder();
  CTCoeffMIClosure closure(4);
  for (const MI& mi : order) closure.insert(viewOf(mi));
  const ContextOf set(closure);

  const size_t width = 3;
  MIRecordMap<double> map(width);
  BOOST_CHECK_EQUAL(map.recordWidth(), width);
  for (size_t idx = 0; idx < closure.size(); idx += 3) {
    const std::vector<double> record{1.0 * idx, 2.0 * idx, -3.0 * idx};
    const double* stored = map.insert(set.context, idx, std::span<const double>(record));
    BOOST_CHECK(std::ranges::equal(std::span(stored, width), record));
  }
  BOOST_CHECK_EQUAL(map.size(), (closure.size() + 2) / 3);
  for (size_t idx = 0; idx < closure.size(); idx++) {
    const double* record = map.find(set.context, idx);
    BOOST_CHECK_EQUAL(record != nullptr, idx % 3 == 0);
    if (record == nullptr) continue;
    BOOST_CHECK_EQUAL(record[0], 1.0 * idx);
    BOOST_CHECK_EQUAL(record[1], 2.0 * idx);
    BOOST_CHECK_EQUAL(record[2], -3.0 * idx);
    BOOST_CHECK_EQUAL(map.find(closure.getMI(idx)), record);
  }
  // Overwrite keeps the size; the memory covers width values per record
  const std::vector<double> other{7.0, 8.0, 9.0};
  map.insert(set.context, 3, std::span<const double>(other));
  BOOST_CHECK(std::ranges::equal(std::span(map.find(set.context, 3), width), other));
  BOOST_CHECK_EQUAL(map.size(), (closure.size() + 2) / 3);
  BOOST_CHECK_GE(map.memoryBytes(), map.size() * width * sizeof(double));
  map.clear();
  BOOST_CHECK_EQUAL(map.size(), 0U);
  BOOST_CHECK_EQUAL(map.recordWidth(), width);
}

BOOST_AUTO_TEST_SUITE_END()
