// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file constants.hpp
 * @brief Compile-time tuning constants for the @c combigrid module.
 *
 * Each constant controls a heuristic threshold (typically the minimum
 * problem size at which it becomes worthwhile to switch to a parallel
 * implementation). Adjusting these values trades off scheduling overhead
 * against parallel speed-up.
 */
#pragma once

#include <cstddef>
#include <cstdint>

// Pareto Maximum calculations

namespace sgpp {
namespace combigrid {

/**
 * @brief Numerical constants tuning concurrency thresholds and feature
 * toggles in the combigrid module.
 */
namespace constants {

/**
 * @brief Constants of the source-function cache (@c SourceFuncCache).
 */
namespace source_func_cache {

/// Number of shards of the table of a cache (each with a lock, a record arena and an index;
/// selected by bits 24..29 of the hash, so at most 64). WP-25: one shared table at 16 threads
/// keeps the hits that per-thread tables lose (0.82 vs. 0.47).
constexpr size_t DEFAULT_SHARDS_CNT = 64;

/// Default soft memory limit of a cache in bytes.
constexpr size_t DEFAULT_MEMORY_LIMIT = size_t{1} << 30;  // (1 GiB)

/// Records per chunk of the record arena of a shard, as a power of two (2^7 = 128: every shard
/// allocates whole chunks, so small caches must not pay a large chunk per shard; WP-25: 4096
/// records cost 2.5 KB per entry at 1e4 entries).
constexpr size_t RECORDS_PER_CHUNK_LOG2 = 7;

/// Default limit of the file of the storage policies in bytes.
/// (is also bounded by the free space of the file system when the cache is created).
constexpr size_t DEFAULT_STORAGE_SPACE_LIMIT = size_t{1} << 35;  // (32 GiB)

/// Records a shard of the table collects beyond the memory limit before it writes them to the
/// disk store in one transaction (storage policies; they are found in the buffer meanwhile).
constexpr size_t SPILL_BATCH_RECORDS = 256;

/// Records per write transaction of the disk store (LMDB holds the dirty pages of a transaction
/// in memory; WP-28: 64Ki records of 56 B cost ~25 ms).
constexpr size_t STORE_RECORDS_PER_TXN = size_t{1} << 16;

/// Smallest size of the file of the disk store in pages (LMDB needs a few pages of its own).
constexpr size_t MIN_STORE_PAGES = 16;

// Adaptive policy (CachePolicy::Adaptive, WP-27). c_f = measured cost of the function, E = the
// expected overhead of a cache tier per evaluation it avoids, (h c_hit + (1 - h) o_miss) / h.

/// MemoryOnly / TemporaryStorage -> None if c_f < factor * E_memory.
constexpr double ADAPTIVE_TO_NONE_FACTOR = 0.8;
/// None -> MemoryOnly (a probe stays) only if c_f > factor * E_memory.
constexpr double ADAPTIVE_FROM_NONE_FACTOR = 1.25;
/// MemoryOnly -> TemporaryStorage (memory full) if c_f > factor * E_disk.
constexpr double ADAPTIVE_TO_DISK_FACTOR = 1.5;
/// TemporaryStorage -> MemoryOnly if c_f <= factor * E_disk.
constexpr double ADAPTIVE_FROM_DISK_FACTOR = 1.2;

/// Timed evaluations per decision window (the thread that completes a window decides).
constexpr size_t ADAPTIVE_WINDOW_SAMPLES = 64;
/// Lookups before the hit rate enters the rules (before: the bound for hit rate 1, so that the
/// cold start of a cache never switches caching off; WP-27: the hit rate of the first 4k lookups
/// is far below that of the whole operator call).
constexpr size_t ADAPTIVE_WARMUP_LOOKUPS = size_t{1} << 16;
/// The hit rate is that of the last one to two spans of this many lookups (marginal).
constexpr size_t ADAPTIVE_HIT_RATE_LOOKUPS = size_t{1} << 14;
/// Largest number of operator calls in None between two probes (backoff 1, 2, 4, ...).
constexpr size_t ADAPTIVE_MAX_PROBE_INTERVAL = 64;
/// Timer cost per evaluation the sampling may add on average, in ns: one evaluation in P is
/// timed, P a power of two from the calibrated cost of a timer read (rdtscp 37 ns -> P = 64,
/// steady_clock with HPET 1.9 us -> P = 2048).
constexpr double ADAPTIVE_TIMER_BUDGET_NS = 2.0;

}  // namespace source_func_cache

/**
 * @brief Constants controlling parallel processing of multi-index vectors.
 */
namespace mi_vec {

// Component wise max
/// Minimum number of multi-indices in a vector for parallel component-wise
/// maximum computation to be used.
constexpr size_t CWM_MIN_MIVEC_LENGTH_FOR_CONCURRENCY = 10000;

// Pareto maxima
/// Minimum number of multi-indices for parallel Pareto-maxima computation.
constexpr size_t PM_MIN_MIVEC_LENGTH_FOR_CONCURRENCY = 10000;
/// Minimum batch size assigned to a single thread during parallel
/// Pareto-maxima computation.
constexpr size_t PM_MIN_MIVEC_BATCH_LENGTH_PER_THREAD = 5000;

// Downwards closedness
/// Minimum number of multi-indices for parallel downwards-closedness
/// computation.
constexpr size_t DWC_MIN_MI_FOR_CONCURRENCY = 10000;

}  // namespace mi_vec

/**
 * @brief Constants controlling sparse-grid generation instructions.
 */
namespace sg_gen_instr {

// Complete sg gen instruction
/// Minimum number of generated multi-indices to trigger parallel generation
/// in the complete sparse-grid generator.
constexpr size_t CSG_MIN_MI_FOR_CONCURRENCY = 1000;
/// Minimum batch size per thread during parallel full sparse-grid
/// generation.
constexpr size_t FSG_MIN_MI_PER_THREAD = 500;

}  // namespace sg_gen_instr

/**
 * @brief Constants of the storage of the tensor grids of a sparse grid (@c SparseGridBase).
 */
// TODO: Rename namespace
namespace sparse_grid_storage {

/// Minimum number of tensor grids for a parallel pass over their levels (the cached maxima of the
/// grid-point counts).
constexpr size_t MIN_TG_FOR_CONCURRENCY = 10000;
/**
 * Tensor grids with fewer than 1 / SMALL_TG_POINT_SHARE_DIVISOR of all grid points are stored (and
 * processed by the operators) in sum-lex order after the larger ones, which are sorted by size
 * (the canonical order of @c SparseGridBase; tools/sparse_grid/tensor_grid_order.hpp): each of them
 * is too small to unbalance the threads (in a simulation of at 16 threads, at least 99.8 % of the 
 * efficiency of sorting them too), and in sum-lex order neighbouring tensor grids, which share node 
 * rows and combination-coefficient paths, are processed together.
 */
constexpr size_t SMALL_TG_POINT_SHARE_DIVISOR = 4096;
/// Number of partitions of the parallel check whether the tensor grids are already sorted (fixed:
/// the result does not depend on the number of threads).
constexpr size_t ORDER_CHECK_PARTITIONS = 64;
/// Maximum number of buckets of a counting pass of the radix sort into sum-lex order: digits
/// (levels of consecutive dimensions, the level sum) share a pass up to this product of their
/// ranges.
constexpr size_t RADIX_MAX_BUCKETS = 4096;

}  // namespace sparse_grid_storage

/**
 * @brief Constants of the node storage (@c NodeStorage): parallel generation and the default
 * thresholds of the retention rule (a unit line with n stored nodes, incl. the two boundary
 * nodes, is retained iff n <= min{max{K, S_f}, R},
 * S_f = @c NodeFamily::getSuggestedNodeStorageKeepThreshold()).
 */
namespace node_storage {

/// Minimum number of nodes of the lines a @c NodeStorage batch generates for generating them in
/// parallel.
constexpr size_t MIN_NODES_FOR_CONCURRENCY = 1 << 14;

/// Default keep threshold K: with the doubling growth, the regular lines up to level 10 (2049
/// stored nodes) and the delta lines up to level 11 (2050) of a family, 8221 nodes (64 KiB).
constexpr size_t DEFAULT_KEEP_THRESHOLD = 4096;
/// Default release threshold R: upper bound of the retained lines (8 MiB per line), also for
/// families that suggest a larger keep threshold.
constexpr size_t DEFAULT_RELEASE_THRESHOLD = size_t{1} << 20;

}  // namespace node_storage

/**
 * @brief Constants controlling combination-technique coefficient
 * computation.
 */
namespace ct_coefficients {

/// Minimum number of multi-indices for parallel combination-coefficient
/// computation.
constexpr size_t MIN_MIS_FOR_CONCURRENCY = 1000;

}  // namespace ct_coefficients

/**
 * @brief Constants of the linear interpolation operator (@c interpolateLinear).
 */
namespace lin_interpolation {

/// The corner loop on a tensor grid of dimension d takes the products of the 1D weights of the
/// first min(d, WEIGHT_TABLE_MAX_DIM) dimensions from a table of 2^min(d, WEIGHT_TABLE_MAX_DIM)
/// entries per thread (8 KiB for 10, built once per tensor grid); the factors of the remaining
/// dimensions are multiplied per corner. Bounds the scratch memory at high d.
constexpr size_t WEIGHT_TABLE_MAX_DIM = 10;

/// The linear interpolation on a deltas sparse grid runs its passes (the slot weights dimension by
/// dimension, then the evaluation and weighted sum) in one parallel region, with a barrier after
/// each. Below this many corner visits (number of combination tensor grids times 2^d) it runs on
/// the calling thread only.
constexpr size_t DSG_PARALLEL_MIN_CORNER_VISITS = 640;

/// The linear interpolation on a deltas sparse grid sums the weighted values of the slots per
/// chunk of this many consecutive leaves (multi-indices) of its index and adds the chunk sums in
/// order: the chunks do not depend on the number of threads, so neither does the result.
constexpr size_t DSG_SUM_CHUNK_LEAVES = 16;

}  // namespace lin_interpolation

/**
 * @brief Constants of the global interpolation operator (@c interpolate).
 */
namespace global_interpolation {

/// The global interpolation on a deltas sparse grid evaluates every grid point once, in parallel
/// over the delta tensor grids. Below this many grid points it runs on the calling thread only
/// (outside of any parallel region: in a team of one thread, the OpenMP runtime still makes a
/// system call at every barrier). Measured at 16 threads with a cheap integrand (a product of d
/// cosines) and Clenshaw-Curtis nodes, serial vs. parallel per call: 65 grid points (d = 1) 7.3
/// vs. 10.0 us, 49 (d = 2) 9.6 vs. 10.4 us, 113 (d = 2) 14.7 vs. 11.0 us, 257 (d = 1) 12.8 vs.
/// 12.5 us, 225 (d = 3) 27 vs. 13 us.
constexpr size_t DSG_PARALLEL_MIN_GRID_POINTS = 128;

}  // namespace global_interpolation

/**
 * @brief Constants of the dimension-adaptive refinement (@c SparseGrid::refine).
 */
namespace dim_adapt_ref {

/**
 * An indicator batch (@c tools::dim_adapt_ref::forEachInBatch) runs in parallel only with at
 * least this many grid points in total (and at least two multi-indices): below, starting the
 * threads costs more than they save for cheap source functions. Measured at 16 threads with one
 * exp per point (about 10 ns): starting the region costs about 4.5 us; break-even at 600 - 1000
 * points with 8 or more multi-indices, about 3000 points with two; above this gate the parallel
 * loop is 0.8 - 1.3x as fast with two multi-indices and up to 9x with 32. Expensive functions
 * would profit from a lower gate (to be tuned with real indicators).
 */
constexpr size_t MIN_BATCH_POINTS_FOR_CONCURRENCY = 2048;

}  // namespace dim_adapt_ref

/**
 * @brief Constants controlling sparse-grid node lookup population.
 */
namespace sg_gen_node_lookup {

/// Granularity at which work is pushed onto the task queue when populating
/// the shared node lookup table during sparse-grid generation.
constexpr size_t FOR_ITERATIONS_TO_TASK_QUEUE_PUSH = 100;

}  // namespace sg_gen_node_lookup

/**
 * @brief File format of the disk store of the source-function cache
 * (@c misc::LMDBPointValueStore): the header record (@c misc::lmdb_point_value_store::FileHeader)
 * in the sub-database @c meta. A file with another magic, version or key scheme is rejected.
 */
namespace lmdb_point_value_store {

/// Magic bytes at the start of the header ("SGPPCGSF", not null-terminated).
constexpr char MAGIC[8] = {'S', 'G', 'P', 'P', 'C', 'G', 'S', 'F'};
/// Format version of the file (records and header).
constexpr uint32_t VERSION = 1;
/// Key scheme 1: XXH3-64 of the bit patterns of the point in problem coordinates (the points the
/// function receives, mapped with tools::mapToDomain).
constexpr uint32_t KEY_SCHEME = 1;
/// Key of the header in the sub-database @c meta (with its terminating null byte).
constexpr char HEADER_KEY[] = "header";

}  // namespace lmdb_point_value_store

}  // namespace constants

}  // namespace combigrid
}  // namespace sgpp
