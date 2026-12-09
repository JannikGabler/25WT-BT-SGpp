// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file bench.cpp
 * @brief WP-118 measurement + check program: production refinement internals (sparse keys,
 * MISet) vs. the dense-closure prototype. One case per process: bench <case> <d> [n].
 */
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_context.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_indicator.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_batch.hpp>
#include <sgpp/combigrid/grids/deltas_sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/mi_set.hpp>
#include <sgpp_combigrid.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/multiindex_vector_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/tools/combitech_coefficients/combitech_coefficients.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/refinement.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/state_reconstruction.hpp>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <functional>
#include <map>
#include <optional>
#include <random>
#include <string>
#include <vector>

#include "perf_problems.hpp"
#include "proto_engine.hpp"

using namespace sgpp::combigrid;
using misc::dim_adapt_ref::MISet;
using misc::dim_adapt_ref::SparseMIEntry;
using wp118::DenseClosure;
using wp118::ProtoCriteria;
using wp118::ProtoEngine;

namespace {

/// The synthetic indicator of perf_dim_adapt_ref_micro.hpp (copied, production side).
class SyntheticProfitIndicator : public DimAdaptRefIndicator {
 public:
  size_t nErrorContributions() const override { return 1; }
  void computeBatch(const DimAdaptRefContext& context, const DimAdaptRefBatch& batch) override {
    for (size_t pos = 0; pos < batch.mis.size(); pos++) {
      double delta = 1.0, newPoints = 1.0;
      for (const SparseMIEntry& e :
           context.getMISet().entries(static_cast<uint32_t>(batch.mis[pos]))) {
        delta *= std::pow(0.25, static_cast<double>(e.lvl) - 1.0) / static_cast<double>(e.dim + 1);
        newPoints *= static_cast<double>(nNodes(e.lvl) - nNodes(e.lvl - 1));
      }
      batch.rankingValues[pos] = delta / newPoints;
      batch.errorContributions[pos] = delta;
    }
  }

 private:
  static double nNodes(const LvlType lvl) {
    return lvl == 0 ? 1.0 : static_cast<double>((size_t{2} << lvl) + 1);
  }
};

void configure(SGGenInstr& g, size_t d) {
  g.setNodeFamily(getClenshawCurtisNodes());
  g.setLvl2GPCntFunc(doublingLvl2GPCntFunction);
  g.setBoundaryLevelOffset(1);
  g.setDomain(HyperCubeArea(d, {0.0, 1.0}));
}

CompleteSGGenInstr rootInstr(size_t d, LvlType L = 0) {
  CompleteSGGenInstr g(L, d);
  configure(g, d);
  return g;
}

/// Sizes: d >= 10 as WP-103 / WP-105; low d bounded by maxLevel (node lines stay small).
size_t defaultN(size_t d) {
  switch (d) {
    case 2: return 150;
    case 3: return 800;
    case 5: return 3000;
    case 10: return 4892;
    case 20: return 10000;
    case 50: return 17794;
    case 100: return 22033;
    default: return 5000;
  }
}
LvlType maxLevelFor(size_t d) { return d <= 5 ? 16 : std::numeric_limits<LvlType>::max(); }

DimAdaptRefCriteria prodCriteria(size_t d, size_t n) {
  DimAdaptRefCriteria c;
  c.maxBulk = 64;
  c.maxTensorGrids = n - 1;
  if (d <= 5) c.maxLevel = {maxLevelFor(d)};
  return c;
}
ProtoCriteria protoCriteria(size_t d, size_t n) {
  ProtoCriteria c;
  c.maxBulk = 64;
  c.maxTensorGrids = n - 1;
  c.maxLevel = maxLevelFor(d);
  return c;
}

double seconds(const std::function<void()>& f) {
  const auto t0 = std::chrono::steady_clock::now();
  f();
  return std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
}

/// Runs @p f reps times (after one warm-up); prints min / median per item.
void timeIt(const std::string& name, size_t d, double items, int reps,
            const std::function<void()>& f) {
  f();
  std::vector<double> t;
  for (int r = 0; r < reps; r++) t.push_back(seconds(f));
  std::ranges::sort(t);
  std::printf("%-28s d=%-3zu items=%-8.0f median=%10.4f ms  min=%10.4f ms  per-item=%8.1f ns\n",
              name.c_str(), d, items, 1e3 * t[t.size() / 2], 1e3 * t.front(),
              1e9 * t[t.size() / 2] / items);
}

/// The final grid of the synthetic run (SparseGrid, non-zero coefficients).
std::pair<LvlMIVec, std::vector<CTCoeffType>> finalSet(size_t d, size_t n, bool whole) {
  const SparseGrid root(rootInstr(d));
  SyntheticProfitIndicator ind;
  return tools::dim_adapt_ref::refine(root, whole, ind, prodCriteria(d, n)).tensorGrids;
}

std::map<std::vector<LvlType>, CTCoeffType> asMap(const std::pair<LvlMIVec, std::vector<CTCoeffType>>& s) {
  std::map<std::vector<LvlType>, CTCoeffType> m;
  for (size_t i = 0; i < s.first.size(); i++)
    m[std::vector<LvlType>(s.first[i].data(), s.first[i].data() + s.first.nDim())] = s.second[i];
  return m;
}

class AssignableSG : public SparseGrid {
 public:
  using SparseGrid::SparseGrid;
  explicit AssignableSG(size_t d) : SparseGrid(rootInstr(d)) {}
  void assign(std::pair<LvlMIVec, std::vector<CTCoeffType>> mis) { assignTensorGrids(std::move(mis)); }
};

// ---------------------------------------------------------------------------------- checks

int failures = 0;
void expect(bool ok, const std::string& what) {
  std::printf("  %s %s\n", ok ? "OK  " : "FAIL", what.c_str());
  failures += !ok;
}

/// Proto vs. production on one start grid and criteria (whole closure with coefficients).
void checkOne(const std::string& label, const SparseGrid& start, const DimAdaptRefCriteria& pc,
              const ProtoCriteria& qc) {
  SyntheticProfitIndicator ind;
  const auto prod = tools::dim_adapt_ref::refine(start, false, ind, pc);
  for (const bool fwd : {false, true}) {
    ProtoEngine e(start, qc, fwd);
    e.reconstruct();
    e.run();
    const auto proto = e.tensorGrids(true);
    const auto coeffs = tools::computeCTCoeffs(proto.first);
    expect(asMap(prod.tensorGrids) == asMap(e.tensorGrids(false)) &&
               std::ranges::equal(coeffs, proto.second),
           label + (fwd ? " (fwd lookups)" : "") + ": set + coefficients == production, == computeCTCoeffs (" +
               std::to_string(proto.first.size()) + " MIs)");
  }
}

void runChecks() {
  for (const size_t d : {1, 2, 3, 5, 10, 50}) {
    const size_t n = d == 1 ? 10 : std::min<size_t>(defaultN(d), 3000);
    DimAdaptRefCriteria pc = prodCriteria(d, n);
    ProtoCriteria qc = protoCriteria(d, n);
    if (d == 1) pc.maxLevel = {8}, qc.maxLevel = 8;
    const SparseGrid root(rootInstr(d));
    checkOne("root d" + std::to_string(d), root, pc, qc);
    // budgets / bulk variants
    DimAdaptRefCriteria pe = pc;
    ProtoCriteria qe = qc;
    pe.maxEvaluations = qe.maxEvaluations = 20000;
    pe.maxTensorGrids = qe.maxTensorGrids = std::numeric_limits<size_t>::max();
    pe.maxLevel = {6};
    qe.maxLevel = 6;
    checkOne("root d" + std::to_string(d) + " maxEvaluations + maxLevel 6", root, pe, qe);
    DimAdaptRefCriteria pb = pc;
    ProtoCriteria qb = qc;
    pb.bulkThreshold = qb.bulkThreshold = 1.0;
    pb.maxBulk = qb.maxBulk = 1;
    pb.maxTensorGrids = qb.maxTensorGrids = 200;
    checkOne("root d" + std::to_string(d) + " theta 1 maxBulk 1", root, pb, qb);
    // from a complete grid (reconstruction of a SparseGrid: closure incl. c = 0 MIs)
    if (d >= 2 && d <= 10) {
      const SparseGrid complete(rootInstr(d, 3));
      checkOne("complete L3 d" + std::to_string(d), complete, pc, qc);
    }
  }
  // MIVec start (non-trivial closure): random anisotropic set
  {
    const size_t d = 6;
    std::mt19937 rng(7);
    LvlMIVec gens(d, 0);
    for (int i = 0; i < 20; i++) {
      LvlMI mi(d);
      for (size_t k = 0; k < d; k++) mi[k] = rng() % 4;
      gens.push_back(mi);
    }
    MIVecSGGenInstr g(gens);
    configure(g, d);
    const SparseGrid sg(g);
    checkOne("MIVec d6", sg, prodCriteria(d, 1500), protoCriteria(d, 1500));
  }
  // closureOf (reconstruction) == production reconstructState
  for (const size_t d : {2, 10, 50, 100}) {
    const size_t n = defaultN(d);
    const auto nz = finalSet(d, n, false);
    AssignableSG grid(d);
    grid.assign(nz);
    MISet set(d);
    std::vector<uint8_t> maxProd;
    tools::dim_adapt_ref::reconstructState(grid, false, set, maxProd);
    DenseClosure dc(d);
    std::vector<CTCoeffType> coeffs;
    std::vector<uint8_t> maxProto;
    wp118::closureOf(grid.getLevels(), grid.getCoefficients(), dc, coeffs, maxProto);
    bool same = set.size() == dc.size();
    for (uint32_t i = 0; same && i < dc.size(); i++) {
      const uint32_t j = set.findDense(dc.levels(i));
      same = j != MISet::NONE && set.coefficient(j) == coeffs[i] && maxProd[j] == maxProto[i];
    }
    expect(same, "closureOf == reconstructState d" + std::to_string(d) + " (" +
                     std::to_string(dc.size()) + " MIs)");
  }
}

// ---------------------------------------------------------------------------- measurements

void engineCase(const std::string& kind, size_t d, size_t n, int reps) {
  const SparseGrid root(rootInstr(d));
  if (kind == "engine_prod") {
    SyntheticProfitIndicator ind;
    double ind_s = 0;
    size_t nMI = 0;
    timeIt(kind, d, double(n), reps, [&]() {
      const auto r = tools::dim_adapt_ref::refine(root, false, ind, prodCriteria(d, n));
      ind_s = r.statistics.indicatorSeconds;
      nMI = r.statistics.nMI;
    });
    std::printf("  nMI=%zu indicator=%.3f ms (last run)\n", nMI, 1e3 * ind_s);
  } else {
    const bool fwd = kind == "engine_proto_fwd";
    double ind_s = 0;
    timeIt(kind, d, double(n), reps, [&]() {
      ProtoEngine e(root, protoCriteria(d, n), fwd);
      e.reconstruct();
      e.run();
      const auto r = e.tensorGrids(false);
      ind_s = e.times().indicatorSeconds;
      if (r.second.empty()) std::abort();
    });
    std::printf("  indicator=%.3f ms (last run)\n", 1e3 * ind_s);
  }
}

/// Per call on the final grid: reconstruction (prod / proto), a call adding nothing (prod /
/// proto reconstruct / proto kept state).
void perCallCase(const std::string& kind, size_t d, size_t n, int reps) {
  AssignableSG grid(d);
  grid.assign(finalSet(d, n, false));
  if (kind == "recon_prod") {
    timeIt(kind, d, double(n), reps, [&]() {
      MISet set(d);
      std::vector<uint8_t> isMax;
      tools::dim_adapt_ref::reconstructState(grid, false, set, isMax);
    });
  } else if (kind == "recon_proto") {
    timeIt(kind, d, double(n), reps, [&]() {
      DenseClosure dc(d);
      std::vector<CTCoeffType> c;
      std::vector<uint8_t> isMax;
      wp118::closureOf(grid.getLevels(), grid.getCoefficients(), dc, c, isMax);
    });
  } else if (kind == "call0_prod") {
    SyntheticProfitIndicator ind;
    DimAdaptRefCriteria c = prodCriteria(d, n);
    c.maxTensorGrids = 0;
    timeIt(kind, d, double(n), reps, [&]() {
      const auto r = tools::dim_adapt_ref::refine(grid, false, ind, c);
      if (r.tensorGrids.second.empty()) std::abort();
    });
  } else if (kind == "call0_proto" || kind == "call0_kept") {
    ProtoCriteria c = protoCriteria(d, n);
    c.maxTensorGrids = 0;
    // call0_kept: the first engine stays alive and holds the node lines (as a kept state that
    // includes its node handler would); call0_proto: nothing holds them, as in production.
    std::optional<ProtoEngine> first;
    wp118::ProtoState kept(d);
    if (kind == "call0_kept") {
      first.emplace(grid, c, false);
      first->reconstruct();
      kept = std::move(first->run());
    }
    timeIt(kind, d, double(n), reps, [&]() {
      ProtoEngine e(grid, c, false);
      if (kind == "call0_kept") {
        e.adopt(std::move(kept));
      } else {
        e.reconstruct();
      }
      auto& st = e.run();
      const auto r = e.tensorGrids(false);
      if (kind == "call0_kept") kept = std::move(st);
      if (r.second.empty()) std::abort();
    });
  }
}

/// Insertion with incremental coefficients and neighbour lookups (refinement order).
void setCase(const std::string& kind, size_t d, size_t n, int reps) {
  const LvlMIVec order = finalSet(d, n, true).first;  // engine order: root first
  std::vector<std::vector<SparseMIEntry>> keys;
  for (size_t i = 0; i < order.size(); i++) {
    std::vector<SparseMIEntry> k;
    for (size_t j = 0; j < d; j++)
      if (order[i][j] != 0) k.push_back({uint32_t(j), order[i][j]});
    keys.push_back(k);
  }
  if (kind == "insert_prod") {
    timeIt(kind, d, double(order.size()), reps, [&]() {
      MISet set(d);
      for (const auto& k : keys) set.insert(k, misc::dim_adapt_ref::MIKeyIndex::hashOf(k));
    });
  } else if (kind == "insert_proto") {
    timeIt(kind, d, double(order.size()), reps, [&]() {
      DenseClosure dc(d);
      std::vector<CTCoeffType> c;
      std::vector<LvlType> probe;
      std::vector<uint32_t> supp;
      for (size_t i = 0; i < order.size(); i++) {
        const uint32_t j = dc.insert(order[i].data(), DenseClosure::hashOf(order[i].data(), d));
        c.push_back(0);
        wp118::addCTIncrement(dc, j, c, probe, supp);
      }
    });
  } else if (kind == "nbr_prod" || kind == "nbr_proto") {
    MISet set(d);
    DenseClosure dc(d);
    size_t nLookups = 0;
    for (size_t i = 0; i < order.size(); i++) {
      set.insert(keys[i], misc::dim_adapt_ref::MIKeyIndex::hashOf(keys[i]));
      dc.insert(order[i].data(), DenseClosure::hashOf(order[i].data(), d));
      nLookups += d + keys[i].size();
    }
    size_t found = 0;
    timeIt(kind + "(fwd all d + bwd nnz)", d, double(nLookups), reps, [&]() {
      for (uint32_t idx = 0; idx < order.size(); idx++) {
        if (kind == "nbr_prod") {
          const LvlMIView l = set.levels(idx);
          for (uint32_t k = 0; k < d; k++) found += set.findNeighbour(idx, k, l[k] + 1) != MISet::NONE;
          for (const SparseMIEntry& e : set.entries(idx))
            found += set.findNeighbour(idx, e.dim, e.lvl - 1) != MISet::NONE;
        } else {
          const LvlType* l = dc.data(idx);
          for (uint32_t k = 0; k < d; k++) found += dc.findNeighbour(idx, k, l[k] + 1) != DenseClosure::NONE;
          for (uint32_t k = 0; k < d; k++)
            if (l[k] != 0) found += dc.findNeighbour(idx, k, l[k] - 1) != DenseClosure::NONE;
        }
      }
    });
    std::printf("  found=%zu\n", found);
  }
}

/// Eager index cost on judged generation grids vs. their construction.
void genCase(const std::string& which, int reps) {
  std::unique_ptr<SGGenInstr> g;
  LvlMIVec gens(1, 0);
  const bool dsg = which.find("dsg") != std::string::npos;
  size_t d = 0;
  // as micro/gen/mivec_*: perf::anisotropicMIs(d, n, S, 2000 + d)
  auto mivec = [&](size_t dd, LvlType S, size_t nGen) {
    d = dd;
    gens = perf::anisotropicMIs(d, nGen, S, 2000 + d);
    g = std::make_unique<MIVecSGGenInstr>(gens);
  };
  // node family / boundary offset as the micro/gen cases
  std::string nodes = "cc";
  LvlType offset = 1;
  if (which == "sg_d20_L5") d = 20, g = std::make_unique<CompleteSGGenInstr>(5, 20);
  else if (which == "sg_d10_L7") d = 10, nodes = "equi", g = std::make_unique<CompleteSGGenInstr>(7, 10);
  else if (which == "sg_d5_L10") d = 5, nodes = "equi", offset = 0, g = std::make_unique<CompleteSGGenInstr>(10, 5);
  else if (which == "sg_d2_L20") d = 2, offset = 0, g = std::make_unique<CompleteSGGenInstr>(20, 2);
  else if (which == "dsg_d20_L6") d = 20, nodes = "equi", g = std::make_unique<CompleteSGGenInstr>(6, 20);
  else if (which == "dsg_d15_L7") d = 15, nodes = "equi", g = std::make_unique<CompleteSGGenInstr>(7, 15);
  else if (which == "dsg_d3_L16") d = 3, nodes = "equi", offset = 0, g = std::make_unique<CompleteSGGenInstr>(16, 3);
  else if (which == "mivec_sg_d10_S12") mivec(10, 12, 1000);
  else if (which == "mivec_dsg_d10_S12") mivec(10, 12, 1000);
  else if (which == "mivec_dsg_d20_S10") mivec(20, 10, 300);
  else { std::printf("unknown gen case\n"); std::exit(2); }
  configure(*g, d);
  g->setBoundaryLevelOffset(offset);
  if (nodes == "equi") g->setNodeFamily(getEquidistantNodes());
  std::unique_ptr<SparseGridBase> grid;
  timeIt("construct/" + which, d, 1, reps, [&]() {
    if (dsg) grid = std::make_unique<DeltasSparseGrid>(*g);
    else grid = std::make_unique<SparseGrid>(*g);
  });
  const double n = double(grid->nTG());
  std::printf("  nTG=%zu\n", grid->nTG());
  if (dsg) {
    timeIt("dense_index/" + which, d, n, reps, [&]() {
      DenseClosure dc(d);
      dc.reserve(grid->nTG());
      const LvlMIVec& L = grid->getLevels();
      for (size_t i = 0; i < L.size(); i++) dc.insert(L.data() + i * d, DenseClosure::hashOf(L.data() + i * d, d));
    });
    timeIt("sparse_index/" + which, d, n, reps, [&]() {
      MISet set(d);
      std::vector<uint8_t> isMax;
      tools::dim_adapt_ref::reconstructState(*grid, true, set, isMax);
    });
  } else {
    timeIt("dense_closure/" + which, d, n, reps, [&]() {
      DenseClosure dc(d);
      std::vector<CTCoeffType> c;
      std::vector<uint8_t> isMax;
      wp118::closureOf(grid->getLevels(), grid->getCoefficients(), dc, c, isMax);
    });
    timeIt("sparse_closure/" + which, d, n, reps, [&]() {
      MISet set(d);
      std::vector<uint8_t> isMax;
      tools::dim_adapt_ref::reconstructState(*grid, false, set, isMax);
    });
  }
}

/// computeCTCoeffs (MIVecLookup, d sweeps) vs. dense hash set + incremental coefficients on the
/// downwards closure of the micro/gen MIVec sets (colex order: backward neighbours come first).
void ctCoeffCase(size_t d, size_t nGen, LvlType S, int reps) {
  const LvlMIVec closure = perf::anisotropicMIs(d, nGen, S, 2000 + d).downwardsClosure();
  std::vector<CTCoeffType> ref;
  timeIt("computeCTCoeffs", d, double(closure.size()), reps,
         [&]() { ref = tools::computeCTCoeffs(closure); });
  std::vector<CTCoeffType> c;
  timeIt("hashset_incremental", d, double(closure.size()), reps, [&]() {
    DenseClosure dc(d);
    dc.reserve(closure.size());
    c.clear();
    std::vector<LvlType> probe;
    std::vector<uint32_t> supp;
    for (size_t i = 0; i < closure.size(); i++) {
      const LvlType* mi = closure.data() + i * d;
      const uint32_t j = dc.insert(mi, DenseClosure::hashOf(mi, d));
      c.push_back(0);
      wp118::addCTIncrement(dc, j, c, probe, supp);
    }
  });
  // d forward lookups per MI (the structure of computeCTCoeffs) on the hash set
  std::vector<CTCoeffType> c2;
  timeIt("hashset_sweeps", d, double(closure.size()), reps, [&]() {
    DenseClosure dc(d);
    dc.reserve(closure.size());
    for (size_t i = 0; i < closure.size(); i++)
      dc.insert(closure.data() + i * d, DenseClosure::hashOf(closure.data() + i * d, d));
    std::vector<CTCoeffType> cur(closure.size(), 1), next(closure.size());
    for (size_t k = 0; k < d; k++) {
      for (uint32_t i = 0; i < closure.size(); i++) {
        const uint32_t s = dc.findNeighbour(i, k, dc.data(i)[k] + 1);
        next[i] = s == DenseClosure::NONE ? cur[i] : cur[i] - cur[s];
      }
      cur.swap(next);
    }
    c2 = cur;
  });
  std::printf("  closure=%zu equal(incremental)=%d equal(sweeps)=%d\n", closure.size(),
              int(ref == c), int(ref == c2));
}

}  // namespace

int main(int argc, char** argv) {
  if (argc < 2) return 2;
  const std::string kind = argv[1];
  if (kind == "check") {
    runChecks();
    std::printf("%s (%d failures)\n", failures == 0 ? "ALL OK" : "FAILURES", failures);
    return failures != 0;
  }
  if (kind == "ctcoeffs") {
    ctCoeffCase(std::strtoul(argv[2], nullptr, 10), std::strtoul(argv[3], nullptr, 10),
                LvlType(std::atoi(argv[4])), 11);
    return 0;
  }
  if (kind == "gen") {
    genCase(argv[2], argc > 3 ? std::atoi(argv[3]) : 11);
    return 0;
  }
  const size_t d = std::strtoul(argv[2], nullptr, 10);
  const size_t n = argc > 3 ? std::strtoul(argv[3], nullptr, 10) : defaultN(d);
  const int reps = argc > 4 ? std::atoi(argv[4]) : 11;
  if (kind.rfind("engine", 0) == 0) engineCase(kind, d, n, reps);
  else if (kind.rfind("recon", 0) == 0 || kind.rfind("call0", 0) == 0) perCallCase(kind, d, n, reps);
  else setCase(kind, d, n, reps);
  return 0;
}
