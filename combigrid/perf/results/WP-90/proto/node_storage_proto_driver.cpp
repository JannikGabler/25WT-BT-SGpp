// Prototype driver (WP-90): correctness + concurrency stress (run under TSan) and timings of the
// NodeStorage prototype. Usage: node_storage_proto_driver {stress|bench}
#include <bit>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <random>
#include <string>
#include <thread>

#include "node_storage_proto.hpp"

using namespace proto;
using sgpp::combigrid::doublingLvl2GPCntFunction;
using Clock = std::chrono::steady_clock;

namespace {

NodeFamily* const FAMILIES[] = {sgpp::combigrid::getEquidistantNodes(),
                                sgpp::combigrid::getClenshawCurtisNodes()};
const double LOWER[] = {0.0, -0.5, 2.0};
const double UPPER[] = {1.0, 1.25, 3.5};

NodeLineKey key(int fam, LvlType lvl, bool delta, int interval) {
  const GPCntType n = doublingLvl2GPCntFunction(lvl);
  const GPCntType m = (delta && lvl > 0) ? doublingLvl2GPCntFunction(lvl - 1) : 0;
  return {FAMILIES[fam], n, m, LOWER[interval], UPPER[interval]};
}

/// Reference nodes as the library generates them today (boundary line, mapped with mapToDomain).
std::vector<double> reference(const NodeLineKey& k) {
  sgpp::base::DataVector out;
  if (k.nInnerCoarser == 0) {
    out = k.family->genNodes(k.nInner + 2, true);
  } else {
    const LvlType lvl = static_cast<LvlType>(std::bit_width(k.nInner) - 1);
    out = k.family->genDeltaNodes(lvl, doublingLvl2GPCntFunction, true);
  }
  for (double& x : out) x = sgpp::combigrid::tools::mapToDomain(x, k.lower, k.upper - k.lower);
  return {out.begin(), out.end()};
}

bool bitwiseEqual(std::span<const double> a, const std::vector<double>& b) {
  return a.size() == b.size() && std::memcmp(a.data(), b.data(), a.size() * sizeof(double)) == 0;
}

/// 16 threads build overlapping "grids" (random line batches), hold them for a while, check the
/// nodes bitwise and release them; one thread clears and changes the keep threshold meanwhile.
int stress(const int iterations) {
  constexpr int N_THREADS = 16;
  NodeStorage storage(64);  // small keep threshold: many lines are released and regenerated
  std::atomic<size_t> mismatches{0}, acquired{0};
  std::atomic<bool> stop{false};
  std::vector<std::thread> threads;

  for (int t = 0; t < N_THREADS; t++) {
    threads.emplace_back([&, t]() {
      std::mt19937 rng(1234 + t);
      std::vector<std::vector<NodeLine>> held;
      for (int it = 0; it < iterations; it++) {
        std::vector<NodeLineKey> keys;
        const int nKeys = 1 + static_cast<int>(rng() % 12);
        for (int k = 0; k < nKeys; k++)
          keys.push_back(key(rng() % 2, rng() % 11, rng() % 2, rng() % 3));
        std::vector<NodeLine> lines = storage.acquire(keys);
        for (size_t k = 0; k < keys.size(); k++)
          mismatches += !bitwiseEqual(lines[k].nodes(true), reference(keys[k]));
        acquired += keys.size();
        held.push_back(std::move(lines));
        if (held.size() > 4 || rng() % 3 == 0) held.erase(held.begin());
      }
    });
  }
  std::thread admin([&]() {
    for (size_t i = 0; !stop.load(); i++) {
      if (i % 2 == 0) storage.clear();
      storage.setKeepThreshold((i % 3 == 0) ? 0 : 64);
      std::this_thread::sleep_for(std::chrono::microseconds(200));
    }
  });
  for (auto& th : threads) th.join();
  stop = true;
  admin.join();

  // Failure path: a non-nested delta key throws, the storage stays usable
  bool threw = false;
  try {
    storage.get({FAMILIES[0], 7, 2, 0.0, 1.0});
  } catch (const std::invalid_argument&) {
    threw = true;
  }
  const NodeLine after = storage.get(key(0, 3, false, 0));
  std::printf("stress: %zu lines acquired by %d threads, %zu mismatches, failure path %s, "
              "entries %zu, live lines %zu\n",
              acquired.load(), N_THREADS, mismatches.load(), threw ? "ok" : "MISSING",
              storage.nEntries(), storage.nLines());
  return (mismatches.load() == 0 && threw && after.nodes(true).size() == 17) ? 0 : 1;
}

template <typename F>
double secondsPerCall(F&& f, const int reps) {
  const auto start = Clock::now();
  for (int r = 0; r < reps; r++) f();
  return std::chrono::duration<double>(Clock::now() - start).count() / reps;
}

/// Lookup cost of kept lines and the overhead of a cold batch over plain generation.
void bench() {
  NodeStorage storage;
  // (a) A d = 20, L = 6 grid: one family group, 7 unit + 7 domain (shifted) lines; all kept
  // (unit) / held (domain) after the first call: the per-construction lookup cost.
  std::vector<NodeLineKey> highD;
  for (LvlType l = 0; l <= 6; l++) {
    highD.push_back(key(1, l, false, 0));
    highD.push_back(key(1, l, false, 1));
  }
  const auto held = storage.acquire(highD);
  const double hit = secondsPerCall([&]() { (void)storage.acquire(highD); }, 20000);
  std::printf("bench (a) 14-line batch, all found: %.2f us per batch (%.0f ns per line)\n",
              hit * 1e6, hit * 1e9 / highD.size());

  // (b) d = 2, L = 20 (CC, unit domain): 21 regular lines, cold (released before every call:
  // the large ones are above the keep threshold; the small kept ones are cleared).
  std::vector<NodeLineKey> lowD;
  for (LvlType l = 0; l <= 20; l++) lowD.push_back(key(1, l, false, 0));
  const auto coldStorage = [&]() {
    return secondsPerCall(
        [&]() {
          storage.clear();
          (void)storage.acquire(lowD);
        },
        20);
  };
  const auto plainParallel = [&]() {
    return secondsPerCall(
        [&]() {
          std::vector<std::vector<double>> rows(lowD.size());
#pragma omp parallel for schedule(dynamic)
          for (size_t r = 0; r < lowD.size(); r++) {
            sgpp::base::DataVector out = lowD[r].family->genNodes(lowD[r].nInner + 2, true);
            rows[r].assign(out.begin(), out.end());
          }
        },
        20);
  };
  // Alternating order: the first measurement of a process pays the allocator's growth
  const double plainFirst = plainParallel();
  const double cold = coldStorage();
  const double plain = plainParallel();
  std::printf("bench (b0) plain parallel measured first: %.2f ms\n", plainFirst * 1e3);
  std::printf("bench (b) cc d2 L20 unit lines cold: storage %.2f ms, plain parallel %.2f ms\n",
              cold * 1e3, plain * 1e3);
}

}  // namespace

int main(int argc, char** argv) {
  const std::string mode = (argc > 1) ? argv[1] : "stress";
  if (mode == "bench") {
    bench();
    return 0;
  }
  return stress((argc > 2) ? std::stoi(argv[2]) : 300);
}
