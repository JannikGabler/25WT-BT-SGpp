// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file order_proto.cpp
 * @brief WP-116 prototype: the same grids with different storage orders of their tensor grids
 * (through subclasses that call the protected assignTensorGrids), to measure what the order
 * changes: result bits (mode "bits") and generation / operator time (mode "time").
 *
 * Orders (applied to the tensor grids the generation instruction provides):
 * - given  : as today (population order / colex closure, DSG zero coefficients first for MIVec)
 * - lf     : the given grid's processing order (largest first by size class, small TGs below
 *            total/4096 in given order) as the storage order: its processing order is the identity
 * - lfc    : largest first by size class (same floor), ties in colex order: canonical
 * - colex  : colex order of the MIs (canonical), processing order recomputed by the grid
 * - sumlex : |l|_1 ascending, then lexicographic (dimension 0 most significant): the population
 *            order of CompleteSGGenInstr, canonical
 * - sumcolex: |l|_1 ascending, then colex (a counting sort by |l|_1 of the colex closure)
 * - lex    : lexicographic (dimension 0 most significant), no |l|_1 grouping
 * - exfl   : as exfs (exact counts above the floor first), but the tail / ties in lex order
 * - rev    : reversed given order
 * - rand   : random permutation (fixed seed)
 *
 * Usage:
 *   order_proto bits
 *   order_proto time <case> <order> <samples>   (1 warm-up + samples; prints per-sample ms)
 *   order_proto list
 */

#include <omp.h>

#include <algorithm>
#include <bit>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <functional>
#include <map>
#include <numeric>
#include <optional>
#include <random>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/constants.hpp>
#include <sgpp/combigrid/functions/source_functions/source_function.hpp>
#include <sgpp/combigrid/grids/deltas_sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/node_storage/node_storage_getter.hpp>
#include <sgpp/combigrid/operators/global_interpolation/deltas_sparse_grid_global_interpolation.hpp>
#include <sgpp/combigrid/operators/global_interpolation/global_interpolation.hpp>
#include <sgpp/combigrid/operators/linear_interpolation/deltas_sparse_grid_linear_interpolation.hpp>
#include <sgpp/combigrid/operators/linear_interpolation/linear_interpolation.hpp>
#include <sgpp/combigrid/operators/quadrature/deltas_sparse_grid_quadrature.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/multiindex_vector_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/tools/sparse_grid/tensor_grid_processing_order.hpp>
#include <string>
#include <utility>
#include <vector>

#include "../../../../benchmarks/perf/perf_problems.hpp"

using namespace sgpp::combigrid;  // NOLINT (prototype)
using sgpp::base::DataVector;
using MIs = std::pair<LvlMIVec, std::vector<CTCoeffType>>;

namespace {

class OrderedSG : public SparseGrid {
 public:
  OrderedSG(const SGCoreAttributes& attrs, MIs mis) : SparseGrid(attrs, getGlobalNodeStorage()) {
    SparseGrid::assignTensorGrids(std::move(mis));
  }
};

class OrderedDSG : public DeltasSparseGrid {
 public:
  OrderedDSG(const SGCoreAttributes& attrs, MIs mis)
      : DeltasSparseGrid(attrs, getGlobalNodeStorage()) {
    DeltasSparseGrid::assignTensorGrids(std::move(mis));
  }
};

MIs permuted(const MIs& in, const std::vector<size_t>& perm) {
  const size_t nDim = in.first.nDim();
  MIs out{LvlMIVec(nDim, perm.size()), std::vector<CTCoeffType>(perm.size())};
  for (size_t i = 0; i < perm.size(); i++) {
    for (size_t k = 0; k < nDim; k++) out.first(i, k) = in.first(perm[i], k);
    out.second[i] = in.second[perm[i]];
  }
  return out;
}

bool colexLess(const LvlMIVec& v, size_t a, size_t b) {
  for (size_t k = v.nDim(); k-- > 0;) {
    if (v(a, k) != v(b, k)) return v(a, k) < v(b, k);
  }
  return false;
}

bool lexLess(const LvlMIVec& v, size_t a, size_t b) {
  for (size_t k = 0; k < v.nDim(); k++) {
    if (v(a, k) != v(b, k)) return v(a, k) < v(b, k);
  }
  return false;
}

/// Size classes of the tensor grids of @p mis on @p grid's nodes (counts from the grid).
template <typename Grid>
std::vector<tools::sparse_grid::SizeClassType> sizeClasses(const Grid& grid, size_t& total) {
  std::vector<tools::sparse_grid::SizeClassType> cls(grid.nTG());
  total = 0;
  for (size_t i = 0; i < grid.nTG(); i++) {
    const size_t n = grid.getDomainTensorGrid(i).tensorGrid.nGP();
    cls[i] = tools::sparse_grid::sizeClassOf(n);
    total += n;
  }
  return cls;
}

/// Permutation of the given order for @p order (see the file documentation).
template <typename Grid>
std::vector<size_t> orderPerm(const std::string& order, const Grid& given, const MIs& mis) {
  const size_t n = given.nTG();
  std::vector<size_t> perm(n);
  std::iota(perm.begin(), perm.end(), size_t{0});
  if (order == "given") return perm;
  if (order == "lf") {
    const auto po = given.getTGProcessingOrder();
    return {po.begin(), po.end()};
  }
  if (order == "rev") {
    std::reverse(perm.begin(), perm.end());
    return perm;
  }
  if (order == "rand") {
    std::mt19937_64 rng(42);
    std::shuffle(perm.begin(), perm.end(), rng);
    return perm;
  }
  if (order == "colex") {
    std::stable_sort(perm.begin(), perm.end(),
                     [&](size_t a, size_t b) { return colexLess(mis.first, a, b); });
    return perm;
  }
  if (order == "sumlex" || order == "sumcolex") {
    const bool lex = order == "sumlex";
    std::vector<size_t> sums(n, 0);
    for (size_t i = 0; i < n; i++) {
      for (size_t k = 0; k < mis.first.nDim(); k++) sums[i] += mis.first(i, k);
    }
    std::stable_sort(perm.begin(), perm.end(), [&](size_t a, size_t b) {
      if (sums[a] != sums[b]) return sums[a] < sums[b];
      return lex ? lexLess(mis.first, a, b) : colexLess(mis.first, a, b);
    });
    return perm;
  }
  if (order == "lex") {
    std::stable_sort(perm.begin(), perm.end(),
                     [&](size_t a, size_t b) { return lexLess(mis.first, a, b); });
    return perm;
  }
  if (order == "lfs" || order == "exs" || order == "exfs" || order == "exfl") {
    // Canonical largest-first orders (independent of the input order), ties in sum-lex:
    // lfs = size classes with the floor (today's classes), exs = exact point counts without a
    // floor, exfs = exact point counts above the floor, the tail (below total/4096) in sum-lex.
    size_t total = 0;
    std::vector<tools::sparse_grid::SizeClassType> cls = sizeClasses(given, total);
    std::vector<size_t> key(n), sums(n, 0);
    const size_t floorPts = total / constants::sparse_grid_storage::SMALL_TG_POINT_SHARE_DIVISOR;
    const auto floorCls = tools::sparse_grid::sizeClassOf(floorPts);
    for (size_t i = 0; i < n; i++) {
      const size_t nGP = given.getDomainTensorGrid(i).tensorGrid.nGP();
      key[i] = order == "lfs"   ? std::max(cls[i], floorCls)
               : order == "exs" ? nGP
                                : (nGP >= floorPts ? nGP : 0);
      for (size_t k = 0; k < mis.first.nDim(); k++) sums[i] += mis.first(i, k);
    }
    std::sort(perm.begin(), perm.end(), [&](size_t a, size_t b) {
      if (key[a] != key[b]) return key[a] > key[b];
      if (order != "exfl" && sums[a] != sums[b]) return sums[a] < sums[b];
      return lexLess(mis.first, a, b);
    });
    return perm;
  }
  if (order == "lfc") {
    size_t total = 0;
    auto cls = sizeClasses(given, total);
    const auto floor = tools::sparse_grid::sizeClassOf(
        total / constants::sparse_grid_storage::SMALL_TG_POINT_SHARE_DIVISOR);
    for (auto& c : cls) c = std::max(c, floor);
    std::stable_sort(perm.begin(), perm.end(), [&](size_t a, size_t b) {
      if (cls[a] != cls[b]) return cls[a] > cls[b];
      return colexLess(mis.first, a, b);
    });
    return perm;
  }
  throw std::invalid_argument("unknown order " + order);
}

/*******************************************************************************
Cases (e2e-like)
*******************************************************************************/

struct Case {
  std::string op;    // quad, interp, interplin
  bool dsg;
  std::string nodes;
  LvlType b;
  size_t d;
  LvlType L;         // complete: max level; mivec: max sum
  size_t nMI;        // 0 = complete
  size_t nPoints;    // interpolation
  std::string integrand;  // exp, uq, cos
};

std::map<std::string, Case> cases() {
  return {
      {"quad/sg/equi-exp/b1/d15/L6", {"quad", false, "equi", 1, 15, 6, 0, 0, "exp"}},
      {"quad/sg/equi-exp/b1/d20/L5", {"quad", false, "equi", 1, 20, 5, 0, 0, "exp"}},
      {"quad/sg/equi-exp/b0/d5/L10", {"quad", false, "equi", 0, 5, 10, 0, 0, "exp"}},
      {"quad/sg/cc-uq/b0/d2/L20", {"quad", false, "cc", 0, 2, 20, 0, 0, "uq"}},
      {"quad/sg/cc-uq/b0/d10/L4", {"quad", false, "cc", 0, 10, 4, 0, 0, "uq"}},
      {"quad/dsg/equi-exp/b1/d20/L6", {"quad", true, "equi", 1, 20, 6, 0, 0, "exp"}},
      {"quad/dsg/equi-exp/b1/d15/L7", {"quad", true, "equi", 1, 15, 7, 0, 0, "exp"}},
      {"quad/dsg/equi-exp/b0/d3/L16", {"quad", true, "equi", 0, 3, 16, 0, 0, "exp"}},
      {"quad/dsg/equi-exp/b0/d7/L10", {"quad", true, "equi", 0, 7, 10, 0, 0, "exp"}},
      {"mivec/sg/cc-exp/b1/d15/S10/n300", {"quad", false, "cc", 1, 15, 10, 300, 0, "exp"}},
      {"mivec/sg/cc-exp/b1/d10/S12/n1000", {"quad", false, "cc", 1, 10, 12, 1000, 0, "exp"}},
      {"mivec/dsg/cc-exp/b1/d15/S10/n300", {"quad", true, "cc", 1, 15, 10, 300, 0, "exp"}},
      {"mivec/dsg/cc-exp/b1/d10/S12/n1000", {"quad", true, "cc", 1, 10, 12, 1000, 0, "exp"}},
      {"mivec/dsg/cc-exp/b1/d20/S10/n300", {"quad", true, "cc", 1, 20, 10, 300, 0, "exp"}},
      {"quad/sg/equi-exp/b1/d10/L7", {"quad", false, "equi", 1, 10, 7, 0, 0, "exp"}},
      {"interp/sg/cc/b0/d2/L12/p64", {"interp", false, "cc", 0, 2, 12, 0, 64, "cos"}},
      {"interp/sg/cc/b0/d5/L6/p64", {"interp", false, "cc", 0, 5, 6, 0, 64, "cos"}},
      {"interp/dsg/cc/b0/d5/L6/p64", {"interp", true, "cc", 0, 5, 6, 0, 64, "cos"}},
      {"interp/dsg/cc/b0/d2/L12/p64", {"interp", true, "cc", 0, 2, 12, 0, 64, "cos"}},
      {"interplin/sg/equi/b1/d2/L16/p16384", {"interplin", false, "equi", 1, 2, 16, 0, 16384, "cos"}},
      {"interplin/sg/equi/b1/d10/L5/p32", {"interplin", false, "equi", 1, 10, 5, 0, 32, "cos"}},
      {"interplin/dsg/equi/b1/d5/L8/p1024", {"interplin", true, "equi", 1, 5, 8, 0, 1024, "cos"}},
  };
}

struct Problem {
  std::optional<CompleteSGGenInstr> complete;
  std::optional<LvlMIVec> miVec;
  std::optional<MIVecSGGenInstr> mivec;
  const SGGenInstr& instr() const {
    return complete ? static_cast<const SGGenInstr&>(*complete) : *mivec;
  }
};

void makeProblem(const Case& c, Problem& p) {
  const HyperCubeArea domain =
      c.op == "quad" ? perf::unitDomain(c.d) : perf::shiftedDomain(c.d);
  if (c.nMI == 0) {
    p.complete.emplace(c.L, c.d);
    perf::configure(*p.complete, c.nodes, c.b, domain);
  } else {
    p.miVec.emplace(perf::anisotropicMIs(c.d, c.nMI, c.L, 2000 + c.d));
    p.mivec.emplace(*p.miVec);
    perf::configure(*p.mivec, c.nodes, c.b, domain);
  }
}

double (*integrandOf(const std::string& name))(const DataVector&) {
  if (name == "exp") return perf::expSum;
  if (name == "uq") return perf::uqIntegrand;
  return perf::cosProd;
}

template <typename Grid>
double runOperator(const Case& c, const SourceFunc& f, const Grid& grid,
                   const std::vector<DataVector>& points) {
  if (c.op == "quad") return quadrature(f, grid);
  double sum = 0.0;
  for (const DataVector& x : points) {
    sum += c.op == "interp" ? interpolate(f, x, grid) : interpolateLinear(f, x, grid);
  }
  return sum;
}

template <typename Grid, typename Ordered>
int timeCase(const Case& c, const std::string& order, int samples) {
  Problem p;
  makeProblem(c, p);
  const SourceFunc f(integrandOf(c.integrand));
  const std::vector<DataVector> points =
      c.nPoints ? perf::randomPoints(perf::shiftedDomain(c.d), c.nPoints, 1000 + c.d)
                : std::vector<DataVector>{};
  const MIs mis = c.dsg ? p.instr().genFullMIVecWithCoeffs() : p.instr().genReducedMIVecWithCoeffs();
  using Clock = std::chrono::steady_clock;
  for (int s = -1; s < samples; s++) {
    // Generation as the library would do it: given = plain construction; other orders: the
    // permutation is computed from a given grid (not timed) and the permuted MIs assigned (timed).
    std::vector<size_t> perm;
    double orderMs = 0;
    {
      const Grid given(p.instr());
      const auto ts = Clock::now();
      perm = orderPerm(order, given, mis);
      orderMs = std::chrono::duration<double, std::milli>(Clock::now() - ts).count();
    }
    const auto t0 = Clock::now();
    std::optional<Ordered> grid;
    const MIs pm = permuted(mis, perm);
    const auto t1 = Clock::now();
    grid.emplace(static_cast<const SGCoreAttributes&>(p.instr()), pm);
    const auto t2 = Clock::now();
    const double r = runOperator(c, f, *grid, points);
    const auto t3 = Clock::now();
    if (s >= 0) {
      std::printf(
          "%s\t%s\torder_ms=%.4f\tpermute_ms=%.4f\tassign_ms=%.4f\toperator_ms=%.4f\tresult=%a\n",
          c.op.c_str(), order.c_str(), orderMs,
                  std::chrono::duration<double, std::milli>(t1 - t0).count(),
                  std::chrono::duration<double, std::milli>(t2 - t1).count(),
                  std::chrono::duration<double, std::milli>(t3 - t2).count(), r);
    }
  }
  return 0;
}

/*******************************************************************************
Bits: results of every operator per order vs. the given order
*******************************************************************************/

int64_t ulpDiff(double a, double b) {
  if (a == b) return 0;
  const int64_t ia = std::bit_cast<int64_t>(a), ib = std::bit_cast<int64_t>(b);
  return ia > ib ? ia - ib : ib - ia;
}

template <typename Grid, typename Ordered>
void bitsOfGrid(const std::string& name, const SGGenInstr& instr, bool dsg,
                const std::vector<std::string>& orders, std::map<std::string, std::array<int, 3>>& tally) {
  const size_t d = instr.nDim();
  const MIs mis = dsg ? instr.genFullMIVecWithCoeffs() : instr.genReducedMIVecWithCoeffs();
  const Grid given(instr);
  const SourceFunc fq(perf::expSum), fi(perf::cosProd);
  const std::vector<DataVector> pts = perf::randomPoints(instr.getDomain(), 3, 77 + d);

  auto evalAll = [&](const auto& g) {
    std::vector<double> r{quadrature(fq, g)};
    for (const auto& x : pts) r.push_back(interpolate(fi, x, g));
    for (const auto& x : pts) r.push_back(interpolateLinear(fi, x, g));
    return r;
  };
  const std::vector<double> ref = evalAll(given);
  for (const std::string& order : orders) {
    const Ordered g(static_cast<const SGCoreAttributes&>(instr),
                    permuted(mis, orderPerm(order, given, mis)));
    const std::vector<double> r = evalAll(g);
    const char* opNames[3] = {"quad", "interp", "interplin"};
    for (size_t k = 0; k < r.size(); k++) {
      const int op = k == 0 ? 0 : (k <= pts.size() ? 1 : 2);
      const std::string key = std::string(dsg ? "dsg/" : "sg/") + opNames[op] + "/" + order;
      auto& t = tally[key];
      t[0]++;
      const int64_t u = ulpDiff(r[k], ref[k]);
      if (u != 0) {
        t[1]++;
        t[2] = std::max<int>(t[2], static_cast<int>(std::min<int64_t>(u, 1 << 30)));
        std::printf("  differs: %-40s %-10s %-10s ulp=%lld rel=%.2e\n", name.c_str(),
                    opNames[op], order.c_str(), static_cast<long long>(u),
                    std::abs(r[k] - ref[k]) / std::max(1e-300, std::abs(ref[k])));
      }
    }
  }
}

int bits() {
  const std::vector<std::string> orders{"lf", "lfc", "colex", "rev", "rand"};
  std::map<std::string, std::array<int, 3>> tally;  // key -> {n, nDiffer, maxUlp}
  const std::vector<std::string> families{"equi", "cc", "cheb1"};
  for (const std::string& nodes : families) {
    for (LvlType b : {0, 1}) {
      for (auto [d, L] : std::vector<std::pair<size_t, LvlType>>{
               {1, 6}, {2, 8}, {3, 6}, {4, 5}, {5, 5}, {7, 4}, {10, 3}}) {
        for (bool shifted : {false, true}) {
          CompleteSGGenInstr gi(L, d);
          perf::configure(gi, nodes, b, shifted ? perf::shiftedDomain(d) : perf::unitDomain(d));
          const std::string name = "complete/" + nodes + "/b" + std::to_string(b) + "/d" +
                                   std::to_string(d) + "/L" + std::to_string(L) +
                                   (shifted ? "/shifted" : "");
          bitsOfGrid<SparseGrid, OrderedSG>(name, gi, false, orders, tally);
          if (nodes != "cheb1") bitsOfGrid<DeltasSparseGrid, OrderedDSG>(name, gi, true, orders, tally);
        }
      }
      for (auto [d, S, n] : std::vector<std::tuple<size_t, LvlType, size_t>>{
               {3, 8, 40}, {5, 9, 100}, {8, 8, 200}}) {
        const LvlMIVec raw = perf::anisotropicMIs(d, n, S, 2000 + d);
        MIVecSGGenInstr gi(raw);
        perf::configure(gi, nodes, b, perf::shiftedDomain(d));
        const std::string name = "mivec/" + nodes + "/b" + std::to_string(b) + "/d" +
                                 std::to_string(d) + "/S" + std::to_string(S);
        bitsOfGrid<SparseGrid, OrderedSG>(name, gi, false, orders, tally);
        if (nodes != "cheb1") bitsOfGrid<DeltasSparseGrid, OrderedDSG>(name, gi, true, orders, tally);
      }
    }
  }
  std::printf("\n%-28s %8s %8s %10s\n", "grid/op/order", "results", "differ", "max ulp");
  for (const auto& [key, t] : tally) {
    std::printf("%-28s %8d %8d %10d\n", key.c_str(), t[0], t[1], t[2]);
  }
  return 0;
}

/**
 * Canonical largest-first order (exfs) computed fast, serially: (1) sum-lex order of the input
 * (skipped if the input already is in sum-lex order: one check pass), by an LSD radix sort
 * (counting sort per dimension d-1 .. 0, then by |l|_1); (2) stable partition: TGs with at least
 * total/4096 points first (at most 4096 of them); (3) stable sort of that head by point count,
 * descending. Returns the permutation (input index per position).
 */
std::vector<size_t> fastCanonicalOrder(const LvlMIVec& mis, const std::vector<size_t>& nGP,
                                       const bool floored = true, const bool pureLex = false) {
  const size_t n = mis.nMI(), d = mis.nDim();
  const LvlType* lv = mis.data();
  std::vector<size_t> perm(n), tmp(n), sums(n, 0);
  std::iota(perm.begin(), perm.end(), size_t{0});
  LvlType maxL = 0;
  size_t maxSum = 0;
  for (size_t i = 0; i < n; i++) {
    for (size_t k = 0; k < d; k++) {
      sums[i] += lv[i * d + k];
      maxL = std::max(maxL, lv[i * d + k]);
    }
    maxSum = std::max(maxSum, sums[i]);
  }
  bool sorted = true;
  for (size_t i = 1; i < n && sorted; i++) {
    if (!pureLex && sums[i - 1] != sums[i]) {
      sorted = sums[i - 1] < sums[i];
    } else {
      sorted = !std::lexicographical_compare(lv + i * d, lv + i * d + d, lv + (i - 1) * d,
                                             lv + (i - 1) * d + d);
    }
  }
  if (!sorted) {
    std::vector<size_t> cnt;
    auto pass = [&](auto keyOf, size_t nKeys) {
      cnt.assign(nKeys + 1, 0);
      for (size_t i = 0; i < n; i++) cnt[keyOf(perm[i]) + 1]++;
      for (size_t k = 1; k <= nKeys; k++) cnt[k] += cnt[k - 1];
      for (size_t i = 0; i < n; i++) tmp[cnt[keyOf(perm[i])]++] = perm[i];
      perm.swap(tmp);
    };
    for (size_t k = d; k-- > 0;) {
      pass([&](size_t i) { return static_cast<size_t>(lv[i * d + k]); }, maxL + 1);
    }
    if (!pureLex) pass([&](size_t i) { return sums[i]; }, maxSum + 1);
  }
  size_t total = 0;
  for (size_t i = 0; i < n; i++) total += nGP[i];
  const size_t floorPts =
      floored ? total / constants::sparse_grid_storage::SMALL_TG_POINT_SHARE_DIVISOR : 0;
  const auto mid = std::stable_partition(perm.begin(), perm.end(),
                                         [&](size_t i) { return nGP[i] >= floorPts; });
  std::stable_sort(perm.begin(), mid, [&](size_t a, size_t b) { return nGP[a] > nGP[b]; });
  return perm;
}

/// Times fastCanonicalOrder (1 thread) on the case's MIs in the given order and shuffled; checks
/// that it equals orderPerm("exfs") (the comparator version).
template <typename Grid>
int sortCost(const Case& c) {
  Problem p;
  makeProblem(c, p);
  const MIs mis =
      c.dsg ? p.instr().genFullMIVecWithCoeffs() : p.instr().genReducedMIVecWithCoeffs();
  const Grid given(p.instr());
  std::vector<size_t> nGP(given.nTG());
  for (size_t i = 0; i < nGP.size(); i++) nGP[i] = given.getDomainTensorGrid(i).tensorGrid.nGP();
  const std::vector<size_t> ref = orderPerm("exfs", given, mis);
  using Clock = std::chrono::steady_clock;
  auto timeIt = [&](const LvlMIVec& v, const std::vector<size_t>& g) {
    std::vector<double> ts;
    std::vector<size_t> r;
    for (int s = 0; s < 7; s++) {
      const auto t0 = Clock::now();
      r = fastCanonicalOrder(v, g);
      ts.push_back(std::chrono::duration<double, std::milli>(Clock::now() - t0).count());
    }
    std::sort(ts.begin(), ts.end());
    return std::make_pair(ts[3], r);
  };
  const auto [tGiven, rGiven] = timeIt(mis.first, nGP);
  // Shuffled input: the result must map to the same multi-indices
  std::vector<size_t> sh(nGP.size());
  std::iota(sh.begin(), sh.end(), size_t{0});
  std::shuffle(sh.begin(), sh.end(), std::mt19937_64(7));
  const MIs shuffled = permuted(mis, sh);
  std::vector<size_t> nGPsh(nGP.size());
  for (size_t i = 0; i < sh.size(); i++) nGPsh[i] = nGP[sh[i]];
  const auto [tShuf, rShuf] = timeIt(shuffled.first, nGPsh);
  bool same = rGiven == ref;
  for (size_t i = 0; i < ref.size() && same; i++) same = sh[rShuf[i]] == ref[i];
  std::printf("%-40s nTG=%8zu d=%2zu  fast(given input)=%8.3f ms  fast(shuffled)=%8.3f ms  %s\n",
              c.op == "quad" && c.nMI ? ("mivec/" + std::string(c.dsg ? "dsg" : "sg")).c_str()
                                      : (c.op + (c.dsg ? "/dsg" : "/sg")).c_str(),
              nGP.size(), c.d, tGiven, tShuf, same ? "== exfs" : "MISMATCH");
  return 0;
}

/// Sort cost of a complete sort by size (1 thread, median of 7) vs. the decided floored order:
/// exfs = sum-lex + head sort (decided); exs = sum-lex + stable sort of all TGs by size (complete
/// sort, canonical); plain = stable sort of all TGs by size, ties in input order (not canonical);
/// for the given input order and a shuffled one.
template <typename Grid>
int sortFull(const Case& c) {
  Problem p;
  makeProblem(c, p);
  const MIs mis =
      c.dsg ? p.instr().genFullMIVecWithCoeffs() : p.instr().genReducedMIVecWithCoeffs();
  const Grid given(p.instr());
  const size_t n = given.nTG();
  std::vector<size_t> nGP(n);
  for (size_t i = 0; i < n; i++) nGP[i] = given.getDomainTensorGrid(i).tensorGrid.nGP();
  std::vector<size_t> sh(n);
  std::iota(sh.begin(), sh.end(), size_t{0});
  std::shuffle(sh.begin(), sh.end(), std::mt19937_64(7));
  const MIs shuffled = permuted(mis, sh);
  std::vector<size_t> nGPsh(n);
  for (size_t i = 0; i < n; i++) nGPsh[i] = nGP[sh[i]];
  using Clock = std::chrono::steady_clock;
  auto med = [&](auto&& f) {
    std::vector<double> ts;
    for (int s = 0; s < 7; s++) {
      const auto t0 = Clock::now();
      auto r = f();
      ts.push_back(std::chrono::duration<double, std::milli>(Clock::now() - t0).count());
      if (r.size() != n) std::abort();
    }
    std::sort(ts.begin(), ts.end());
    return ts[3];
  };
  auto plain = [&](const std::vector<size_t>& g) {
    std::vector<size_t> perm(n);
    std::iota(perm.begin(), perm.end(), size_t{0});
    std::stable_sort(perm.begin(), perm.end(), [&](size_t a, size_t b) { return g[a] > g[b]; });
    return perm;
  };
  const bool exsOk = fastCanonicalOrder(mis.first, nGP, false) == orderPerm("exs", given, mis) &&
                     fastCanonicalOrder(mis.first, nGP, true, true) == orderPerm("exfl", given, mis);
  std::printf("lex tail: given input %7.2f ms, shuffled %7.2f ms | ",
              med([&] { return fastCanonicalOrder(mis.first, nGP, true, true); }),
              med([&] { return fastCanonicalOrder(shuffled.first, nGPsh, true, true); }));
  std::printf("%-36s nTG=%7zu | given input: exfs %7.2f  exs %7.2f  plain %7.2f ms | shuffled: exfs "
              "%7.2f  exs %7.2f  plain %7.2f ms | exs %s\n",
              c.op.c_str(), n, med([&] { return fastCanonicalOrder(mis.first, nGP); }),
              med([&] { return fastCanonicalOrder(mis.first, nGP, false); }),
              med([&] { return plain(nGP); }),
              med([&] { return fastCanonicalOrder(shuffled.first, nGPsh); }),
              med([&] { return fastCanonicalOrder(shuffled.first, nGPsh, false); }),
              med([&] { return plain(nGPsh); }), exsOk ? "== comparator" : "MISMATCH");
  return 0;
}

/// The interp/dsg/.../cos-shifted cases of perf_reference (same grids, function and points)
/// under other storage orders: the refcheck criterion |new - exact| <= 1.1 |ref - exact| + noise
/// (OK), <= 3 (WARN), else FAIL; noise = 4 * 2^-52 * (sum |c| + sqrt(#points)).
int refDsg() {
  const std::vector<std::string> orders{"lf", "lfs", "exfs", "exs", "colex"};
  std::printf("%-36s %-6s %12s %12s %10s %s\n", "case", "order", "max|err ref|", "max|err new|",
              "worst x", "verdict");
  for (const auto& [nodes, b] : std::vector<std::pair<std::string, LvlType>>{
           {"cc", 0}, {"cc", 1}, {"equi", 0}}) {
    for (auto [d, L] : std::vector<std::pair<size_t, LvlType>>{{1, 6}, {2, 5}, {3, 4}, {5, 3}}) {
      const HyperCubeArea domain = perf::shiftedDomain(d);
      CompleteSGGenInstr gi(L, d);
      perf::configure(gi, nodes, b, domain);
      const DeltasSparseGrid given(gi);
      const MIs mis = gi.genFullMIVecWithCoeffs();
      double sumAbsC = 0, nPts = 0;
      for (const auto& tg : given.domainTensorGrids()) {
        sumAbsC += std::abs(tg.coefficient);
        nPts += static_cast<double>(tg.tensorGrid.nGP());
      }
      const double noise = 4 * 0x1.0p-52 * (sumAbsC + std::sqrt(nPts));
      const SourceFunc f(perf::cosProd);
      const auto pts = perf::randomPoints(domain, 8, 4000 + d);
      const std::string name = "interp/dsg/" + nodes + "/b" + std::to_string(b) + "/d" +
                               std::to_string(d) + "/L" + std::to_string(L);
      for (const std::string& order : orders) {
        const OrderedDSG g(static_cast<const SGCoreAttributes&>(gi),
                           permuted(mis, orderPerm(order, given, mis)));
        double worst = 0, maxRef = 0, maxNew = 0;
        for (const auto& x : pts) {
          const double exact = perf::cosProd(x);
          const double eRef = std::abs(interpolate(f, x, given) - exact);
          const double eNew = std::abs(interpolate(f, x, g) - exact);
          maxRef = std::max(maxRef, eRef);
          maxNew = std::max(maxNew, eNew);
          worst = std::max(worst, (eNew - noise) / std::max(eRef, 1e-300));
        }
        std::printf("%-36s %-6s %12.3e %12.3e %10.3f %s\n", name.c_str(), order.c_str(), maxRef,
                    maxNew, worst, worst <= 1.1 ? "OK" : (worst <= 3 ? "WARN" : "FAIL"));
      }
    }
  }
  return 0;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc >= 2 && std::strcmp(argv[1], "bits") == 0) return bits();
  if (argc >= 2 && std::strcmp(argv[1], "ref") == 0) return refDsg();
  if (argc >= 3 && std::strcmp(argv[1], "sortfull") == 0) {
    const Case& c = cases().at(argv[2]);
    std::printf("%s: ", argv[2]);
    return c.dsg ? sortFull<DeltasSparseGrid>(c) : sortFull<SparseGrid>(c);
  }
  if (argc >= 3 && std::strcmp(argv[1], "sortcost") == 0) {
    const Case& c = cases().at(argv[2]);
    std::printf("%s: ", argv[2]);
    return c.dsg ? sortCost<DeltasSparseGrid>(c) : sortCost<SparseGrid>(c);
  }
  if (argc >= 2 && std::strcmp(argv[1], "list") == 0) {
    for (const auto& [name, c] : cases()) std::printf("%s\n", name.c_str());
    return 0;
  }
  if (argc >= 5 && std::strcmp(argv[1], "time") == 0) {
    const auto all = cases();
    const Case& c = all.at(argv[2]);
    return c.dsg ? timeCase<DeltasSparseGrid, OrderedDSG>(c, argv[3], std::atoi(argv[4]))
                 : timeCase<SparseGrid, OrderedSG>(c, argv[3], std::atoi(argv[4]));
  }
  std::fprintf(stderr, "usage: order_proto bits | list | time <case> <order> <samples>\n");
  return 2;
}
