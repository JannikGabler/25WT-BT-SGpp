// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file for_each_with_scratch.hpp
 * @brief The parallel loop of the operators and the indicators: one scratch object per thread,
 * dynamic schedule, exceptions carried out of the parallel region.
 */
#pragma once

#include <cstddef>
#include <optional>
#include <sgpp/combigrid/tools/parallel/parallel_exception_capture.hpp>
#include <type_traits>

namespace sgpp {
namespace combigrid {

namespace tools {
namespace parallel {

/**
 * @brief Calls @p body(i, scratch) for every i < @p n in one parallel region, e.g. for the tensor
 * grids of a sparse grid or the multi-indices of an indicator's batch
 * (@c DimAdaptRefIndicator::computeBatch).
 *
 * - One item at a time, dynamically scheduled in the order of the indices: put the most expensive
 *   items first (sparse grids store their tensor grids and batches their multi-indices this way;
 *   their costs differ by orders of magnitude).
 * - Every thread constructs its own scratch with @p makeScratch.
 * - An exception of any of the callables is rethrown after the region (@ref
 *   ParallelExceptionCapture; the first one, the remaining items are skipped).
 * - Always parallel, without a work gate: the cost of an item usually depends on the source
 *   function, which the loop cannot see. Inside a caller's parallel region the team has one thread.
 *
 * Write results by index: the order in which the items are processed depends on the threads. Keep
 * the per-point loop of @p body a named function: GCC may stop inlining it or change its FMA
 * contraction when it is written inline in the work item.
 *
 * @param n           Number of items.
 * @param makeScratch Callable without arguments that returns the scratch of a thread (by value).
 * @param body        Callable @c (size_t, Scratch&).
 * @param beforeLoop  Callable @c (ParallelExceptionCapture&) that every thread calls once before
 *                    the loop, for a first pass in the same region. It may contain orphaned
 *                    worksharing constructs (which every thread has to reach) and must not throw:
 *                    work that may throw runs through the capture.
 */
template <typename MakeScratch, typename Body, typename BeforeLoop>
void forEachWithScratch(const size_t n, const MakeScratch& makeScratch, const Body& body,
                        const BeforeLoop& beforeLoop) {
  ParallelExceptionCapture exceptions;

#pragma omp parallel
  {
    std::optional<std::invoke_result_t<const MakeScratch&>> scratch;
    exceptions.run([&]() { scratch.emplace(makeScratch()); });
    beforeLoop(exceptions);

#pragma omp for schedule(dynamic) nowait
    for (size_t i = 0; i < n; i++) {
      exceptions.run([&]() { body(i, *scratch); });
    }
  }
  exceptions.rethrowIfFailed();
}

/// @brief The loop without a first pass.
template <typename MakeScratch, typename Body>
void forEachWithScratch(const size_t n, const MakeScratch& makeScratch, const Body& body) {
  forEachWithScratch(n, makeScratch, body, [](ParallelExceptionCapture&) {});
}

}  // namespace parallel
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
