// WP-110 prototype (not library code): interpolation indicators on the public refinement interface.
// Kernel, 1D tables, test functions. Build: build.sh. See ../options.md for what was learned.
#pragma once
#include <algorithm>
#include <cmath>
#include <cstring>
#include <map>
#include <optional>
#include <random>
#include <sgpp/combigrid/miscellaneous/data_contexts/node_weight_table.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/new_node_counts.hpp>
#include <sgpp/combigrid/tools/multiindex/backward_box.hpp>
#include <sgpp/combigrid/tools/numerics/compensated_sum.hpp>
#include <sgpp/combigrid/tools/operators/global_interpolation/global_interpolation_tools.hpp>
#include <sgpp/combigrid/tools/operators/quadrature/quadrature_tools.hpp>
#include <sgpp/combigrid/tools/parallel/for_each_with_scratch.hpp>
#include <sgpp_combigrid.hpp>
#include <string>
#include <vector>

namespace proto {
using namespace sgpp::combigrid;  // NOLINT
using sgpp::base::DataVector;
using Key = std::vector<LvlType>;
inline Key toMI(LvlMIView v) { return Key(v.begin(), v.end()); }

/// 1D tables at P scattered points (unit coordinates): per (dim, lvl) an n x P matrix, node-major.
/// basis: L_j(x_p); diff: weights of (U_l - U_{l-1}) U_l at x_p (= U_l - U_{l-1} for nested levels).
struct PointTables {
  std::vector<double> pts;  // P x d
  size_t P, d;
  bool diff;
  misc::NodeWeightTable w{misc::NodeWeightFuncs(&tools::global_interpolation::genWeightsOfFamily)};
  std::vector<std::vector<std::vector<double>>> basis, dif;

  PointTables(std::vector<double> points, size_t nDim, bool diff_)
      : pts(std::move(points)), P(pts.size() / nDim), d(nDim), diff(diff_), basis(nDim), dif(nDim) {}

  void extend(const SGCoreAttributes& ca, const misc::SGNodeHandler& nh) {
    w.extend(ca, nh);
    w.computeAllRowsSerially();
    for (size_t k = 0; k < d; k++) {
      const auto method = ca.getNodeFamilies()[k]->getInterpolationMethod();
      for (LvlType l = basis[k].size(); l <= nh.maxLvl(k); l++) {
        const auto x = nh.unitNodes(k, l);
        const size_t n = x.size();
        std::vector<double> B(n * P), row(n);
        for (size_t p = 0; p < P; p++) {
          method->basisValues(pts[p * d + k], x, w.weights(k, l), row);
          for (size_t j = 0; j < n; j++) B[j * P + p] = row[j];
        }
        if (diff) {
          std::vector<double> D = B;
          if (l > 0) {
            const auto xc = nh.unitNodes(k, l - 1);
            for (size_t i = 0; i < xc.size(); i++) {
              const double* bc = basis[k][l - 1].data() + i * P;
              const auto it = std::ranges::lower_bound(x, xc[i] - 1e-14);
              if (it != x.end() && std::abs(*it - xc[i]) < 4e-15) {
                double* Dj = D.data() + (it - x.begin()) * P;
                for (size_t p = 0; p < P; p++) Dj[p] -= bc[p];
              } else {
                method->basisValues(xc[i], x, w.weights(k, l), row);
                for (size_t j = 0; j < n; j++)
                  for (size_t p = 0; p < P; p++) D[j * P + p] -= row[j] * bc[p];
              }
            }
          }
          dif[k].push_back(std::move(D));
        }
        basis[k].push_back(std::move(B));
      }
    }
  }
  const double* of(size_t k, LvlType l) const { return (diff ? dif : basis)[k][l].data(); }
};

/// out[p] = sum over the grid points of prod_k W_k[j_k][p] f(x_j) for all P points in one pass.
inline void multiPointSum(const SourceFunc& f, const TensorGridView& tg, const PointTables& t,
                          std::vector<double>& out) {
  const size_t d = tg.nDim(), P = t.P;
  const auto lv = tg.getLevels();
  std::vector<size_t> dims, idx;
  DataVector x(d);
  std::vector<double> cst(P, 1.0);
  for (size_t k = 0; k < d; k++) {
    x[k] = tg.nodesInDim(k)[0];
    if (tg.nodesInDim(k).size() > 1) dims.push_back(k);
    else for (size_t p = 0; p < P; p++) cst[p] *= t.of(k, lv[k])[p];
  }
  if (dims.empty()) {
    const double v = f.evaluate(x);
    for (size_t p = 0; p < P; p++) out[p] = v * cst[p];
    return;
  }
  const size_t D = dims.size();
  idx.assign(D, 0);
  std::vector<std::vector<double>> prod(D + 1, std::vector<double>(P));
  prod[D] = cst;
  const auto update = [&](size_t j) {  // prod[j] = prod_{i >= j} W_i
    for (size_t q = j + 1; q-- > 1;) {
      const double* w = t.of(dims[q], lv[dims[q]]) + idx[q] * P;
      for (size_t p = 0; p < P; p++) prod[q][p] = prod[q + 1][p] * w[p];
    }
  };
  update(D - 1);
  std::vector<double> row(P);
  std::fill(out.begin(), out.end(), 0.0);
  const auto x0 = tg.nodesInDim(dims[0]);
  const double* W0 = t.of(dims[0], lv[dims[0]]);
  while (true) {
    std::fill(row.begin(), row.end(), 0.0);
    for (size_t j = 0; j < x0.size(); j++) {
      x[dims[0]] = x0[j];
      const double v = f.evaluate(x);
      const double* w = W0 + j * P;
      for (size_t p = 0; p < P; p++) row[p] += v * w[p];
    }
    for (size_t p = 0; p < P; p++) out[p] += prod[1][p] * row[p];
    size_t q = 1;
    while (q < D && ++idx[q] == tg.nodesInDim(dims[q]).size()) {
      idx[q] = 0;
      x[dims[q]] = tg.nodesInDim(dims[q])[0];
      q++;
    }
    if (q == D) break;
    x[dims[q]] = tg.nodesInDim(dims[q])[idx[q]];
    update(q);
  }
}

/// Surplus of all new points of the (nested) tensor grid, by sum factorization on its own values.
struct SurplusTables {
  misc::NodeWeightTable w{misc::NodeWeightFuncs(&tools::global_interpolation::genWeightsOfFamily)};
  misc::NodeWeightTable q{misc::NodeWeightFuncs(&tools::quadrature::genWeightsOfFamily)};
  struct Lvl { std::vector<size_t> neu, old; std::vector<double> M; };  // M: new x old
  std::vector<std::vector<Lvl>> t;
  void extend(const SGCoreAttributes& ca, const misc::SGNodeHandler& nh) {
    w.extend(ca, nh); w.computeAllRowsSerially();
    q.extend(ca, nh); q.computeAllRowsSerially();
    t.resize(nh.nDim());
    for (size_t k = 0; k < nh.nDim(); k++) {
      const auto method = ca.getNodeFamilies()[k]->getInterpolationMethod();
      for (LvlType l = t[k].size(); l <= nh.maxLvl(k); l++) {
        const auto x = nh.unitNodes(k, l);
        Lvl e;
        const auto xc = l > 0 ? nh.unitNodes(k, l - 1) : std::span<const double>();
        size_t i = 0;
        for (size_t j = 0; j < x.size(); j++) {
          if (i < xc.size() && std::abs(x[j] - xc[i]) < 4e-15) { e.old.push_back(j); i++; }
          else e.neu.push_back(j);
        }
        if (i != xc.size()) throw std::invalid_argument("not nested");
        if (l > 0) {
          e.M.resize(e.neu.size() * xc.size());
          for (size_t r = 0; r < e.neu.size(); r++)
            method->basisValues(x[e.neu[r]], xc, w.weights(k, l - 1),
                                std::span(e.M).subspan(r * xc.size(), xc.size()));
        }
        t[k].push_back(std::move(e));
      }
    }
  }
};

struct Norms { double max = 0, rms = 0, l2w = 0; };

inline Norms surplusNorms(const SourceFunc& f, const TensorGridView& tg, const SurplusTables& t) {
  const size_t d = tg.nDim();
  const auto lv = tg.getLevels();
  std::vector<size_t> n(d);
  size_t N = 1;
  for (size_t k = 0; k < d; k++) N *= (n[k] = tg.nodesInDim(k).size());
  std::vector<double> T(N), U;  // dimension 0 fastest
  DataVector x(d);
  std::vector<size_t> id(d, 0);
  for (size_t k = 0; k < d; k++) x[k] = tg.nodesInDim(k)[0];
  for (size_t i = 0; i < N; i++) {
    T[i] = f.evaluate(x);
    for (size_t k = 0; k < d; k++) {
      if (++id[k] < n[k]) { x[k] = tg.nodesInDim(k)[id[k]]; break; }
      id[k] = 0; x[k] = tg.nodesInDim(k)[0];
    }
  }
  size_t B = 1;
  std::vector<double> W{1.0};  // Quadrature weights of the remaining points
  for (size_t k = 0; k < d; k++) {
    const auto& e = t.t[k][lv[k]];
    const auto qw = t.q.weights(k, lv[k]);
    if (lv[k] > 0) {
      const size_t A = T.size() / (B * n[k]), nn = e.neu.size(), no = e.old.size();
      U.assign(A * nn * B, 0.0);
      for (size_t a = 0; a < A; a++)
        for (size_t r = 0; r < nn; r++) {
          double* u = &U[(a * nn + r) * B];
          std::copy_n(&T[(a * n[k] + e.neu[r]) * B], B, u);
          for (size_t i = 0; i < no; i++) {
            const double m = e.M[r * no + i];
            const double* s = &T[(a * n[k] + e.old[i]) * B];
            for (size_t b = 0; b < B; b++) u[b] -= m * s[b];
          }
        }
      T.swap(U);
    }
    std::vector<double> W2;
    W2.reserve(W.size() * e.neu.size());
    for (size_t j : e.neu) for (double v : W) W2.push_back(v * std::abs(qw[j]));
    W.swap(W2);
    B *= e.neu.size();
  }
  Norms r;
  for (size_t i = 0; i < T.size(); i++) {
    r.max = std::max(r.max, std::abs(T[i]));
    r.rms += T[i] * T[i];
    r.l2w += W[i] * T[i] * T[i];
  }
  r.rms = T.empty() ? 0 : std::sqrt(r.rms / static_cast<double>(T.size()));
  r.l2w = std::sqrt(r.l2w);
  return r;
}

/// Uniform random points (seeded) or a Halton-like Kronecker sequence.
inline std::vector<double> points(size_t P, size_t d, uint64_t seed, bool kronecker = false) {
  std::vector<double> x(P * d);
  if (!kronecker) {
    std::mt19937_64 rng(seed);
    for (double& v : x) v = static_cast<double>(rng() >> 11) * 0x1.0p-53;
    return x;
  }
  double g = 2.0;  // Roberts' R_d sequence: g^(d+1) = g + 1
  for (int it = 0; it < 200; it++) g = std::pow(1.0 + g, 1.0 / (static_cast<double>(d) + 1.0));
  for (size_t p = 0; p < P; p++)
    for (size_t k = 0; k < d; k++)
      x[p * d + k] = std::fmod(0.5 + static_cast<double>(p + 1) * std::pow(g, -static_cast<double>(k + 1)), 1.0);
  return x;
}

/// Test functions on the unit cube.
inline std::function<double(const DataVector&)> testFunc(const std::string& name, size_t d) {
  std::vector<double> a(d), u(d);
  const double scale = name == "ppeak" ? 6.0 : name == "cont" ? 2.0 : 4.0;
  const double power = name == "gauss" ? 1.5 : 2.0;
  for (size_t k = 0; k < d; k++) {
    a[k] = scale / std::pow(static_cast<double>(k + 1), power);
    u[k] = 0.2 + 0.6 * std::fmod(0.5 + 0.6180339887498949 * static_cast<double>(k), 1.0);
  }
  if (name == "osc") return [=](const DataVector& x) { double s = 2 * M_PI * u[0]; for (size_t k = 0; k < d; k++) s += a[k] * x[k]; return std::cos(s); };
  if (name == "gauss") return [=](const DataVector& x) { double s = 0; for (size_t k = 0; k < d; k++) { double t = a[k] * (x[k] - u[k]); s += t * t; } return std::exp(-s); };
  if (name == "ppeak") return [=](const DataVector& x) { double s = 1; for (size_t k = 0; k < d; k++) { double t = a[k] * (x[k] - u[k]); s /= 1 + t * t; } return s; };
  if (name == "cont") return [=](const DataVector& x) { double s = 0; for (size_t k = 0; k < d; k++) s += a[k] * std::abs(x[k] - u[k]); return std::exp(-s); };
  if (name == "corner") return [=](const DataVector& x) { double s = 1; for (size_t k = 0; k < d; k++) s += a[k] * x[k]; return 1.0 / (s * s); };
  // Centered parameters (symmetric around the nominal value): response dominated by linear effects
  if (name == "expc") return [=](const DataVector& x) { double s = 0; for (size_t k = 0; k < d; k++) s += 0.5 * a[k] * (x[k] - 0.5); return std::exp(s); };
  if (name == "tanh") return [=](const DataVector& x) { double s = 0; for (size_t k = 0; k < d; k++) s += 0.5 * a[k] * (x[k] - 0.5); return std::tanh(s); };
  if (name == "borehole") return [](const DataVector& z) {  // d = 8 (Surjanovic & Bingham)
    const double lo[8] = {0.05, 100, 63070, 990, 63.1, 700, 1120, 9855}, hi[8] = {0.15, 50000, 115600, 1110, 116, 820, 1680, 12045};
    double v[8]; for (int k = 0; k < 8; k++) v[k] = lo[k] + z[k] * (hi[k] - lo[k]);
    const double lr = std::log(v[1] / v[0]);
    return 2 * M_PI * v[2] * (v[3] - v[5]) / (lr * (1 + 2 * v[6] * v[2] / (lr * v[0] * v[0] * v[7]) + v[2] / v[4]));
  };
  throw std::invalid_argument("function " + name);
}
}  // namespace proto
