// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file constants.hpp
 * @brief Compile-time tuning constants for the @c combigrid module.
 *
 * Many constants are work gates: the minimum problem size from which a pass runs in parallel.
 * Adjusting them trades the cost of starting a parallel region (a few microseconds at 16 threads)
 * against the parallel speed-up.
 *
 * @warning A gate counts work items, not their cost. Work that calls the source function (the
 * operators, the refinement's indicator batches, the deltas sparse grid global interpolation) has
 * no gate, except the deltas sparse grid linear interpolation (little parallel work below its
 * gate); the gated passes (generation, closures, nodes) do a fixed, cheap amount of work per item.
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

/**  Minimum number of multi-indices for the parallel downwards-closedness check
 * (@c MIVecView::isDownwardsClosed; d hash lookups per multi-index).
 * Measured on a Ryzen 7 5825U (8 cores, 16 threads) with complete sets at 4 and 16 threads:
 * parallel already 1.7 - 2x as fast at 286 multi-indices (d = 10; 16 threads 19 vs. 38 us), 3.9x
 * at 8008.
 */
constexpr size_t DWC_MIN_MI_FOR_CONCURRENCY = 256;

}  // namespace mi_vec

/**
 * @brief Constants controlling sparse-grid generation instructions.
 */
namespace sg_gen_instr {

/**
 * Minimum number of multi-indices for generating those of a complete sparse grid in parallel
 * (partitions of consecutive multi-indices, each at least @c FSG_MIN_MI_PER_THREAD long, at most
 * one per thread, handed out to the whole team).
 * Measured on a Ryzen 7 5825U (8 cores, 16 threads), parallel vs. serial at 16 threads: 1001
 * multi-indices 36 vs. 42 us, 3003 55 vs. 84 us, 43758 0.23 vs. 1.16 ms, 230230 2.4 vs. 7.4 ms.
 */
constexpr size_t CSG_MIN_MI_FOR_CONCURRENCY = 1000;
/// Minimum number of multi-indices of a partition of the parallel complete sparse-grid
/// generation.
constexpr size_t FSG_MIN_MI_PER_THREAD = 500;

}  // namespace sg_gen_instr

/**
 * @brief Constants of the storage of the tensor grids of a sparse grid (@c SparseGridBase).
 */
// TODO: Rename namespace
namespace sparse_grid_storage {

/**
 * Minimum number of multi-indices (tensor grids) of a closure for its streaming passes over the
 * levels in parallel: the level sums and maxima of @c MIDownwardsClosure, the grid-point counts and
 * cached maxima of @c SparseGridBase, the order check and the radix keys of the canonical sort.
 * Measured on a Ryzen 7 5825U (8 cores, 16 threads), construction of complete sparse and deltas
 * sparse grids (d = 5 - 15), gate 1000 vs. 10000: break-even between 1001 and 3003 multi-indices at
 * 4 and 16 threads (1001: 114 vs. 124 us at 4 threads, 121 vs. 125 us at 16; 3003: 219 vs. 268 us;
 * 8008: 440 vs. 665 us at 16 threads).
 */
constexpr size_t MIN_TG_FOR_CONCURRENCY = 1000;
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
 * @brief Constants of the node cache (@c NodeCache): parallel generation and the default
 * thresholds of the retention rule (a unit line with n stored nodes, incl. the two boundary nodes,
 * is retained iff n <= min{max{K, S_f}, R},
 * S_f = @c NodeFamilyBase::getSuggestedNodeCacheKeepThreshold()).
 */
namespace node_cache {

/**
 * Minimum number of nodes of the lines a @c NodeCache batch generates for generating them in
 * parallel (two lines at least).
 * Measured on a Ryzen 7 5825U (8 cores, 16 threads), generation of sparse grids at 4 and 16
 * threads, gate 4096 vs. 16384: lines of up to 8193 nodes 1.8x faster (d = 1 and 2, level 12: 359
 * vs. 200 us), small grids unchanged. Why not lower? Small lines generated by the threads come from
 * their malloc arenas, next to their later allocations, and made the sparse grid quadrature on such
 * grids slightly slower.
 */
constexpr size_t MIN_NODES_FOR_CONCURRENCY = 4096;

/**
 * Default keep threshold K: with the doubling growth, the regular lines up to level 10 (2049
 * stored nodes) and the delta lines up to level 11 (2050) of a family, 8221 nodes (64 KiB).
 */
constexpr size_t DEFAULT_KEEP_THRESHOLD = 4096;
/**
 * Default release threshold R: upper bound of the retained lines (8 MiB per line), also for
 * families that suggest a larger keep threshold.
 */
constexpr size_t DEFAULT_RELEASE_THRESHOLD = size_t{1} << 20;

}  // namespace node_cache

/**
 * @brief Constants controlling combination-technique coefficient
 * computation.
 */
namespace ct_coefficients {

/**
 * Minimum number of multi-indices for the parallel sweeps of the combination coefficients of a
 * closure (@c RegularCTCoeffStrategy::compute; one sweep of hash lookups per dimension).
 * Measured on a Ryzen 7 5825U (8 cores, 16 threads), generation from @c MIVecSGGenInstr (d = 5 -
 * 20), gate 256 vs. 1000 at 16 threads: break-even at about 200 - 350 multi-indices; 336: 140 vs.
 * 160 us, 356: 171 vs. 206 us, 738: 516 vs. 815 us (4 threads alike).
 */
constexpr size_t MIN_MIS_FOR_CONCURRENCY = 256;

}  // namespace ct_coefficients

/**
 * @brief Constants of the linear interpolation operator (@c interpolateLinear).
 */
namespace lin_interpolation {

/**
 * The corner loop on a tensor grid of dimension d takes the products of the 1D weights of the
 * first min(d, WEIGHT_TABLE_MAX_DIM) dimensions from a table of 2^min(d, WEIGHT_TABLE_MAX_DIM)
 * entries per thread (8 KiB for 10, built once per tensor grid); the factors of the remaining
 * dimensions are multiplied per corner. Bounds the scratch memory at high d.
 */
constexpr size_t WEIGHT_TABLE_MAX_DIM = 10;

/**  The linear interpolation on a deltas sparse grid runs its passes (the slot weights dimension by
 * dimension, then the evaluation and weighted sum) in one parallel region, with a barrier after
 * each. Below this many corner visits (number of combination tensor grids times 2^d) it runs on
 * the calling thread only.
 * Measured on a Ryzen 7 5825U (8 cores, 16 threads) at 16 threads: below the gate a cheap integrand
 * (one exp per point) runs 2 - 3x slower in parallel (3.8 vs. 10 us); expensive integrands (1 us /
 * 100 us per evaluation) gain only where the evaluation has more than one chunk of @c
 * DSG_SUM_CHUNK_LEAVES leaves (at most 2x: d = 2, 28 tensor grids, 2.8 vs. 1.4 ms at 100 us),
 * elsewhere nothing or less (d = 4, 15 tensor grids, 1 us: 117 vs. 126 us).
 */
constexpr size_t DSG_PARALLEL_MIN_CORNER_VISITS = 640;

/**
 * The linear interpolation on a deltas sparse grid sums the weighted values of the slots per
 * chunk of this many consecutive leaves (multi-indices) of its index and adds the chunk sums in
 * order: the chunks do not depend on the number of threads, so neither does the result.
 */
constexpr size_t DSG_SUM_CHUNK_LEAVES = 16;

}  // namespace lin_interpolation

/**
 * @brief Constants of the indicators of the dimension-adaptive refinement.
 */
namespace dim_adapt_ref {

/**
 * Number of points at which @c DimAdaptRefInterpGainIndicator compares interpolants if the user
 * gives none. In refinements of 7 test functions (d = 5, 10, 50, 6 random sets of points each),
 * the error of the refined interpolant was 1.1x that of 128 points with 16, 1.05x with 32 and 1.0x
 * with 64 points; the work per grid point is proportional to their number.
 */
constexpr size_t N_INTERP_GAIN_POINTS = 64;

/**
 * Default number of points of @c estimateOutputMagnitudes. For sums of Gaussians in 6 and 30
 * dimensions (20 random sets of points each), the largest absolute value at 16 / 64 / 256 points
 * was at least 0.05 / 0.46 / 0.69 times that at 200000 points; only the order of magnitude matters.
 */
constexpr size_t N_OUTPUT_MAGNITUDE_POINTS = 64;

/**
 * The root's error contribution is not used as the reference of the relative tolerance of a
 * refinement if it is at most this fraction of the error estimate right after the root's
 * refinement, i.e. 0 or only round-off (e.g. sin(pi) = 1.2e-16 in double precision). A tolerance
 * relative to such a value lies below the round-off of the other contributions, so it would only be
 * met by using up the budget. A root that is merely small (e.g. 1e-6) stays the reference: with the
 * larger of both as the reference, a refinement for a peak far from the center of the domain
 * stopped after 53 evaluations with an error of 40 % instead of 1e-5.
 */
constexpr double UNUSABLE_ROOT_RATIO = 1e-14;

/**
 * Minimum number of nodes of a level for computing its increment weights
 * (@c misc::dim_adapt_ref::IncrementWeightTable) in parallel over the points.
 * Measured on a Ryzen 7 5825U (8 cores, 16 threads) for 64 points, 1 vs. 4 vs. 16 threads: nested
 * levels with 129 nodes 45 / 23 / 15 us, 2049 nodes 0.79 / 0.33 / 0.19 ms; levels that are not
 * nested 0.31 / 0.11 / 0.06 and 75 / 25 / 13 ms. Smaller levels save only a few microseconds.
 */
constexpr size_t INCREMENT_WEIGHTS_MIN_NODES_FOR_CONCURRENCY = 128;

}  // namespace dim_adapt_ref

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
