// How much do many distinct custom node families cost today (cache hash without the family)?
// (1) distinct families inside one grid (e.g. one distribution parameter per dimension),
// (2) a new family per grid (parameter sweep), with and without clearGlobalCaches() in between.
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <vector>

#include <sgpp_combigrid.hpp>

using namespace sgpp::combigrid;
using Clock = std::chrono::steady_clock;

class PowerNodes : public EquidistantNodes {
 public:
  explicit PowerNodes(const double p) : p_(p) {}
  using EquidistantNodes::genInnerNodes;
  void genInnerNodes(const std::span<double> out) const override {
    for (size_t i = 0; i < out.size(); i++) {
      out[i] = std::pow((i + 1.0) / (static_cast<double>(out.size()) + 1.0), p_);
    }
  }
  bool operator==(const NodeFamilyBase& other) const override {
    const auto* const o = dynamic_cast<const PowerNodes*>(&other);
    return o != nullptr && o->p_ == p_;
  }

 private:
  double p_;
};

template <typename F>
double medianUs(const size_t reps, const F& f) {
  std::vector<double> t;
  for (size_t r = 0; r < reps; r++) t.push_back(f());
  std::ranges::nth_element(t, t.begin() + t.size() / 2);
  return t[t.size() / 2];
}

double gridUs(const CompleteSGGenInstr& instr) {
  const auto a = Clock::now();
  const SparseGrid sg(instr);
  return std::chrono::duration<double, std::micro>(Clock::now() - a).count();
}

int main() {
  const SourceFunc f([](const sgpp::base::DataVector& x) { return x[0]; });
  std::puts("(1) n distinct families in one d100 L1 grid (b1), lines already cached:");
  for (const size_t n : {1, 5, 20, 100}) {
    clearGlobalCaches();
    CompleteSGGenInstr instr(1, 100);
    instr.setBoundaryLevelOffset(1);
    for (size_t dim = 0; dim < 100; dim++) {
      instr.setNodeFamilyForDim(PowerNodes(1.0 + 0.01 * static_cast<double>(dim % n)), dim);
    }
    const SparseGrid keep(instr);
    const double grid = medianUs(201, [&] { return gridUs(instr); });
    const double quad = medianUs(201, [&] {
      const auto a = Clock::now();
      quadrature(f, keep);
      return std::chrono::duration<double, std::micro>(Clock::now() - a).count();
    });
    std::printf("  n = %3zu: generation %7.1f us, quadrature (new weight table) %7.1f us\n", n, grid, quad);
  }
  std::puts("(2) a new family per d5 L4 grid, after n earlier ones:");
  clearGlobalCaches();
  size_t made = 0;
  const auto next = [&] {
    CompleteSGGenInstr instr(4, 5);
    instr.setNodeFamily(PowerNodes(1.0 + 1e-4 * static_cast<double>(made++)));
    return gridUs(instr);
  };
  for (const size_t n : {1, 10, 100, 1000, 10000}) {
    while (made < n) next();
    std::printf("  n = %5zu: %7.1f us per grid\n", n, medianUs(51, next));
  }
  std::printf("  cleared before every grid: %.1f us\n", medianUs(51, [&] { clearGlobalCaches(); return next(); }));
}
