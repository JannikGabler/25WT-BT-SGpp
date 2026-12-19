// WP-136 phase 1: (1) the proposed template interface with the two weight use cases (barycentric
// weights, 1D quadrature weights); (2) does a family at the address of a destroyed one get stale
// nodes? (library code of the snapshot). Build: see run_use_cases.sh.
#include <chrono>
#include <cmath>
#include <cstdio>
#include <sgpp/combigrid/functions/level_to_grid_point_count_functions/level_to_grid_point_count_functions.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/node_families/equidistant_nodes.hpp>
#include <sgpp/combigrid/node_families/getter/equidistant_nodes_getter.hpp>
#include <sgpp/combigrid/node_storage/node_storage.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/quadrature_rule.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/tools/operators/global_interpolation/interpolation_methods/default_methods/barycentric_formula.hpp>
#include <vector>

#include "proto_node_cache.hpp"

namespace cg = sgpp::combigrid;
using namespace proto;

struct WeightKey {  // barycentric and quadrature weights: determined by these three values
  const cg::NodeFamily* family = nullptr;
  cg::GPCntType nInner = 0;
  bool withBoundary = false;
  bool operator==(const WeightKey&) const = default;
};
struct WeightKeyHash {
  size_t operator()(const WeightKey& k) const {
    return (reinterpret_cast<size_t>(k.family) ^ (size_t{k.nInner} << 1 | k.withBoundary)) *
           0x9E3779B97F4A7C15ULL;
  }
};
struct BarycentricPolicy {  // O(n^2) generation: cost = pairs, retention by entries
  size_t cost(const WeightKey& k) const { return size_t{k.nInner} * k.nInner; }
  size_t minParallelCost() const { return 4096; }
  size_t ownRegionCost() const { return SIZE_MAX; }
  bool isRetained(const WeightKey& k) const { return k.nInner <= 4096; }
};
struct QuadPolicy : BarycentricPolicy {
  size_t cost(const WeightKey& k) const { return k.nInner; }
};

/// Equidistant nodes to the power p: a family with a parameter.
class PowerNodes : public cg::node_families::EquidistantNodes {
 public:
  explicit PowerNodes(const double p) : p_(p) {}
  void genNodesWithoutBoundary(const cg::GPCntType n, const std::span<double> out) const override {
    for (size_t i = 0; i < n; i++) out[i] = std::pow((i + 1.0) / (n + 1.0), p_);
  }
 private:
  double p_;
};

double middleNodeOfAGrid(const double p) {
  const PowerNodes family(p);  // same stack address in every call
  cg::CompleteSGGenInstr instr(3, 2);
  instr.setNodeFamily(const_cast<PowerNodes*>(&family));
  instr.setLvl2GPCntFunc(cg::doublingLvl2GPCntFunction);
  const cg::SparseGrid grid(instr);
  return grid.getUnitNodes(0, 0)[1];  // with boundary: {0, 0.5^p, 1}
}

int main() {
  constexpr Opt O{.noRegion = true};
  SharedCache<WeightKey, std::vector<double>, WeightKeyHash, BarycentricPolicy, O> bary;
  SharedCache<WeightKey, std::vector<double>, WeightKeyHash, QuadPolicy, O> quad;
  const auto* equi = cg::getEquidistantNodes();
  std::vector<WeightKey> keys;
  std::vector<std::vector<double>> nodes;  // held by the caller (a grid)
  for (const int lvl : {1, 2, 3, 4, 5}) {
    const auto n = cg::doublingLvl2GPCntFunction(lvl);
    keys.push_back({equi, n, true});
    const auto v = equi->genNodesWithBoundary(n + 2);
    nodes.emplace_back(v.begin(), v.end());
  }
  for (int pass = 0; pass < 2; pass++) {
    const auto t0 = std::chrono::steady_clock::now();
    const auto w = bary.get(keys, [&](const WeightKey&, const size_t i) {
      return cg::tools::barycentricFormulaWeights(nodes[i]);
    });
    const auto t1 = std::chrono::steady_clock::now();
    const auto q = quad.get(keys, [](const WeightKey& k, size_t) {
      std::vector<double> out(k.nInner + (k.withBoundary ? 2 : 0));
      k.family->getQuadRule(out.size(), k.withBoundary)->genWeightsInplace(out);
      return out;
    });
    const auto t2 = std::chrono::steady_clock::now();
    bool ok = true;
    for (size_t i = 0; i < keys.size(); i++)
      ok &= w[i]->value == cg::tools::barycentricFormulaWeights(nodes[i]);
    double sum = 0;
    for (const double x : q[4]->value) sum += x;
    std::printf("pass %d: barycentric %.2f us, quadrature %.2f us, weights bitwise %s, sum %.15g\n",
                pass, std::chrono::duration<double, std::micro>(t1 - t0).count(),
                std::chrono::duration<double, std::micro>(t2 - t1).count(), ok ? "yes" : "NO", sum);
  }
  for (const double p : {1.0, 2.0, 3.0})
    std::printf("grid with x^%g nodes: middle node %.4f, expected %.4f\n", p, middleNodeOfAGrid(p),
                std::pow(0.5, p));
}
