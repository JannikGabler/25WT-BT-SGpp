// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file parallel_exception_capture.hpp
 * @brief Carries the first exception thrown inside a parallel region out of it (an exception
 * must not leave an OpenMP region: that calls @c std::terminate).
 */
#pragma once

#include <atomic>
#include <exception>
#include <optional>
#include <utility>

namespace sgpp {
namespace combigrid {

namespace tools {
namespace parallel {

/**
 * @brief Captures the first exception thrown by the work items of a parallel region, lets the
 * remaining work items skip, and rethrows the exception after the region.
 *
 * An exception that leaves an OpenMP region (or a worksharing construct inside it) calls
 * @c std::terminate. The threads of the region therefore run every work item that may throw
 * (e.g. a tensor grid: user source functions, allocations, user node families) through
 * @ref run; the thread that created the object rethrows after the region:
 *
 * @code
 * ParallelExceptionCapture exceptions;
 * #pragma omp parallel
 * {
 *   std::optional<Scratch> scratch = exceptions.construct<Scratch>(nDim);
 * #pragma omp for schedule(dynamic) nowait
 *   for (size_t i = 0; i < n; i++) {
 *     exceptions.run([&]() { process(i, *scratch); });
 *   }
 * }
 * exceptions.rethrowIfFailed();
 * @endcode
 *
 * - The exception captured first (in time) is rethrown, unchanged (type and message); later ones
 *   are dropped. If several work items throw, which one is first may depend on the number of
 *   threads and the schedule; with one throwing work item it does not.
 * - After the first exception, @ref run skips its body (one relaxed atomic load per work item);
 *   bodies running at that moment complete. A thread whose state failed to construct
 *   (@ref construct) thus never uses it: its own failure is visible to it.
 * - Every thread still encounters every worksharing construct of the region (the capture never
 *   skips them), as OpenMP requires.
 * - Per work item, not per inner iteration: the @c try block and the skip test sit outside the
 *   hot loops, which keep their inlining and vectorization. On the path without exceptions, the
 *   @c try costs nothing (table-based exception handling); the handler is out of line.
 * - Not tied to OpenMP: any threads that share the object and join before
 *   @ref rethrowIfFailed may use it (the join orders the capture before the rethrow).
 */
class ParallelExceptionCapture {
 public:
  ParallelExceptionCapture() = default;
  ParallelExceptionCapture(const ParallelExceptionCapture&) = delete;
  ParallelExceptionCapture& operator=(const ParallelExceptionCapture&) = delete;

  /**
   * @brief Runs @p body unless an exception was captured before; captures an exception thrown by
   * @p body. Thread-safe.
   * @param body Callable without arguments.
   */
  template <typename Body>
  void run(Body&& body) noexcept {
    if (failed()) {
      return;
    }
    try {
      std::forward<Body>(body)();
    } catch (...) {
      capture(std::current_exception());
    }
  }

  /**
   * @brief Constructs a @p T from @p args through @ref run, e.g. the scratch space of a thread.
   * @return The object, or empty if an exception was captured (by the constructor or before).
   */
  template <typename T, typename... Args>
  std::optional<T> construct(Args&&... args) noexcept {
    std::optional<T> object;
    run([&]() { object.emplace(std::forward<Args>(args)...); });
    return object;
  }

  /// @brief Whether an exception was captured. Thread-safe (relaxed: a skip test only).
  bool failed() const noexcept { return failed_.load(std::memory_order_relaxed); }

  /**
   * @brief Rethrows the captured exception, if any. Call after the threads that use the object
   * have joined (e.g. after the parallel region), from the thread that continues.
   */
  void rethrowIfFailed() const;

 private:
  /// @brief Keeps @p exception if it is the first one.
  void capture(std::exception_ptr exception) noexcept;

  /// @brief Whether an exception was captured (written once, by the first capture).
  std::atomic<bool> failed_{false};
  /// @brief The first exception (written by the thread whose capture set @ref failed_).
  std::exception_ptr exception_;
};

}  // namespace parallel
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
