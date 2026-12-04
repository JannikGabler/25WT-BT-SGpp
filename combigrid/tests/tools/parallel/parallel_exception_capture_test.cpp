// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file parallel_exception_capture_test.cpp
 * @brief Boost.Test cases for @c tools::parallel::ParallelExceptionCapture: without an exception
 * every work item runs and nothing is thrown; the first exception of a parallel region arrives
 * unchanged after it, the work items after it are skipped, later exceptions are dropped; a
 * per-thread object whose constructor throws stays empty and is never used.
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/unit_test.hpp>

#include <omp.h>

#include <algorithm>
#include <atomic>
#include <cstddef>
#include <optional>
#include <sgpp/combigrid/tools/parallel/parallel_exception_capture.hpp>
#include <stdexcept>
#include <string>
#include <vector>

using sgpp::combigrid::tools::parallel::ParallelExceptionCapture;

namespace {

constexpr size_t N_ITEMS = 1000;
const std::vector<int> THREAD_COUNTS{1, 2, 16};

/// Exception with the index of the work item that threw it.
class ItemError : public std::runtime_error {
 public:
  explicit ItemError(const size_t item)
      : std::runtime_error("item " + std::to_string(item)), item(item) {}
  size_t item;
};

/// Runs a dynamically scheduled loop over N_ITEMS work items through @p exceptions in a region of
/// @p nThreads threads; work item i calls @p body(i). Returns the number of bodies that ran.
template <typename Body>
size_t runLoop(ParallelExceptionCapture& exceptions, const int nThreads, const Body& body) {
  std::atomic<size_t> nRun{0};
#pragma omp parallel num_threads(nThreads)
  {
#pragma omp for schedule(dynamic) nowait
    for (size_t i = 0; i < N_ITEMS; i++) {
      exceptions.run([&]() {
        nRun++;
        body(i);
      });
    }
  }
  return nRun.load();
}

/// Scratch space whose constructor throws for one thread.
struct Scratch {
  explicit Scratch(const int failingThread) {
    if (omp_get_thread_num() == failingThread) {
      throw ItemError(static_cast<size_t>(failingThread));
    }
  }
};

}  // namespace

BOOST_AUTO_TEST_SUITE(parallel_exception_capture)

BOOST_AUTO_TEST_CASE(without_exception_every_item_runs) {
  for (const int nThreads : THREAD_COUNTS) {
    ParallelExceptionCapture exceptions;
    std::vector<int> visits(N_ITEMS, 0);
    const size_t nRun = runLoop(exceptions, nThreads, [&](const size_t i) { visits[i]++; });
    BOOST_CHECK_EQUAL(nRun, N_ITEMS);
    BOOST_CHECK(std::ranges::all_of(visits, [](const int v) { return v == 1; }));
    BOOST_CHECK(!exceptions.failed());
    BOOST_CHECK_NO_THROW(exceptions.rethrowIfFailed());
  }
}

BOOST_AUTO_TEST_CASE(first_exception_is_rethrown_unchanged_and_later_items_skip) {
  constexpr size_t THROWING_ITEM = 100;
  for (const int nThreads : THREAD_COUNTS) {
    ParallelExceptionCapture exceptions;
    // Items after the throwing one wait until the exception is captured (else they could all
    // finish while it unwinds): the items handed out later must skip.
    const size_t nRun = runLoop(exceptions, nThreads, [&](const size_t i) {
      if (i == THROWING_ITEM) throw ItemError(i);
      while (i > THROWING_ITEM && !exceptions.failed()) {
      }
    });
    BOOST_CHECK(exceptions.failed());
    BOOST_CHECK_EXCEPTION(exceptions.rethrowIfFailed(), ItemError,
                          [](const ItemError& e) { return e.item == THROWING_ITEM; });
    // Rethrows the same exception again
    BOOST_CHECK_THROW(exceptions.rethrowIfFailed(), ItemError);
    // Dynamic schedule with chunks of one item in order: when the exception is captured, every
    // other thread holds at most one item after the throwing one.
    BOOST_CHECK_LE(nRun, THROWING_ITEM + static_cast<size_t>(nThreads));
    if (nThreads == 1) {
      BOOST_CHECK_EQUAL(nRun, THROWING_ITEM + 1);
    }
  }
}

BOOST_AUTO_TEST_CASE(one_of_several_exceptions_is_rethrown) {
  for (const int nThreads : THREAD_COUNTS) {
    ParallelExceptionCapture exceptions;
    runLoop(exceptions, nThreads, [](const size_t i) {
      if (i % 7 == 3) throw ItemError(i);
    });
    // At one thread, the first in order; else the first in time.
    BOOST_CHECK_EXCEPTION(exceptions.rethrowIfFailed(), ItemError, [&](const ItemError& e) {
      return (nThreads == 1) ? e.item == 3 : e.item % 7 == 3;
    });
  }
}

BOOST_AUTO_TEST_CASE(any_exception_type_is_captured) {
  ParallelExceptionCapture exceptions;
  runLoop(exceptions, 4, [](const size_t i) {
    if (i == 5) throw 42;  // Not derived from std::exception
  });
  BOOST_CHECK_EXCEPTION(exceptions.rethrowIfFailed(), int, [](const int e) { return e == 42; });
}

BOOST_AUTO_TEST_CASE(failed_construction_leaves_the_object_empty_and_skips_all_items) {
  for (const int nThreads : THREAD_COUNTS) {
    ParallelExceptionCapture exceptions;
    const int failingThread = nThreads - 1;
    std::atomic<size_t> nRun{0};
    std::atomic<size_t> nEmpty{0};
#pragma omp parallel num_threads(nThreads)
    {
      const std::optional<Scratch> scratch = exceptions.construct<Scratch>(failingThread);
      if (!scratch.has_value()) nEmpty++;
#pragma omp barrier
#pragma omp for schedule(dynamic) nowait
      for (size_t i = 0; i < N_ITEMS; i++) {
        exceptions.run([&]() { nRun++; });  // Never runs: the failure was before the loop
      }
    }
    BOOST_CHECK_EQUAL(nRun.load(), 0);
    BOOST_CHECK_GE(nEmpty.load(), 1);
    BOOST_CHECK_EXCEPTION(exceptions.rethrowIfFailed(), ItemError, [&](const ItemError& e) {
      return e.item == static_cast<size_t>(failingThread);
    });
  }
}

BOOST_AUTO_TEST_CASE(construct_without_exception_returns_the_object) {
  ParallelExceptionCapture exceptions;
  const std::optional<std::vector<double>> v = exceptions.construct<std::vector<double>>(3, 1.5);
  BOOST_REQUIRE(v.has_value());
  BOOST_CHECK_EQUAL(v->size(), 3);
  BOOST_CHECK_EQUAL((*v)[2], 1.5);
  BOOST_CHECK_NO_THROW(exceptions.rethrowIfFailed());
}

BOOST_AUTO_TEST_CASE(run_and_construct_do_not_throw) {
  ParallelExceptionCapture exceptions;
  static_assert(noexcept(exceptions.run([]() { throw 1; })));
  static_assert(noexcept(exceptions.construct<Scratch>(0)));
  // Serial use (outside a parallel region) as well
  exceptions.run([]() { throw std::logic_error("serial"); });
  BOOST_CHECK_THROW(exceptions.rethrowIfFailed(), std::logic_error);
}

BOOST_AUTO_TEST_SUITE_END()
