// WP-110 prototype: error of the combination interpolant vs. points for one indicator.
// Usage: run_error <func> <d> <nodes> <offset|none> <mode> <budget> [maxLevel] [seed]
// mode: quad | surpmax | surprms | surpl2 | pmax<P> | prms<P> | kmax<P> | krms<P> (Kronecker points) | xmax<P> | xrms<P>
//       (exact increments by the backward box); suffix "+n": times 1 / new points.
#include <cstdio>
#include <iostream>

#include "proto_tools.hpp"
using namespace proto;  // NOLINT

struct Gain : DimAdaptRefIndicator {
  const SourceFunc& f;
  std::string kind;
  bool isMax, surplus = false, exact = false;
  std::optional<PointTables> tab;
  SurplusTables st;
  std::map<Key, double> val;
  std::map<Key, std::vector<double>> rec;

  Gain(const SourceFunc& f_, const std::string& mode, size_t d, uint64_t seed) : f(f_), kind(mode) {
    if (mode.starts_with("surp")) { surplus = true; isMax = mode == "surpmax"; return; }
    exact = mode[0] == 'x';
    isMax = mode.substr(1, 3) == "max";
    tab.emplace(points(std::stoul(mode.substr(4)), d, seed, mode[0] == 'k'), d, !exact);
  }
  size_t nErrorContributions() const override { return 1; }
  double reduce(const std::vector<double>& v) const {
    double m = 0, s = 0;
    for (double x : v) { m = std::max(m, std::abs(x)); s += x * x; }
    return isMax ? m : std::sqrt(s / static_cast<double>(v.size()));
  }
  void beginRefinement(const DimAdaptRefContext& c) override {
    if (exact) for (size_t i = 0; i < c.closure.size(); i++) record(c, i);
  }
  const std::vector<double>& record(const DimAdaptRefContext& c, size_t i) {
    tab->extend(c.coreAttributes, c.nodeHandler);
    auto [it, isNew] = rec.try_emplace(toMI(c.closure.getMI(i)));
    if (isNew) { it->second.resize(tab->P); multiPointSum(f, c.getDomainTensorGrid(i), *tab, it->second); }
    return it->second;
  }
  double compute(const DimAdaptRefContext& c, size_t i) {
    if (surplus) {
      st.extend(c.coreAttributes, c.nodeHandler);
      const Norms n = surplusNorms(f, c.getDomainTensorGrid(i), st);
      return kind == "surpmax" ? n.max : kind == "surprms" ? n.rms : n.l2w;
    }
    std::vector<double> v(tab->P);
    if (!exact) {
      tab->extend(c.coreAttributes, c.nodeHandler);
      multiPointSum(f, c.getDomainTensorGrid(i), *tab, v);
      return reduce(v);
    }
    record(c, i);
    std::vector<LvlType> probe(c.closure.nDim());
    std::vector<tools::numerics::CompensatedSum<double>> s(tab->P);
    tools::mi::forEachInBackwardBox(c.closure, i, probe, [&](size_t j, int sign) {
      const auto& r = rec.at(toMI(c.closure.getMI(j)));
      for (size_t p = 0; p < tab->P; p++) s[p].add(sign * r[p]);
    });
    for (size_t p = 0; p < tab->P; p++) v[p] = s[p].value();
    return reduce(v);
  }
  void computeBatch(const DimAdaptRefContext& c, const DimAdaptRefBatch& b) override {
    for (size_t pos = 0; pos < b.mis.size(); pos++) {
      auto [it, isNew] = val.try_emplace(toMI(c.closure.getMI(b.mis[pos])));
      if (isNew) it->second = compute(c, b.mis[pos]);
      b.rankingValues[pos] = b.errorContributions[pos] = it->second;
    }
  }
};

/// Error of the combination interpolant at V validation points (I_l f of every multi-index once).
struct Validation {
  PointTables tab;
  std::vector<double> fv;
  std::map<Key, std::vector<double>> rec;
  misc::dim_adapt_ref::NewNodeCounts counts;
  Validation(const SourceFunc& f, size_t V, size_t d) : tab(points(V, d, 987654321), d, false) {
    DataVector x(d);
    for (size_t p = 0; p < V; p++) { for (size_t k = 0; k < d; k++) x[k] = tab.pts[p * d + k]; fv.push_back(f.evaluate(x)); }
  }
  struct Result { double max = 0, rms = 0; size_t distinct = 0, requested = 0; };
  Result check(const SourceFunc& f, const SparseGrid& g) {
    const auto& nh = g.getSGNodeHandler();
    const auto& cl = g.getCTCoeffMIClosure();
    tab.extend(g.getCoreAttributes(), nh);
    counts.extend(nh, cl.maxLvls());
    std::vector<tools::numerics::CompensatedSum<double>> s(tab.P);
    const auto coeff = cl.getCoefficients();
    Result r;
    for (size_t i = 0; i < cl.size(); i++) {
      size_t c = 1, n = 1;
      for (size_t k = 0; k < cl.nDim(); k++) { c *= counts.count(k, cl.getMI(i)[k]); n *= nh.unitNodes(k, cl.getMI(i)[k]).size(); }
      r.distinct += c; r.requested += n;
      if (coeff[i] == 0) continue;
      auto [it, isNew] = rec.try_emplace(toMI(cl.getMI(i)));
      if (isNew) {
        it->second.resize(tab.P);
        const TensorGridView tg(cl.getMI(i), nh.firstSlotOfDim().data(), nh.domainSlots().data(), &nh);
        multiPointSum(f, tg, tab, it->second);
      }
      for (size_t p = 0; p < tab.P; p++) s[p].add(static_cast<double>(coeff[i]) * it->second[p]);
    }
    for (size_t p = 0; p < tab.P; p++) {
      const double e = std::abs(s[p].value() - fv[p]);
      r.max = std::max(r.max, e); r.rms += e * e;
    }
    r.rms = std::sqrt(r.rms / static_cast<double>(tab.P));
    return r;
  }
  double at(size_t p, const SparseGrid& g) const {  // cross-check value
    const auto& cl = g.getCTCoeffMIClosure(); const auto co = cl.getCoefficients(); double s = 0;
    for (size_t i = 0; i < cl.size(); i++) if (co[i] != 0) s += static_cast<double>(co[i]) * rec.at(toMI(cl.getMI(i)))[p];
    return s;
  }
};

int main(int argc, char** argv) {
  if (argc < 7) { std::cerr << "usage: see the file header\n"; return 2; }
  const std::string fn = argv[1], nodes = argv[3], off = argv[4];
  std::string mode = argv[5];
  const size_t d = std::stoul(argv[2]), budget = std::stoul(argv[6]);
  const LvlType maxLvl = argc > 7 ? std::stoul(argv[7]) : 8;
  const uint64_t seed = argc > 8 ? std::stoul(argv[8]) : 1;
  const bool perNew = mode.ends_with("+n");
  const std::string full = mode;
  if (perNew) mode.resize(mode.size() - 2);

  const SourceFunc f(testFunc(fn, d));
  CompleteSGGenInstr gi(0, d);
  gi.setDomain({0, 1});
  gi.setNodeFamily(nodes == "cc" ? NodeFamily(ClenshawCurtisNodes()) : nodes == "equi" ? NodeFamily(EquidistantNodes()) : NodeFamily(FirstTypeChebyshevNodes()));
  gi.setBoundaryLevelOffset(off == "none" ? std::numeric_limits<LvlType>::max() : static_cast<LvlType>(std::stoul(off)));
  SparseGrid g(gi);
  DimAdaptRefQuadGainIndicator quad(f);
  std::optional<Gain> gain;
  if (mode != "quad") gain.emplace(f, mode, d, seed);
  DimAdaptRefIndicator& base = gain ? static_cast<DimAdaptRefIndicator&>(*gain) : quad;
  DimAdaptRefNewPointsIndicator np;
  DimAdaptRefCompositeProductIndicator prod(base, np);
  Validation val(f, d >= 50 ? 500 : 1000, d);

  size_t used = 0;
  for (size_t target = std::max<size_t>(16, 4 * d); ; target *= 2) {
    const size_t t = std::min(target, budget);
    DimAdaptRefCriteria c;
    c.maxBulk = 64; c.maxLevel = {maxLvl}; c.maxEvaluations = t - used;
    const auto s = g.refine(perNew ? static_cast<DimAdaptRefIndicator&>(prod) : base, c);
    used += s.requestedPoints;
    const auto r = val.check(f, g);
    std::printf("{\"f\":\"%s\",\"d\":%zu,\"nodes\":\"%s\",\"off\":\"%s\",\"mode\":\"%s\",\"seed\":%zu,\"target\":%zu,\"mis\":%zu,"
                "\"requested\":%zu,\"distinct\":%zu,\"max\":%.4e,\"rms\":%.4e,\"est\":%.4e}\n",
                fn.c_str(), d, nodes.c_str(), off.c_str(), full.c_str(), static_cast<size_t>(seed), t, s.nMI, r.requested, r.distinct, r.max, r.rms,
                s.errorEstimate[0]);
    if (t == budget || s.stopReason == DimAdaptRefStopReason::NoCandidates) break;
  }
  // Cross-check against the library's interpolate at two validation points
  for (size_t p = 0; p < 2; p++) {
    DataVector x(d);
    for (size_t k = 0; k < d; k++) x[k] = val.tab.pts[p * d + k];
    const double lib = interpolate(f, x, g), own = val.at(p, g);
    if (std::abs(lib - own) > 1e-9 * std::max(1.0, std::abs(lib))) std::fprintf(stderr, "MISMATCH %s %s p%zu: %.17g %.17g\n", fn.c_str(), full.c_str(), p, lib, own);
  }
}
