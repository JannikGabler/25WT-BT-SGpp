// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file for_each_with_scratch_test.cpp
 * @brief Boost.Test cases for @c tools::parallel::forEachWithScratch: every item once, one scratch
 * per thread, the first pass of all threads, exceptions of every callable.
 */

#define BOOST_TEST_DYN_LINK

#include <omp.h>

#include <boost/test/tools/context.hpp>
#include <boost/test/unit_test.hpp>

#include <algorithm>
#include <atomic>
#include <cstddef>
#include <sgpp/combigrid/tools/parallel/for_each_with_scratch.hpp>
#include <sgpp/combigrid/tools/parallel/parallel_exception_capture.hpp>
#include <stdexcept>
#include <string>
#include <vector>

using sgpp::combigrid::tools::parallel::forEachWithScratch;
using sgpp::combigrid::tools::parallel::ParallelExceptionCapture;

namespace {

/// Checks that @p call throws a std::runtime_error with the message @p message.
template <typename Call>
void checkThrows(const Call& call, const std::string& message) {
  BOOST_CHECK_EXCEPTION(call(), std::runtime_error,
                        [&](const std::runtime_error& e) { return e.what() == message; });
}

}  // namespace

BOOST_AUTO_TEST_SUITE(for_each_with_scratch)

BOOST_AUTO_TEST_CASE(every_item_once_with_a_scratch_of_its_thread) {
  for (const size_t n : {size_t{0}, size_t{1}, size_t{7}, size_t{1000}}) {
    BOOST_TEST_CONTEXT("n = " << n) {
      std::vector<int> nCalls(n, 0);
      std::vector<int> scratchThread(n, -1), bodyThread(n, -1);
      std::atomic<int> nScratches = 0;
      std::atomic<int> teamSize = 0;

      forEachWithScratch(
          n,
          [&]() {
            nScratches++;
            teamSize = omp_get_num_threads();
            return omp_get_thread_num();
          },
          [&](const size_t i, const int& scratch) {
            nCalls[i]++;
            scratchThread[i] = scratch;
            bodyThread[i] = omp_get_thread_num();
          });

      BOOST_CHECK(std::ranges::all_of(nCalls, [](const int k) { return k == 1; }));
      BOOST_CHECK(scratchThread == bodyThread);
      BOOST_CHECK_EQUAL(nScratches.load(), teamSize.load());
    }
  }
}

BOOST_AUTO_TEST_CASE(a_scratch_is_kept_between_the_items_of_a_thread) {
  std::atomic<size_t> sum = 0;
  struct Counter {
    std::atomic<size_t>* sum;
    size_t n = 0;
    explicit Counter(std::atomic<size_t>* sum) : sum(sum) {}
    Counter(Counter&& other) noexcept : sum(other.sum), n(other.n) { other.sum = nullptr; }
    ~Counter() {
      if (sum != nullptr) *sum += n;
    }
  };
  forEachWithScratch(
      500, [&]() { return Counter(&sum); }, [](size_t, Counter& counter) { counter.n++; });
  BOOST_CHECK_EQUAL(sum.load(), 500U);
}

BOOST_AUTO_TEST_CASE(first_pass_of_all_threads_before_the_loop) {
  std::vector<int> prepared(100, 0);
  std::atomic<int> nCalls = 0;
  std::atomic<int> teamSize = 0;
  std::atomic<int> nTooEarly = 0;

  forEachWithScratch(
      50, []() { return 0; },
      [&](const size_t i, int&) {
        if (prepared[2 * i] != 1 || prepared[2 * i + 1] != 1) nTooEarly++;
      },
      [&](ParallelExceptionCapture& exceptions) {
        nCalls++;
        teamSize = omp_get_num_threads();
#pragma omp for schedule(dynamic)
        for (size_t k = 0; k < prepared.size(); k++) {
          exceptions.run([&]() { prepared[k]++; });
        }
      });

  BOOST_CHECK_EQUAL(nCalls.load(), teamSize.load());
  BOOST_CHECK_EQUAL(nTooEarly.load(), 0);
}

BOOST_AUTO_TEST_CASE(exceptions_of_every_callable_are_rethrown) {
  const auto noScratch = []() { return 0; };
  const auto nothing = [](size_t, int&) {};
  std::atomic<int> nBodies = 0;

  checkThrows(
      [&]() {
        forEachWithScratch(100, noScratch, [](const size_t i, int&) {
          if (i == 40) throw std::runtime_error("body");
        });
      },
      "body");
  checkThrows(
      [&]() {
        forEachWithScratch(
            100, []() -> int { throw std::runtime_error("scratch"); },
            [&](size_t, int&) { nBodies++; });
      },
      "scratch");
  BOOST_CHECK_EQUAL(nBodies.load(), 0);  // never with a scratch that does not exist
  checkThrows(
      [&]() {
        forEachWithScratch(100, noScratch, nothing, [](ParallelExceptionCapture& exceptions) {
          exceptions.run([]() { throw std::runtime_error("first pass"); });
        });
      },
      "first pass");

  // No state is left behind
  BOOST_CHECK_NO_THROW(forEachWithScratch(100, noScratch, nothing));
}

BOOST_AUTO_TEST_CASE(inside_a_parallel_region_of_the_caller) {
  constexpr int N_CALLERS = 4;
  std::vector<size_t> sums(N_CALLERS, 0);
#pragma omp parallel for num_threads(N_CALLERS)
  for (int caller = 0; caller < N_CALLERS; caller++) {
    std::vector<size_t> values(200, 0);
    forEachWithScratch(
        values.size(), []() { return 0; }, [&](const size_t i, int&) { values[i] = i; });
    for (const size_t value : values) sums[caller] += value;
  }
  for (const size_t sum : sums) BOOST_CHECK_EQUAL(sum, 199U * 200U / 2U);
}

BOOST_AUTO_TEST_SUITE_END()
