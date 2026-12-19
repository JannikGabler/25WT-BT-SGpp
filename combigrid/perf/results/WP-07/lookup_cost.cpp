// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file
 * @brief WP-07 probe (stand-alone, no library code): cost of finding cached barycentric weights per
 * basis-value call. Build: g++ -std=c++23 -O3 -march=native -fopenmp lookup_cost.cpp
 */
#include <omp.h>
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <mutex>
#include <shared_mutex>
#include <span>
#include <unordered_map>
#include <vector>
using Sp = std::span<const double>;
#define NI __attribute__((noinline))
std::vector<double> weights(Sp x) {
  size_t n = x.size(); std::vector<double> l(n), w(n); std::vector<int> s(n, 1);
  for (size_t i = 0; i < n; i++) { double a = 0; int g = 1;
    for (size_t j = 0; j < n; j++) if (i != j) { double d = x[i] - x[j]; a -= std::log(std::fabs(d)); if (d < 0) g = -g; }
    l[i] = a; s[i] = g; }
  double m = *std::max_element(l.begin(), l.end());
  for (size_t i = 0; i < n; i++) w[i] = s[i] * std::exp(l[i] - m);
  return w; }
NI void basis(double p, Sp x, Sp w, std::span<double> out) {
  for (size_t i = 0; i < x.size(); i++) if (std::fabs(p - x[i]) < 1e-14) { out[i] = 1; return; }
  double den = 0; for (size_t i = 0; i < x.size(); i++) { out[i] = w[i] / (p - x[i]); den += out[i]; }
  for (size_t i = 0; i < x.size(); i++) out[i] /= den; }
struct Line { std::vector<double> x; std::once_flag f; std::vector<double> w; std::atomic<const double*> pub{nullptr}; };
NI void viaOnce(double p, Line& l, std::span<double> o) { std::call_once(l.f, [&] { l.w = weights(l.x); }); basis(p, l.x, l.w, o); }
NI void viaAtomic(double p, Line& l, std::span<double> o) {
  const double* w = l.pub.load(std::memory_order_acquire); if (!w) std::abort(); basis(p, l.x, Sp(w, l.x.size()), o); }
struct Key { const double* d; size_t n; bool operator==(const Key&) const = default; };
struct H { size_t operator()(const Key& k) const { return (reinterpret_cast<size_t>(k.d) >> 4) * 0x9E3779B97F4A7C15ull ^ k.n; } };
struct Ent { std::vector<double> nodes; std::shared_ptr<const std::vector<double>> w; };
std::unordered_map<Key, Ent, H> M; std::shared_mutex mtx; std::mutex mx;
// Address key + content verification (an address may be reused after a line was freed)
template <class L, class Mx> NI void viaMap(double p, Sp x, std::span<double> o, Mx& mu) {
  std::shared_ptr<const std::vector<double>> w;
  { L lk(mu); auto it = M.find({x.data(), x.size()});
    if (it != M.end() && !std::memcmp(it->second.nodes.data(), x.data(), x.size_bytes())) w = it->second.w; }
  if (!w) std::abort(); basis(p, x, *w, o); }
template <class F> double ns(int T, F f) {
  size_t reps = 200000; std::vector<double> r;
  for (int k = 0; k < 7; k++) { double t0 = omp_get_wtime();
#pragma omp parallel num_threads(T)
    { std::vector<double> o(1100); for (size_t i = 0; i < reps; i++) { f(0.3141, o); asm volatile("" : : "r"(o.data()) : "memory"); } }
    r.push_back((omp_get_wtime() - t0) * 1e9 / reps); }
  std::sort(r.begin(), r.end()); return r[3]; }
int main() {
  std::vector<std::unique_ptr<Line>> ls;
  for (size_t n : {3, 7, 15, 31, 63, 255}) { auto l = std::make_unique<Line>(); for (size_t i = 0; i < n; i++) l->x.push_back((i + 1.0) / (n + 1)); l->w = weights(l->x); l->pub = l->w.data(); std::call_once(l->f, [] {});
    M[{l->x.data(), n}] = {l->x, std::make_shared<std::vector<double>>(l->w)}; ls.push_back(std::move(l)); }
  printf("threads n | resolved | once | atomic | map shared_mutex | map mutex  (ns per basisValues)\n");
  for (int T : {1, 16}) for (auto& lp : ls) { Line& l = *lp; size_t n = l.x.size();
    auto sp = [&](std::vector<double>& o) { return std::span<double>(o.data(), n); };
    printf("%2d %4zu | %7.1f | %7.1f | %7.1f | %8.1f | %8.1f\n", T, n,
      ns(T, [&](double p, auto& o) { basis(p, l.x, l.w, sp(o)); }), ns(T, [&](double p, auto& o) { viaOnce(p, l, sp(o)); }),
      ns(T, [&](double p, auto& o) { viaAtomic(p, l, sp(o)); }),
      ns(T, [&](double p, auto& o) { viaMap<std::shared_lock<std::shared_mutex>>(p, l.x, sp(o), mtx); }),
      ns(T, [&](double p, auto& o) { viaMap<std::unique_lock<std::mutex>>(p, l.x, sp(o), mx); })); } }
