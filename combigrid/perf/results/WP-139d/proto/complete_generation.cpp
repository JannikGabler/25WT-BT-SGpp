// Prototype: complete-SG multi-indices + closed-form coefficients without the "bar position" detour.
// Compares the result (bitwise) and the time with tools::genCompleteSGMIs / genCompleteSGCoeffs.
#include <omp.h>

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <vector>

#include <sgpp/combigrid/tools/math/binomial.hpp>
#include <sgpp/combigrid/tools/multiindex/multiindex_utilities.hpp>
#include <sgpp/combigrid/tools/sparse_grid_generation_instructions/complete_sparse_grid_generation.hpp>
#include <sgpp/combigrid/type_defs.hpp>

using namespace sgpp::combigrid;

namespace proto {
// --- begin of the candidate implementation ------------------------------------------------------
/// The level sums in storage order (c != 0 first, each part ascending) and where their MIs start.
struct SumBlocks {
  std::vector<LvlType> sums;
  std::vector<size_t> starts{0};
  SumBlocks(const LvlType maxLvl, const size_t nDim) {
    const LvlType lo = maxLvl - std::min(maxLvl, static_cast<LvlType>(nDim - 1));
    for (LvlType sum = lo; sum <= maxLvl; sum++) sums.push_back(sum);
    for (LvlType sum = 0; sum < lo; sum++) sums.push_back(sum);
    for (const LvlType sum : sums) {
      starts.push_back(starts.back() + tools::mi::numberOfMIWithComponentSum(nDim, sum));
    }
  }
};

/// The MI at position @p idx of the lexicographic order of all MIs with level sum @p sum.
void writeMIAt(size_t idx, LvlType sum, const std::span<LvlType> out) {
  for (size_t dim = 0; dim + 1 < out.size(); dim++) {
    LvlType lvl = 0;
    for (;; lvl++) {
      const size_t n = tools::mi::numberOfMIWithComponentSum(out.size() - 1 - dim, sum - lvl);
      if (idx < n) break;
      idx -= n;
    }
    out[dim] = lvl;
    sum -= lvl;
  }
  out.back() = sum;
}

/// The lexicographic successor of @p mi with the same level sum: the component before the last
/// non-zero one goes up by one, the rest of that one moves to the end.
void writeSuccessor(const LvlType* const mi, const size_t nDim, LvlType* const out) {
  size_t last = nDim - 1;
  while (mi[last] == 0) last--;
  std::copy_n(mi, nDim, out);
  out[last] = 0;
  out[last - 1]++;
  out[nDim - 1] = mi[last] - 1;
}

LvlMIVec genMIs(const LvlType maxLvl, const size_t nDim) {
  if (nDim == 0) return {0, 0};
  const SumBlocks blocks(maxLvl, nDim);
  const size_t nMI = blocks.starts.back();
  LvlMIVec mis(nDim, nMI);
  const size_t nParts = nMI < 1000 ? 1 : std::min<size_t>(omp_get_max_threads(), nMI / 500);
#pragma omp parallel for schedule(static) if (nParts > 1)
  for (size_t part = 0; part < nParts; part++) {
    const size_t begin = nMI * part / nParts, end = nMI * (part + 1) / nParts;
    auto block = static_cast<size_t>(std::ranges::upper_bound(blocks.starts, begin) -
                                     blocks.starts.begin()) - 1;
    for (size_t idx = begin; idx < end; idx++) {
      if (idx == blocks.starts[block + 1]) block++;
      LvlType* const row = mis.data() + idx * nDim;
      if (idx == begin || idx == blocks.starts[block]) {
        writeMIAt(idx - blocks.starts[block], blocks.sums[block], std::span(row, nDim));
      } else {
        writeSuccessor(row - nDim, nDim, row);
      }
    }
  }
  return mis;
}

std::vector<CTCoeffType> genCoeffs(const LvlType maxLvl, const size_t nDim) {
  if (nDim == 0) return {};
  const SumBlocks blocks(maxLvl, nDim);
  std::vector<CTCoeffType> coeffs(blocks.starts.back());
  for (size_t block = 0; block < blocks.sums.size(); block++) {
    const auto q = static_cast<CTCoeffType>(maxLvl - blocks.sums[block]);
    const CTCoeffType c = tools::binomial(static_cast<CTCoeffType>(nDim - 1), q);  // 0 for q >= d
    std::fill(coeffs.begin() + blocks.starts[block], coeffs.begin() + blocks.starts[block + 1],
              q % 2 == 0 ? c : -c);
  }
  return coeffs;
}
// --- end of the candidate implementation --------------------------------------------------------
}  // namespace proto

template <typename F>
double medianUs(const F& f) {
  std::vector<double> t;
  const auto begin = std::chrono::steady_clock::now();
  while (t.size() < 7 || (t.size() < 301 && std::chrono::steady_clock::now() - begin < std::chrono::milliseconds(400))) {
    const auto a = std::chrono::steady_clock::now();
    f();
    t.push_back(std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - a).count());
  }
  std::ranges::nth_element(t, t.begin() + t.size() / 2);
  return t[t.size() / 2];
}

int main() {
  size_t nChecked = 0;
  for (size_t d = 0; d <= 12; d++) {
    for (LvlType l = 0; l <= (d <= 5 ? 12u : 6u); l++) {
      const LvlMIVec a = tools::genCompleteSGMIs(l, d), b = proto::genMIs(l, d);
      if (!(a == b) || tools::genCompleteSGCoeffs(l, d) != proto::genCoeffs(l, d)) {
        std::printf("DIFFERENT d%zu L%u\n", d, l);
        return 1;
      }
      nChecked++;
    }
  }
  std::printf("%zu sets with coefficients identical\n%-10s %9s | %10s %10s %6s | coeffs %8s %8s\n", nChecked, "set", "MIs", "old us", "new us", "x", "old us", "new us");
  const std::pair<size_t, LvlType> cases[] = {{1, 20}, {2, 4}, {2, 20}, {5, 10}, {10, 5}, {15, 7}, {20, 6}, {50, 3}, {100, 1}, {100, 3}};
  for (const auto& [d, l] : cases) {
    if (!(tools::genCompleteSGMIs(l, d) == proto::genMIs(l, d))) return 1;
    const double o = medianUs([&] { tools::genCompleteSGMIs(l, d); }), n = medianUs([&] { proto::genMIs(l, d); });
    const double co = medianUs([&] { tools::genCompleteSGCoeffs(l, d); }), cn = medianUs([&] { proto::genCoeffs(l, d); });
    std::printf("d%-3zu L%-4u %9zu | %10.2f %10.2f %6.2f | %8.2f %8.2f\n", d, l, proto::genMIs(l, d).nMI(), o, n, o / n, co, cn);
  }
}
