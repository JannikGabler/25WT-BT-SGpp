// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file node_storage_test.cpp
 * @brief Boost.Test cases for @c NodeStorage, @c NodeLine and @c NodeLineKey: lazy generation,
 * node values bitwise equal to the node-family generators (regular and delta lines, boundary and
 * inner views, unit and domain intervals), sharing, retention, @c clear(), the threshold setters,
 * lifetimes, errors (also from the parallel generation) and concurrent use from many threads.
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/tools/context.hpp>
#include <boost/test/unit_test.hpp>

#ifdef _OPENMP
#include <omp.h>
#endif

#include <algorithm>
#include <atomic>
#include <bit>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <memory>
#include <random>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/constants.hpp>
#include <sgpp/combigrid/functions/level_to_grid_point_count_functions/level_to_grid_point_count_functions.hpp>
#include <sgpp/combigrid/node_families/equidistant_nodes.hpp>
#include <sgpp/combigrid/node_families/getter/clenshaw_curtis_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/getter/equidistant_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/getter/first_type_chebyshev_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/node_storage/node_line.hpp>
#include <sgpp/combigrid/node_storage/node_line_key.hpp>
#include <sgpp/combigrid/node_storage/node_line_key_hash.hpp>
#include <sgpp/combigrid/node_storage/node_storage.hpp>
#include <sgpp/combigrid/node_storage/node_storage_getter.hpp>
#include <sgpp/combigrid/tools/data_vector/normalization.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <stdexcept>
#include <string>
#include <thread>
#include <utility>
#include <vector>

using namespace sgpp::combigrid;
using DataVector = sgpp::base::DataVector;

namespace {

/// Equidistant nodes with a configurable suggested keep threshold (S_f).
class SuggestingFamily : public node_families::EquidistantNodes {
 public:
  explicit SuggestingFamily(const size_t suggestion) : suggestion_(suggestion) {}
  size_t getSuggestedNodeStorageKeepThreshold() const override { return suggestion_; }

 private:
  size_t suggestion_;
};

NodeFamily* const EQUI = getEquidistantNodes();
NodeFamily* const CC = getClenshawCurtisNodes();
NodeFamily* const CHEB1 = getFirstTypeChebyshevNodes();
const std::pair<double, double> UNIT = {0.0, 1.0};
const std::pair<double, double> SHIFTED = {-0.5, 1.25};

std::string nameOf(const NodeFamily* family) {
  if (family == EQUI) return "equi";
  if (family == CC) return "cc";
  if (family == CHEB1) return "cheb1";
  return "custom";
}

/// Key of level @p lvl with the doubling growth (delta: the nodes level @p lvl adds).
NodeLineKey keyOf(const NodeFamily* family, const LvlType lvl, const bool delta,
                  const std::pair<double, double>& interval = UNIT) {
  const GPCntType n = doublingLvl2GPCntFunction(lvl);
  const GPCntType m = (delta && lvl > 0) ? doublingLvl2GPCntFunction(lvl - 1) : 0;
  return {family, n, m, interval};
}

/// The nodes of @p key as the node-family generators and tools::mapToDomain produce them.
DataVector referenceNodes(const NodeLineKey& key) {
  DataVector nodes = key.isDeltaLine() ? key.nodeFamily->genDeltaNodesWithBoundary(
                                             key.nInnerNodes, key.nInnerNodesOfCoarserSet)
                                       : key.nodeFamily->genNodesWithBoundary(key.nInnerNodes + 2);
  const double width = key.interval.second - key.interval.first;
  for (double& x : nodes) x = tools::mapToDomain(x, key.interval.first, width);
  return nodes;
}

bool bitwiseEqual(const std::span<const double> a, const std::span<const double> b) {
  return a.size() == b.size() &&
         std::equal(a.begin(), a.end(), b.begin(), [](const double x, const double y) {
           return std::bit_cast<uint64_t>(x) == std::bit_cast<uint64_t>(y);
         });
}

const double* dataOf(const NodeLine& line) { return line.nodes(true).data(); }

/// One key per (family, level 0-20, regular / delta) on @p interval (cheb1: regular only).
std::vector<NodeLineKey> allKeys(const std::pair<double, double>& interval) {
  std::vector<NodeLineKey> keys;
  for (const NodeFamily* family : {EQUI, CC, CHEB1}) {
    for (LvlType lvl = 0; lvl <= 20; lvl++) {
      keys.push_back(keyOf(family, lvl, false, interval));
      if (family != CHEB1) keys.push_back(keyOf(family, lvl, true, interval));
    }
  }
  return keys;
}

void checkAgainstGenerators(const std::vector<NodeLineKey>& keys,
                            const std::vector<NodeLine>& lines) {
  BOOST_REQUIRE_EQUAL(lines.size(), keys.size());
  for (size_t i = 0; i < keys.size(); i++) {
    const NodeLineKey& key = keys[i];
    BOOST_TEST_CONTEXT(nameOf(key.nodeFamily)
                       << ", n = " << key.nInnerNodes << ", m = " << key.nInnerNodesOfCoarserSet
                       << ", interval [" << key.interval.first << ", " << key.interval.second
                       << "]") {
      const DataVector reference = referenceNodes(key);
      BOOST_CHECK(lines[i].key() == key);
      BOOST_CHECK_EQUAL(lines[i].nStoredNodes(), key.nStoredNodes());
      BOOST_CHECK(bitwiseEqual(lines[i].nodes(true), reference));
      BOOST_CHECK(bitwiseEqual(lines[i].nodes(false), std::span<const double>(reference).subspan(
                                                          1, reference.size() - 2)));
    }
  }
}

}  // namespace

/*********
Line keys
*********/

BOOST_AUTO_TEST_SUITE(NodeLineKey_tests)

BOOST_AUTO_TEST_CASE(Equality_Hash_And_Kinds) {
  const NodeLineKey regular{EQUI, 7, 0, UNIT};
  const NodeLineKey delta{EQUI, 7, 3, UNIT};
  const NodeLineKey shifted{EQUI, 7, 0, SHIFTED};
  const NodeLineKey negativeZero{EQUI, 7, 0, {-0.0, 1.0}};

  BOOST_CHECK(regular == NodeLineKey(regular));
  BOOST_CHECK(!(regular == delta));
  BOOST_CHECK(!(regular == shifted));
  BOOST_CHECK(!(regular == negativeZero));  // bitwise
  BOOST_CHECK(!(regular == NodeLineKey{CC, 7, 0, UNIT}));
  BOOST_CHECK_EQUAL(NodeLineKeyHash()(regular), NodeLineKeyHash()(NodeLineKey(regular)));

  BOOST_CHECK(regular.isUnitLine() && !regular.isDeltaLine());
  BOOST_CHECK(delta.isUnitLine() && delta.isDeltaLine());
  BOOST_CHECK(!shifted.isUnitLine() && !negativeZero.isUnitLine());
  BOOST_CHECK(shifted.unitKey() == regular);
  BOOST_CHECK(NodeLineKey{} == (NodeLineKey{nullptr, 0, 0, UNIT}));  // defaults: unit interval

  BOOST_CHECK_EQUAL(regular.nStoredNodes(), size_t{9});
  BOOST_CHECK_EQUAL(delta.nStoredNodes(), size_t{6});
  BOOST_CHECK_THROW((NodeLineKey{EQUI, 3, 7, UNIT}.nStoredNodes()), std::invalid_argument);
}

BOOST_AUTO_TEST_SUITE_END()

/****************
Generated nodes
****************/

BOOST_AUTO_TEST_SUITE(NodeStorage_nodes)

BOOST_AUTO_TEST_CASE(Lazy_Generation) {
  NodeStorage storage;
  BOOST_CHECK_EQUAL(storage.nLines(), size_t{0});
  BOOST_CHECK_EQUAL(storage.getLines({}).size(), size_t{0});
  BOOST_CHECK_EQUAL(storage.nLines(), size_t{0});

  const NodeLine line = storage.getLine(keyOf(CC, 3, false));
  BOOST_CHECK(static_cast<bool>(line));
  BOOST_CHECK(!static_cast<bool>(NodeLine()));
  BOOST_CHECK_EQUAL(storage.nLines(), size_t{1});
  BOOST_CHECK_EQUAL(line.nStoredNodes(), size_t{17});
}

BOOST_AUTO_TEST_CASE(Unit_Lines_Bitwise_Equal_To_The_Generators) {
  // One batch: its large lines (level 20: 2^21 + 1 nodes) are generated in parallel
  NodeStorage storage;
  const std::vector<NodeLineKey> keys = allKeys(UNIT);
  checkAgainstGenerators(keys, storage.getLines(keys));
}

BOOST_AUTO_TEST_CASE(Domain_Lines_Bitwise_Equal_To_The_Mapped_Unit_Lines) {
  NodeStorage storage;
  const std::vector<NodeLineKey> keys = allKeys(SHIFTED);
  const std::vector<NodeLine> lines = storage.getLines(keys);
  checkAgainstGenerators(keys, lines);
  // The batch has also generated the unit lines (released with the batch above K)
  for (size_t i = 0; i < keys.size(); i++) {
    BOOST_CHECK(dataOf(lines[i]) != dataOf(storage.getLine(keys[i].unitKey())));
  }
}

BOOST_AUTO_TEST_CASE(Level_Zero_Delta_Line_Is_The_Regular_Line) {
  NodeStorage storage;
  for (const NodeFamily* family : {EQUI, CC}) {
    const NodeLine regular = storage.getLine(keyOf(family, 0, false));
    const NodeLine delta = storage.getLine(keyOf(family, 0, true));
    BOOST_CHECK_EQUAL(dataOf(regular), dataOf(delta));
    BOOST_CHECK(bitwiseEqual(delta.nodes(false), family->genDeltaNodesWithoutBoundary(1, 0)));
  }
}

BOOST_AUTO_TEST_CASE(Unit_Interval_Key_Returns_The_Unit_Line) {
  NodeStorage storage;
  const NodeLine unit = storage.getLine({CC, 15, 0});
  const NodeLine explicitUnit = storage.getLine({CC, 15, 0, {0.0, 1.0}});
  const NodeLine negativeZero = storage.getLine({CC, 15, 0, {-0.0, 1.0}});
  const NodeLine shifted = storage.getLine({CC, 15, 0, SHIFTED});

  BOOST_CHECK_EQUAL(dataOf(unit), dataOf(explicitUnit));
  BOOST_CHECK(dataOf(unit) != dataOf(shifted));
  // [-0, 1] is a domain line: a copy with the same values (mapToDomain(x, -0, 1) == x)
  BOOST_CHECK(dataOf(unit) != dataOf(negativeZero));
  BOOST_CHECK(bitwiseEqual(unit.nodes(true), negativeZero.nodes(true)));
  BOOST_CHECK_EQUAL(storage.nLines(), size_t{3});
}

BOOST_AUTO_TEST_CASE(Empty_Inner_Part) {
  NodeStorage storage;
  const NodeLine noInner = storage.getLine({EQUI, 0, 0});
  BOOST_CHECK_EQUAL(noInner.nodes(false).size(), size_t{0});
  BOOST_CHECK(bitwiseEqual(noInner.nodes(true), DataVector{0.0, 1.0}));
  // Equal counts: the level adds only the boundary nodes
  const NodeLine sameSet = storage.getLine({CC, 7, 7});
  BOOST_CHECK(bitwiseEqual(sameSet.nodes(true), DataVector{0.0, 1.0}));
}

BOOST_AUTO_TEST_CASE(Duplicate_Keys_Share_One_Line) {
  NodeStorage storage;
  const std::vector<NodeLineKey> keys{keyOf(CC, 15, false), keyOf(EQUI, 4, true),
                                      keyOf(CC, 15, false), keyOf(CC, 15, false, SHIFTED),
                                      keyOf(CC, 15, false, SHIFTED)};
  const std::vector<NodeLine> lines = storage.getLines(keys);
  BOOST_CHECK_EQUAL(dataOf(lines[0]), dataOf(lines[2]));
  BOOST_CHECK_EQUAL(dataOf(lines[3]), dataOf(lines[4]));
  BOOST_CHECK_EQUAL(storage.nLines(), size_t{3});
  checkAgainstGenerators(keys, lines);
}

BOOST_AUTO_TEST_CASE(Batches_Below_And_Above_The_Parallel_Threshold) {
  // A batch below the node threshold (serial) and one just above it (parallel); the nodes do not
  // depend on the number of threads
  const size_t threshold = constants::node_storage::MIN_NODES_FOR_CONCURRENCY;
  const std::vector<NodeLineKey> small{keyOf(CC, 3, false), keyOf(EQUI, 2, true),
                                       keyOf(CC, 5, true, SHIFTED), keyOf(EQUI, 1, false)};
  const std::vector<NodeLineKey> large{keyOf(CC, 11, false), keyOf(EQUI, 11, true),
                                       keyOf(CC, 4, true, SHIFTED)};
  for (const auto& [keys, above] : {std::pair{small, false}, std::pair{large, true}}) {
    size_t nNodes = 0;
    for (const NodeLineKey& key : keys) nNodes += key.nStoredNodes();
    BOOST_CHECK_EQUAL(nNodes >= threshold, above);
  }

  const int maxThreads = omp_get_max_threads();
  for (const int nThreads : {1, 3, maxThreads}) {
    omp_set_num_threads(nThreads);
    for (const std::vector<NodeLineKey>& keys : {small, large}) {
      NodeStorage storage;
      checkAgainstGenerators(keys, storage.getLines(keys));
    }
  }
  omp_set_num_threads(maxThreads);
}

BOOST_AUTO_TEST_CASE(Batch_Inside_A_Parallel_Region) {
  // Every thread of a parallel region queries large lines (generated serially by each batch)
  NodeStorage storage;
  const std::vector<NodeLineKey> keys{keyOf(CC, 16, false), keyOf(EQUI, 16, true),
                                      keyOf(CC, 15, false, SHIFTED)};
  std::atomic<size_t> nMismatches{0};
#pragma omp parallel
  {
    const std::vector<NodeLine> lines = storage.getLines(keys);
    for (size_t i = 0; i < keys.size(); i++) {
      nMismatches += !bitwiseEqual(lines[i].nodes(true), referenceNodes(keys[i]));
    }
  }
  BOOST_CHECK_EQUAL(nMismatches.load(), size_t{0});
}

BOOST_AUTO_TEST_SUITE_END()

/*****************************
Retention, clear(), lifetimes
*****************************/

BOOST_AUTO_TEST_SUITE(NodeStorage_retention)

BOOST_AUTO_TEST_CASE(Default_Thresholds) {
  NodeStorage storage;
  BOOST_CHECK_EQUAL(storage.getKeepThreshold(), constants::node_storage::DEFAULT_KEEP_THRESHOLD);
  BOOST_CHECK_EQUAL(storage.getReleaseThreshold(),
                    constants::node_storage::DEFAULT_RELEASE_THRESHOLD);
  BOOST_CHECK_EQUAL(constants::node_storage::DEFAULT_KEEP_THRESHOLD, size_t{4096});
  BOOST_CHECK_EQUAL(constants::node_storage::DEFAULT_RELEASE_THRESHOLD, size_t{1} << 20);
  for (const NodeFamily* family : {EQUI, CC, CHEB1}) {
    BOOST_CHECK_EQUAL(family->getSuggestedNodeStorageKeepThreshold(), size_t{0});
  }
  // Level 10 (2049 stored nodes) and delta level 11 (2050) are retained, level 11 (4097) not
  (void)storage.getLines(
      std::vector<NodeLineKey>{keyOf(CC, 10, false), keyOf(CC, 11, true), keyOf(CC, 11, false)});
  BOOST_CHECK_EQUAL(storage.nRetainedLines(), size_t{2});
  BOOST_CHECK_EQUAL(storage.nLines(), size_t{2});
}

BOOST_AUTO_TEST_CASE(Boundary_Of_The_Threshold) {
  // Equidistant line with n inner nodes: n + 2 stored nodes
  for (const size_t threshold : {size_t{2}, size_t{9}, size_t{100}}) {
    BOOST_TEST_CONTEXT("Threshold " << threshold) {
      NodeStorage storage(threshold);
      const GPCntType atThreshold = static_cast<GPCntType>(threshold - 2);
      (void)storage.getLine({EQUI, atThreshold, 0});
      (void)storage.getLine({EQUI, atThreshold + 1, 0});
      BOOST_CHECK_EQUAL(storage.nLines(), size_t{1});
      BOOST_CHECK_EQUAL(storage.nRetainedLines(), size_t{1});
      BOOST_CHECK_EQUAL(storage.getLine({EQUI, atThreshold, 0}).nStoredNodes(), threshold);
    }
  }
}

BOOST_AUTO_TEST_CASE(Keep_Suggestion_And_Release_Threshold) {
  // Threshold min{max{K, S_f}, R}; the lines have T and T + 1 stored nodes
  struct Case {
    size_t keep, suggestion, release, expected;
  };
  for (const Case& c : {Case{10, 20, 100, 20}, Case{10, 200, 100, 100}, Case{50, 20, 100, 50},
                        Case{50, 0, 30, 30}, Case{0, 0, 100, 0}}) {
    BOOST_TEST_CONTEXT("K = " << c.keep << ", S = " << c.suggestion << ", R = " << c.release) {
      const SuggestingFamily family(c.suggestion);
      NodeStorage storage(c.keep, c.release);
      // A line has at least 2 stored nodes: for T < 2, both lines are above the threshold
      const size_t atThreshold = std::max<size_t>(c.expected, 2);
      for (const size_t nStored : {atThreshold, atThreshold + 1}) {
        (void)storage.getLine({&family, static_cast<GPCntType>(nStored - 2), 0});
      }
      BOOST_CHECK_EQUAL(storage.nRetainedLines(), c.expected >= 2 ? size_t{1} : size_t{0});
    }
  }
}

BOOST_AUTO_TEST_CASE(Domain_Lines_Are_Never_Retained) {
  NodeStorage storage;
  (void)storage.getLine({EQUI, 3, 0, SHIFTED});
  // The unit line of the phase-1 lookup is retained, the domain line is released
  BOOST_CHECK_EQUAL(storage.nRetainedLines(), size_t{1});
  BOOST_CHECK_EQUAL(storage.nLines(), size_t{1});
  {
    const NodeLine held = storage.getLine({EQUI, 3, 0, SHIFTED});
    BOOST_CHECK_EQUAL(storage.nLines(), size_t{2});
    storage.setKeepThreshold(size_t{1} << 30);
    BOOST_CHECK_EQUAL(storage.nRetainedLines(), size_t{1});
  }
  BOOST_CHECK_EQUAL(storage.nLines(), size_t{1});
}

BOOST_AUTO_TEST_CASE(Clear_Keeps_Lines_In_Use_Valid_And_Findable) {
  NodeStorage storage;
  const NodeLine held = storage.getLine(keyOf(CC, 5, false));
  (void)storage.getLine(keyOf(CC, 6, false));
  BOOST_CHECK_EQUAL(storage.nRetainedLines(), size_t{2});

  storage.clear();
  BOOST_CHECK_EQUAL(storage.nRetainedLines(), size_t{0});
  BOOST_CHECK_EQUAL(storage.nLines(), size_t{1});
  BOOST_CHECK(bitwiseEqual(held.nodes(true), referenceNodes(keyOf(CC, 5, false))));

  // Found again (shared), and retained again since it qualifies
  BOOST_CHECK_EQUAL(dataOf(storage.getLine(keyOf(CC, 5, false))), dataOf(held));
  BOOST_CHECK_EQUAL(storage.nRetainedLines(), size_t{1});
}

BOOST_AUTO_TEST_CASE(Setters_Reclassify) {
  NodeStorage storage;
  const NodeLine held = storage.getLine(keyOf(EQUI, 4, false));  // 33 stored nodes
  (void)storage.getLines(std::vector<NodeLineKey>{keyOf(EQUI, 3, false), keyOf(EQUI, 2, true)});
  BOOST_CHECK_EQUAL(storage.nRetainedLines(), size_t{3});

  storage.setKeepThreshold(20);  // 17 and 6 stored nodes stay retained, 33 not
  BOOST_CHECK_EQUAL(storage.getKeepThreshold(), size_t{20});
  BOOST_CHECK_EQUAL(storage.nRetainedLines(), size_t{2});
  BOOST_CHECK_EQUAL(storage.nLines(), size_t{3});

  storage.setReleaseThreshold(10);  // only 6
  BOOST_CHECK_EQUAL(storage.getReleaseThreshold(), size_t{10});
  BOOST_CHECK_EQUAL(storage.nRetainedLines(), size_t{1});
  BOOST_CHECK_EQUAL(storage.nLines(), size_t{2});  // the held line and the retained one

  storage.setReleaseThreshold(100);  // threshold min{20, 100}: still only 6
  BOOST_CHECK_EQUAL(storage.nRetainedLines(), size_t{1});
  storage.setKeepThreshold(40);  // the held line (33) is retained again
  BOOST_CHECK_EQUAL(storage.nRetainedLines(), size_t{2});
}

BOOST_AUTO_TEST_CASE(Memory_Bytes) {
  NodeStorage storage;
  const size_t empty = storage.memoryBytes();
  const NodeLine line = storage.getLine(keyOf(CC, 12, false));
  BOOST_CHECK_GE(storage.memoryBytes(), empty + line.nStoredNodes() * sizeof(double));
}

BOOST_AUTO_TEST_CASE(Handles_Outlive_A_Destroyed_Storage) {
  const std::vector<NodeLineKey> keys{keyOf(CC, 15, false), keyOf(EQUI, 3, true),
                                      keyOf(CC, 4, false, SHIFTED)};
  std::vector<NodeLine> lines;
  {
    auto storage = std::make_unique<NodeStorage>();
    lines = storage->getLines(keys);
  }
  checkAgainstGenerators(keys, lines);
}

BOOST_AUTO_TEST_CASE(Global_Storage) {
  NodeStorage& global = getGlobalNodeStorage();
  BOOST_CHECK_EQUAL(&global, &getGlobalNodeStorage());
  const NodeLine line = global.getLine(keyOf(CC, 2, false));
  BOOST_CHECK(bitwiseEqual(line.nodes(true), referenceNodes(keyOf(CC, 2, false))));
  BOOST_CHECK_EQUAL(dataOf(line), dataOf(getGlobalNodeStorage().getLine(keyOf(CC, 2, false))));
}

BOOST_AUTO_TEST_SUITE_END()

/*****
Errors
*****/

BOOST_AUTO_TEST_SUITE(NodeStorage_errors)

BOOST_AUTO_TEST_CASE(Invalid_Keys_Throw_And_Leave_The_Storage_Usable) {
  NodeStorage storage;
  BOOST_CHECK_THROW(storage.getLine({EQUI, 7, 2}), std::invalid_argument);   // not nested
  BOOST_CHECK_THROW(storage.getLine({CHEB1, 7, 3}), std::invalid_argument);  // not nested
  BOOST_CHECK_THROW(storage.getLine({CC, 3, 7}), std::invalid_argument);     // m > n
  BOOST_CHECK_THROW(storage.getLine({nullptr, 3, 0}), std::invalid_argument);
  BOOST_CHECK_THROW(storage.getLine({EQUI, 7, 2, SHIFTED}), std::invalid_argument);
  BOOST_CHECK_EQUAL(storage.nLines(), size_t{0});

  const NodeLine line = storage.getLine(keyOf(EQUI, 3, true));
  BOOST_CHECK(bitwiseEqual(line.nodes(true), referenceNodes(keyOf(EQUI, 3, true))));
  BOOST_CHECK_THROW(storage.getLine({EQUI, 7, 2}), std::invalid_argument);  // throws again
}

BOOST_AUTO_TEST_CASE(Error_In_The_Parallel_Generation) {
  // Enough nodes for the parallel generation; the valid lines of the batch stay in the storage
  NodeStorage storage;
  const std::vector<NodeLineKey> keys{
      keyOf(CC, 16, false), {EQUI, 7, 2}, keyOf(EQUI, 15, true), keyOf(CC, 8, false)};
  BOOST_CHECK_GE(keys[0].nStoredNodes() + keys[2].nStoredNodes(),
                 constants::node_storage::MIN_NODES_FOR_CONCURRENCY);
  BOOST_CHECK_THROW(storage.getLines(keys), std::invalid_argument);
  BOOST_CHECK_EQUAL(storage.nLines(), size_t{1});  // the retained level-8 line

  const std::vector<NodeLineKey> validKeys{keys[0], keys[2], keys[3]};
  checkAgainstGenerators(validKeys, storage.getLines(validKeys));
  BOOST_CHECK_THROW(storage.getLines(keys), std::invalid_argument);
}

BOOST_AUTO_TEST_SUITE_END()

/**********
Concurrency
**********/

BOOST_AUTO_TEST_SUITE(NodeStorage_concurrency)

BOOST_AUTO_TEST_CASE(Concurrent_Batches_Clear_And_Setters) {
  // Threads build random batches (overlapping keys, some invalid), hold them for a while and check
  // the nodes bitwise; another thread clears the storage and changes the keep threshold meanwhile.
  // Iterations per thread: SGPP_NODE_STORAGE_STRESS_ITERATIONS (default 150; longer runs for
  // sanitizers or hang checks)
  const size_t nThreads = std::clamp<size_t>(std::thread::hardware_concurrency(), 2, 16);
  const char* const iterationsVar = std::getenv("SGPP_NODE_STORAGE_STRESS_ITERATIONS");
  const int ITERATIONS = iterationsVar != nullptr ? std::atoi(iterationsVar) : 150;
  NodeStorage storage(64);  // small keep threshold: many lines are released and regenerated
  std::atomic<size_t> nMismatches{0}, nUnexpectedErrors{0}, nAcquired{0};
  std::atomic<bool> stop{false};

  std::vector<std::thread> threads;
  for (size_t t = 0; t < nThreads; t++) {
    threads.emplace_back([&, t]() {
      std::mt19937 rng(static_cast<unsigned>(1234 + t));
      std::vector<std::vector<NodeLine>> held;
      const NodeFamily* const families[] = {EQUI, CC};
      const std::pair<double, double> intervals[] = {UNIT, SHIFTED, {2.0, 3.5}};
      for (int it = 0; it < ITERATIONS; it++) {
        std::vector<NodeLineKey> keys;
        const size_t nKeys = 1 + rng() % 10;
        for (size_t k = 0; k < nKeys; k++) {
          keys.push_back(keyOf(families[rng() % 2], static_cast<LvlType>(rng() % 10), rng() % 2,
                               intervals[rng() % 3]));
        }
        const bool invalid = rng() % 20 == 0;
        if (invalid) keys.push_back({EQUI, 7, 2, intervals[rng() % 3]});
        try {
          std::vector<NodeLine> lines = storage.getLines(keys);
          nUnexpectedErrors += invalid;
          for (size_t k = 0; k < keys.size(); k++) {
            nMismatches += !bitwiseEqual(lines[k].nodes(true), referenceNodes(keys[k]));
          }
          nAcquired += keys.size();
          held.push_back(std::move(lines));
        } catch (const std::invalid_argument&) {
          nUnexpectedErrors += !invalid;
        }
        if (held.size() > 4 || rng() % 3 == 0) held.erase(held.begin());
      }
    });
  }
  std::thread admin([&]() {
    for (size_t i = 0; !stop.load(); i++) {
      if (i % 2 == 0) storage.clear();
      storage.setKeepThreshold((i % 3 == 0) ? 0 : 64);
      (void)storage.nLines();
      (void)storage.memoryBytes();
      std::this_thread::sleep_for(std::chrono::microseconds(200));
    }
  });
  for (std::thread& thread : threads) thread.join();
  stop = true;
  admin.join();

  BOOST_TEST_MESSAGE(nAcquired.load() << " lines acquired by " << nThreads << " threads");
  BOOST_CHECK_EQUAL(nMismatches.load(), size_t{0});
  BOOST_CHECK_EQUAL(nUnexpectedErrors.load(), size_t{0});
  BOOST_CHECK_GT(nAcquired.load(), size_t{0});
  // No thread holds a line any more: only retained lines are alive
  BOOST_CHECK_EQUAL(storage.nLines(), storage.nRetainedLines());
}

BOOST_AUTO_TEST_SUITE_END()
