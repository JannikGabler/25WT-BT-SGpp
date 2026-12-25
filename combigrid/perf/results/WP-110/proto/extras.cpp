// WP-110 prototype: (1) serial time of the 1D tables (64 points) for deep levels, cc vs. cheb1;
// (2) kernel cost per grid point for m outputs x P points (the accumulation of one row node).
#include <chrono>
#include <cstdio>

#include "proto_tools.hpp"
using namespace proto;  // NOLINT
int main() {
  const auto now = [] { return std::chrono::steady_clock::now(); };
  const auto ms = [](auto a, auto b) { return 1e3 * std::chrono::duration<double>(b - a).count(); };
  for (const bool cc : {true, false}) for (const LvlType L : {6U, 8U, 10U, 12U}) {
    CompleteSGGenInstr gi(L, 1); gi.setDomain({0, 1}); gi.setBoundaryLevelOffset(1);
    gi.setNodeFamily(cc ? NodeFamily(ClenshawCurtisNodes()) : NodeFamily(FirstTypeChebyshevNodes()));
    const SparseGrid g(gi);
    PointTables t(points(64, 1, 1), 1, true);
    const auto a = now(); t.extend(g.getCoreAttributes(), g.getSGNodeHandler());
    std::printf("tables %-5s levels 0..%-2zu (%zu nodes): %9.2f ms\n", cc ? "cc" : "cheb1", static_cast<size_t>(L), g.getUnitNodes(0, L).size(), ms(a, now()));
  }
  for (const size_t m : {1, 4, 16}) for (const size_t P : {32, 64}) {
    std::vector<double> acc(P * m), w(P * 9, 0.3), v(m, 0.7);
    const size_t n = 2000000 / m; const auto a = now();
    for (size_t i = 0; i < n; i++) {
      v[i % m] += 1e-9;
      const double* wj = w.data() + (i % 9) * P;
      for (size_t k = 0; k < m; k++) { double* __restrict r = acc.data() + k * P; const double vk = v[k];
#pragma omp simd
        for (size_t p = 0; p < P; p++) r[p] += vk * wj[p]; }
    }
    std::printf("accumulate m=%-2zu P=%zu: %6.1f ns per grid point (check %.3g)\n", m, P, 1e6 * ms(a, now()) / static_cast<double>(n), acc[3]);
  }
}
