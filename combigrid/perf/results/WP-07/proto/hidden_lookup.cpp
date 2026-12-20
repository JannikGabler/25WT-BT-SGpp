// WP-07 checkpoint: cost per 1D basisValues call if BarycentricFormula looks its weights up itself
// in every call: in the locked global cache, or in a thread-local table in front of it (dropped
// when the cache was cleared), vs. weights held by the method object. All threads call in a loop on
// the same 6 node sets (one grid's levels), unit-interval Chebyshev nodes.
// Build (repo root): g++ -std=c++23 -O3 -DNDEBUG -march=native -fopenmp -fPIC -Ibase/src
//   -Icombigrid/src <this> -L<snapshot>/lib -lsgppcombigrid -lsgppbase
#include <omp.h>

#include <atomic>
#include <chrono>
#include <cstdio>
#include <memory>
#include <sgpp/combigrid/miscellaneous/shared_cache/shared_cache.hpp>
#include <sgpp/combigrid/node_families/getter/first_type_chebyshev_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/tools/operators/global_interpolation/interpolation_methods/default_methods/barycentric_formula.hpp>
#include <vector>

namespace cg = sgpp::combigrid;
struct Key {
  const cg::NodeFamily* family = nullptr;
  cg::GPCntType nInner = 0;
  bool boundary = false;
  bool operator==(const Key&) const = default;
};
struct Hash {
  size_t operator()(const Key& k) const noexcept {
    return (reinterpret_cast<size_t>(k.family) ^ (size_t{k.nInner} << 1 | k.boundary)) *
           0x9E3779B97F4A7C15ULL;
  }
};
struct Policy {
  static constexpr size_t MIN_COST_FOR_CONCURRENCY = 1 << 14;
  static size_t cost(const Key& k) noexcept { return size_t{k.nInner} * k.nInner; }
  static size_t valueBytes(const Key& k) noexcept { return size_t{k.nInner} * 8; }
  bool isRetained(const Key&) const { return true; }
};
using Cache = cg::misc::SharedCache<Key, std::vector<double>, Hash, Policy>;
Cache& cache = *new Cache({});
std::atomic<uint64_t> epoch{1};

Cache::Handle locked(const Key& key, const std::span<const double> nodes) {
  return std::move(cache.getOrGenerate({&key, 1}, [&](const Key&, size_t) {
    return cg::tools::barycentricFormulaWeights(nodes);
  })[0]);
}
const std::vector<double>& threadLocal(const Key& key, const std::span<const double> nodes) {
  struct Table {
    uint64_t epoch = 0;
    Cache::Handle slots[64];
  };
  static thread_local Table table;
  const uint64_t now = epoch.load(std::memory_order_acquire);
  if (table.epoch != now) [[unlikely]] {
    for (auto& slot : table.slots) slot.reset();
    table.epoch = now;
  }
  Cache::Handle& slot = table.slots[Hash()(key) >> 58];
  if (slot == nullptr || !(slot->key == key)) [[unlikely]]
    slot = locked(key, nodes);
  return slot->value;
}
[[gnu::noinline]] void evaluate(const double pos, const std::span<const double> nodes,
                                const std::vector<double>& w, double* const out) {
  double denominator = 0.0;
  for (size_t i = 0; i < nodes.size(); i++) denominator += out[i] = w[i] / (pos - nodes[i]);
  for (size_t i = 0; i < nodes.size(); i++) out[i] /= denominator;
}

int main() {
  const cg::NodeFamily* const family = cg::getFirstTypeChebyshevNodes();
  std::vector<Key> keys;
  std::vector<std::vector<double>> nodes;
  std::vector<Cache::Handle> held;
  for (const cg::GPCntType n : {3u, 5u, 7u, 15u, 31u, 63u}) {
    keys.push_back({family, n, false});
    const auto v = family->genNodes(n, false);
    nodes.emplace_back(v.begin(), v.end());
    held.push_back(locked(keys.back(), nodes.back()));
  }
  std::printf("%8s %14s %14s %14s   (ns per 1D call, mean over n = 3 ... 63)\n", "threads", "held",
              "thread-local", "locked");
  for (const int nThreads : {1, 16}) {
    double ns[3];
    for (int variant = 0; variant < 3; variant++) {
      const size_t rounds = variant == 2 && nThreads > 1 ? 20000 : 400000;
      double best = 1e300;
      for (int rep = 0; rep < 7; rep++) {
        const auto t0 = std::chrono::steady_clock::now();
#pragma omp parallel num_threads(nThreads)
        {
          double out[64];
          for (size_t r = 0; r < rounds; r++) {
            const size_t i = r % keys.size();
            if (variant == 0) evaluate(0.3141, nodes[i], held[i]->value, out);
            if (variant == 1) evaluate(0.3141, nodes[i], threadLocal(keys[i], nodes[i]), out);
            if (variant == 2) evaluate(0.3141, nodes[i], locked(keys[i], nodes[i])->value, out);
            asm volatile("" : : "r"(out) : "memory");
          }
        }
        const std::chrono::duration<double, std::nano> t = std::chrono::steady_clock::now() - t0;
        best = std::min(best, t.count() / rounds);
      }
      ns[variant] = best;
    }
    std::printf("%8d %14.1f %14.1f %14.1f\n", nThreads, ns[0], ns[1], ns[2]);
  }
}
