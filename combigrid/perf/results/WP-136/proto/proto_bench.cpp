// WP-136 phase 1: lookup / concurrency / cold generation of the NodeStorage variants.
// Build + run: run.sh. Times: median of 9 samples.
#include <omp.h>

#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#include <sgpp/combigrid/functions/level_to_grid_point_count_functions/level_to_grid_point_count_functions.hpp>
#include <sgpp/combigrid/node_families/getter/clenshaw_curtis_nodes_getter.hpp>
#include <sgpp/combigrid/node_storage/node_storage.hpp>
#include <string>

#include "proto_node_cache.hpp"

namespace cg = sgpp::combigrid;
using namespace proto;
using Clock = std::chrono::steady_clock;

static thread_local size_t nAllocs = 0;
void* operator new(size_t n) {
  nAllocs++;
  if (void* p = std::malloc(n)) return p;
  throw std::bad_alloc();
}
void operator delete(void* p) noexcept { std::free(p); }
void operator delete(void* p, size_t) noexcept { std::free(p); }

template <class T>
void keep(const T& v) { asm volatile("" : : "r,m"(v) : "memory"); }

std::vector<NodeLineKey> keysOf(const int maxLvl, const bool shifted) {
  std::vector<NodeLineKey> keys;
  const auto* cc = cg::getClenshawCurtisNodes();
  for (int l = 0; l <= maxLvl; l++)
    keys.push_back({cc, cg::doublingLvl2GPCntFunction(l), 0, {0.0, 1.0}});
  if (shifted)
    for (int l = 0; l <= maxLvl; l++)
      keys.push_back({cc, cg::doublingLvl2GPCntFunction(l), 0, {-0.5, 1.25}});
  return keys;
}

template <class F>
double median(F&& sample) {
  std::vector<double> t;
  for (int s = 0; s < 9; s++) t.push_back(sample());
  std::sort(t.begin(), t.end());
  return t[4];
}

/// ns of `thinkNs` of work that touches no shared data
void think(const double ns) {
  if (ns <= 0) return;
  double x = 1.0;
  const long n = static_cast<long>(ns / 2.0);  // 4 cycles at 2 GHz per dependent FMA
  for (long i = 0; i < n; i++) x = std::fma(x, 0.999999, 1e-9), keep(x);
}

/// Mean ns per call of one thread; mode: 0 = plain serial, 1 = in a region of `threads` threads
template <class F>
double nsPerCall(F&& call, const int threads, const double thinkNs) {
  const size_t reps = thinkNs > 5000 ? 400 : 4000;
  return median([&]() {
    const auto t0 = Clock::now();
    if (threads == 0) {
      for (size_t r = 0; r < reps; r++) { call(); think(thinkNs); }
    } else {
#pragma omp parallel num_threads(threads)
      for (size_t r = 0; r < reps; r++) { call(); think(thinkNs); }
    }
    return std::chrono::duration<double, std::nano>(Clock::now() - t0).count() / reps;
  });
}

template <class Storage>
void lookup(const char* name) {
  for (const auto& [set, keys] :
       {std::pair{"d20L6", keysOf(6, true)}, std::pair{"d2L20", keysOf(20, false)},
        std::pair{"n1", keysOf(0, false)}}) {
    Storage storage;
    const auto held = storage.getLines(keys);
    const auto call = [&]() { const auto lines = storage.getLines(keys); keep(lines.data()); };
    call();
    const size_t before = nAllocs;
    call();
    const size_t allocs = nAllocs - before;
    const double serial = nsPerCall(call, 0, 0), region2 = nsPerCall(call, 2, 0),
                 region16 = nsPerCall(call, 16, 0);
    std::printf("| %-28s | %-5s | %2zu | %7.0f | %7.0f | %8.0f |", name, set, allocs, serial,
                region2, region16);
    for (const double t : {1000.0, 10000.0, 100000.0}) {
      const double only = nsPerCall([]() {}, 16, t);
      std::printf(" %7.0f |", nsPerCall(call, 16, t) - only);
    }
    std::printf("\n");
    std::fflush(stdout);
  }
}

template <Opt O>
void lookupOut(const char* name) {  // caller-provided buffer, hits only
  for (const auto& [set, keys] : {std::pair{"d20L6", keysOf(6, true)},
                                  std::pair{"d2L20", keysOf(20, false)},
                                  std::pair{"n1", keysOf(0, false)}}) {
    NodeCache<O> storage;
    const auto held = storage.getLines(keys);
    const auto call = [&]() {
      std::array<typename NodeCache<O>::Handle, 21> out;
      const bool ok = storage.find(keys, std::span(out).first(keys.size()));
      if (!ok) std::abort();
      keep(out.data());
    };
    std::printf("| %-28s | %-5s |  0 | %7.0f | %7.0f | %8.0f |", name, set, nsPerCall(call, 0, 0),
                nsPerCall(call, 2, 0), nsPerCall(call, 16, 0));
    for (const double t : {1000.0, 10000.0, 100000.0})
      std::printf(" %7.0f |", nsPerCall(call, 16, t) - nsPerCall([]() {}, 16, t));
    std::printf("\n");
  }
}

void refcountOnly() {  // lower bound: copies of the handles, no lock, no map
  for (const auto& [set, keys] : {std::pair{"d20L6", keysOf(6, true)},
                                  std::pair{"d2L20", keysOf(20, false)},
                                  std::pair{"n1", keysOf(0, false)}}) {
    NodeCache<Opt{}> storage;
    const auto held = storage.getLines(keys);
    const auto call = [&]() { const auto copy = held; keep(copy.data()); };
    std::printf("| %-28s | %-5s |  1 | %7.0f | %7.0f | %8.0f |", "handle copies only", set,
                nsPerCall(call, 0, 0), nsPerCall(call, 2, 0), nsPerCall(call, 16, 0));
    for (const double t : {1000.0, 10000.0, 100000.0})
      std::printf(" %7.0f |", nsPerCall(call, 16, t) - nsPerCall([]() {}, 16, t));
    std::printf("\n");
  }
}

template <class Storage>
void cold(const char* name) {
  const auto keys = keysOf(20, false);
  for (const int threads : {1, 16}) {
    omp_set_num_threads(threads);
    const double ms = median([&]() {
      const auto t0 = Clock::now();
      Storage storage;
      const auto lines = storage.getLines(keys);
      keep(lines.data());
      return std::chrono::duration<double, std::milli>(Clock::now() - t0).count();
    });
    std::printf("| %-28s | %2d | %7.2f |\n", name, threads, ms);
  }
  omp_set_num_threads(16);
}

bool chunkedIsBitwise() {
  const auto keys = keysOf(20, false);
  cg::NodeStorage lib;
  NodeCache<Opt{.noRegion = true, .largeSerially = true}, true> chunked;
  const auto a = lib.getLines(keys);
  const auto b = chunked.getLines(keys);
  for (size_t i = 0; i < keys.size(); i++) {
    const auto x = a[i].nodes(true);
    if (x.size() != b[i].data->value.nNodes ||
        std::memcmp(x.data(), b[i].data->value.nodes.get(), x.size_bytes()) != 0)
      return false;
  }
  return true;
}

int main() {
  constexpr Opt TODAY{}, NOREG{.noRegion = true}, HIT{.noRegion = true, .hitPath = true},
      HITR{.noRegion = true, .hitPath = true, .retainedCopy = true},
      SH{.noRegion = true, .hitPath = true, .sharedLock = true},
      SHR{.noRegion = true, .hitPath = true, .sharedLock = true, .retainedCopy = true};
#pragma omp parallel
  think(1000);
  std::printf("ns per batch and thread; last three: overhead with 1 / 10 / 100 us of private work "
              "between the batches (16 t)\n\n");
  std::printf("| variant | keys | allocs | serial | 2 t | 16 t | 16 t, 1 us | 16 t, 10 us | 16 t, "
              "100 us |\n|---|---|---|---|---|---|---|---|---|\n");
  lookup<cg::NodeStorage>("library (NodeStorage)");
  lookup<NodeCache<TODAY>>("template, as today");
  lookup<NodeCache<NOREG>>("+ no region");
  lookup<NodeCache<HIT>>("+ hit path");
  lookup<NodeCache<HITR>>("+ copy of retained");
  lookup<NodeCache<SH>>("hit path, shared_mutex");
  lookup<NodeCache<SHR>>("same + copy of retained");
  lookupOut<HITR>("hit path, caller's buffer");
  refcountOnly();
  std::printf("\ncold cc d2L20 (ms)\n\n| variant | threads | ms |\n|---|---|---|\n");
  cold<cg::NodeStorage>("library (NodeStorage)");
  cold<NodeCache<TODAY>>("template, as today");
  cold<NodeCache<NOREG>>("+ no region");
  cold<NodeCache<Opt{.noRegion = true, .largeSerially = true}, true>>("large lines in chunks");
  std::printf("\nchunked lines bitwise equal: %s\n", chunkedIsBitwise() ? "yes" : "NO");
}
