// WP-110 prototype: refine wall time and indicator time per requested point, near-production kernels.
// Usage: run_time <func> <d> <mode: quad|p<P>|surp|lib (DimAdaptRefInterpGainIndicator)> <budget> <cheap|c1us> <plain|cached> [samples] [maxLevel] [offset]
// All with 1 / new points, maxBulk 64, cc nodes. Threads: OMP_NUM_THREADS.
#include <chrono>
#include <cstdio>
#include <iostream>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/mi_record_map.hpp>

#include "../../../../benchmarks/perf/perf_problems.hpp"
#include "proto_tools.hpp"
using namespace proto;  // NOLINT

struct Scratch {
  DataVector x;
  std::vector<size_t> dims, idx;
  std::vector<double> prod, row, out;
  Scratch(size_t d, size_t P) : x(d), dims(d), idx(d), prod((d + 1) * P), row(P), out(P) {}
};

inline void axpyRow(double* __restrict row, const double v, const double* __restrict w, size_t P) {
#pragma omp simd
  for (size_t p = 0; p < P; p++) row[p] += v * w[p];
}
inline void mulTo(double* __restrict o, const double* __restrict a, const double* __restrict b, size_t P) {
#pragma omp simd
  for (size_t p = 0; p < P; p++) o[p] = a[p] * b[p];
}

double pointGain(const SourceFunc& f, const TensorGridView& tg, const PointTables& t, Scratch& s) {
  const size_t P = t.P, d = tg.nDim();
  const auto lv = tg.getLevels();
  size_t D = 0;
  for (size_t k = 0; k < d; k++) {
    const auto x = tg.nodesInDim(k);
    s.x[k] = x[0];
    if (x.size() > 1) { s.dims[D] = k; s.idx[D++] = 0; }  // offset 1, doubling: one node = level 0, weight 1
  }
  double* const prod = s.prod.data(); double* const row = s.row.data(); double* const out = s.out.data();
  std::fill_n(prod + D * P, P, 1.0);
  std::fill_n(out, P, 0.0);
  if (D == 0) return std::abs(f.evaluate(s.x));
  const auto weights = [&](size_t q) { return t.of(s.dims[q], lv[s.dims[q]]) + s.idx[q] * P; };
  for (size_t q = D; q-- > 1;) mulTo(prod + q * P, prod + (q + 1) * P, weights(q), P);
  const auto x0 = tg.nodesInDim(s.dims[0]);
  const double* const W0 = t.of(s.dims[0], lv[s.dims[0]]);
  double& c0 = s.x[s.dims[0]];
  while (true) {
    std::fill_n(row, P, 0.0);
    for (size_t j = 0; j < x0.size(); j++) { c0 = x0[j]; axpyRow(row, f.evaluate(s.x), W0 + j * P, P); }
    const double* const w = prod + P;
#pragma omp simd
    for (size_t p = 0; p < P; p++) out[p] += w[p] * row[p];
    size_t q = 1;
    for (; q < D; q++) {
      const auto nodes = tg.nodesInDim(s.dims[q]);
      if (++s.idx[q] < nodes.size()) { s.x[s.dims[q]] = nodes[s.idx[q]]; break; }
      s.idx[q] = 0; s.x[s.dims[q]] = nodes[0];
    }
    if (q == D) break;
    for (size_t r = q + 1; r-- > 1;) mulTo(prod + r * P, prod + (r + 1) * P, weights(r), P);
  }
  double m = 0;
  for (size_t p = 0; p < P; p++) m = std::max(m, std::abs(out[p]));
  return m;
}

struct PGain : DimAdaptRefIndicator {
  const SourceFunc& f; std::optional<PointTables> tab; SurplusTables st; size_t P;
  misc::dim_adapt_ref::MIRecordMap<double> known{1}; double tableSeconds = 0;
  PGain(const SourceFunc& f_, size_t P_, size_t d) : f(f_), P(P_) { if (P) tab.emplace(points(P, d, 1, true), d, true); }
  size_t nErrorContributions() const override { return 1; }
  void computeBatch(const DimAdaptRefContext& c, const DimAdaptRefBatch& b) override {
    const auto t0 = std::chrono::steady_clock::now();
    if (P) tab->extend(c.coreAttributes, c.nodeHandler); else st.extend(c.coreAttributes, c.nodeHandler);
    tableSeconds += std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
    tools::parallel::forEachWithScratch(b.mis.size(), [&]() { return Scratch(P ? c.closure.nDim() : 0, P); },
      [&](size_t pos, Scratch& s) {
        const double* const k = known.find(c, b.mis[pos]);
        b.errorContributions[pos] = k ? *k : P ? pointGain(f, c.getDomainTensorGrid(b.mis[pos]), *tab, s)
                                      : surplusNorms(f, c.getDomainTensorGrid(b.mis[pos]), st).max;
      });
    for (size_t pos = 0; pos < b.mis.size(); pos++) known.insert(c, b.mis[pos], b.rankingValues[pos] = b.errorContributions[pos]);
  }
  void endRefinement(const DimAdaptRefContext&) override { f.finishOperatorCall(); }
};

std::vector<double> gA, gU;
double gaussF(const DataVector& x) { double s = 0; for (size_t k = 0; k < x.size(); k++) { double t = gA[k] * (x[k] - gU[k]); s += t * t; } return std::exp(-s); }
double contF(const DataVector& x) { double s = 0; for (size_t k = 0; k < x.size(); k++) s += gA[k] * std::abs(x[k] - gU[k]); return std::exp(-s); }

int main(int argc, char** argv) {
  const std::string fn = argv[1], mode = argv[3], cost = argv[5], cache = argv[6];
  const size_t d = std::stoul(argv[2]), budget = std::stoul(argv[4]);
  const int samples = argc > 7 ? std::stoi(argv[7]) : 5;
  const LvlType maxLvl = argc > 8 ? std::stoul(argv[8]) : 12, off = argc > 9 ? std::stoul(argv[9]) : 1;
  for (size_t k = 0; k < d; k++) { gA.push_back(4 / std::pow(k + 1., 1.5)); gU.push_back(0.2 + 0.6 * std::fmod(0.5 + 0.6180339887498949 * k, 1.0)); }
  using perf::expensive; using perf::CostShape;
  double (*func)(const DataVector&) = fn == "cont" ? (cost == "cheap" ? contF : expensive<contF, perf::COST_1US_ITERATIONS, CostShape::uniform>)
                                                   : (cost == "cheap" ? gaussF : expensive<gaussF, perf::COST_1US_ITERATIONS, CostShape::uniform>);
  std::vector<std::array<double, 4>> t;
  for (int i = 0; i <= samples; i++) {
    const SourceFunc plain(func); std::optional<CachedSourceFunc> cached; if (cache == "cached") cached.emplace(func);
    const SourceFunc& f = cached ? static_cast<const SourceFunc&>(*cached) : plain;
    CompleteSGGenInstr gi(0, d); gi.setDomain({0, 1}); gi.setNodeFamily(ClenshawCurtisNodes()); gi.setBoundaryLevelOffset(off);
    SparseGrid g(gi);
    DimAdaptRefQuadGainIndicator quad(f);
    PGain pg(f, mode[0] == 'p' ? std::stoul(mode.substr(1)) : 0, d);
    DimAdaptRefNewPointsIndicator np;
    DimAdaptRefInterpGainIndicator lib(f);
    DimAdaptRefCompositeProductIndicator prod(mode == "lib" ? static_cast<DimAdaptRefIndicator&>(lib) : mode == "quad" ? static_cast<DimAdaptRefIndicator&>(quad) : pg, np);
    DimAdaptRefCriteria c; c.maxBulk = 64; c.maxEvaluations = budget; c.maxLevel = {maxLvl};
    const auto t0 = std::chrono::steady_clock::now();
    const auto s = g.refine(prod, c);
    const double wall = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
    if (i > 0) t.push_back({wall, s.indicatorSeconds, static_cast<double>(s.requestedPoints), pg.tableSeconds});
    if (i == samples) {
      std::ranges::sort(t);
      const auto& m = t[t.size() / 2];
      std::printf("%-6s d%-3zu %-5s %-5s %-6s n%-8zu mis %-6zu wall %8.2f ms  indicator %8.2f ms  %7.1f ns/pt  tables %.2f ms  mem %.2f MiB\n", fn.c_str(), d, mode.c_str(),
                  cost.c_str(), cache.c_str(), s.requestedPoints, s.nMI, 1e3 * m[0], 1e3 * m[1], 1e9 * m[1] / m[2], 1e3 * m[3], s.indicatorMemoryBytes / 1048576.0);
    }
  }
}
