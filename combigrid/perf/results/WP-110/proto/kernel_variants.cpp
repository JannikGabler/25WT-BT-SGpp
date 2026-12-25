// WP-110 prototype: accumulation of a row (n nodes, m outputs) at P points: node by node vs. chunked with block sums in registers.
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <vector>
constexpr size_t B = 8;
__attribute__((noinline)) void axpyRow(const double* v, const double* w, size_t n, size_t m, size_t P, double* __restrict r) {
  std::fill_n(r, m * P, 0.0);
  for (size_t j = 0; j < n; j++) for (size_t k = 0; k < m; k++) { const double x = v[j * m + k];
    for (size_t p = 0; p < P; p++) r[k * P + p] += x * w[j * P + p]; }
}
__attribute__((noinline)) void blockRow(const double* v, const double* w, size_t n, size_t m, size_t P, double* __restrict r) {
  std::fill_n(r, m * P, 0.0);
  for (size_t j0 = 0; j0 < n; j0 += 32) { const size_t j1 = std::min(n, j0 + 32);
    for (size_t k = 0; k < m; k++) for (size_t p0 = 0; p0 < P; p0 += B) {
      double s[B] = {};
      for (size_t j = j0; j < j1; j++) for (size_t p = 0; p < B; p++) s[p] += v[j * m + k] * w[j * P + p0 + p];
      for (size_t p = 0; p < B; p++) r[k * P + p0 + p] += s[p]; } }
}
int main() {
  for (size_t m : {1, 4, 16}) for (size_t n : {3, 5, 9, 33, 513, 8193}) { const size_t P = 64;
    std::vector<double> v(n * m, 0.7), w(n * P, 0.3), r(P * m);
    for (int which = 0; which < 2; which++) { const size_t reps = 40000000 / (n * m * P) + 1; double best = 1e9;
      for (int s = 0; s < 5; s++) { const auto a = std::chrono::steady_clock::now();
        for (size_t i = 0; i < reps; i++) { v[i % n] += 1e-9; (which ? blockRow : axpyRow)(v.data(), w.data(), n, m, P, r.data()); }
        best = std::min(best, std::chrono::duration<double>(std::chrono::steady_clock::now() - a).count() / (reps * n)); }
      std::printf("m%-2zu n%-5zu %s %6.1f ns/pt\n", m, n, which ? "block" : "axpy ", 1e9 * best); } }
}
