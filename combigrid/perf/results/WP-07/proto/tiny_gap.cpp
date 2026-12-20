// WP-07: run time of interpolate on tiny cc grids at 16 threads as a function of an artificial
// serial delay between the calls (is the time a step function of the serial gap between two
// parallel regions?). Prints us per call without the delay. Public API only.
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <sgpp_combigrid.hpp>
#include <vector>
namespace cg = sgpp::combigrid;
using Clock = std::chrono::steady_clock;
static void spin(const int n) {
  for (int i = 0; i < n; i++) asm volatile("" : : : "memory");
}
int main() {
  for (const auto& [d, L] : {std::pair<size_t, cg::LvlType>{1, 0}, {1, 6}, {2, 1}, {3, 2}}) {
    cg::CompleteSGGenInstr instr(L, d);
    instr.setNodeFamily(cg::getClenshawCurtisNodes());
    instr.setLvl2GPCntFunc(cg::doublingLvl2GPCntFunction);
    instr.setBoundaryLevelOffset(0);
    const cg::SparseGrid grid(instr);
    const cg::SourceFunc f([](const sgpp::base::DataVector& x) { return x[0]; });
    const sgpp::base::DataVector p(d, 0.3141);
    std::printf("d%zu L%u:", d, L);
    for (const int delay : {0, 25, 50, 100, 200, 400, 800, 1600, 3200}) {
      const int N = 4000;
      std::vector<double> samples;
      for (int s = 0; s < 15; s++) {
        auto t0 = Clock::now();
        for (int i = 0; i < N; i++) {
          volatile double r = cg::interpolate(f, p, grid);
          (void)r;
          spin(delay);
        }
        const double with = std::chrono::duration<double, std::micro>(Clock::now() - t0).count();
        t0 = Clock::now();
        for (int i = 0; i < N; i++) spin(delay);
        const double gap = std::chrono::duration<double, std::micro>(Clock::now() - t0).count();
        samples.push_back((with - gap) / N);
      }
      std::ranges::nth_element(samples, samples.begin() + 7);
      std::printf(" %6.2f", samples[7]);
    }
    std::printf("\n");
  }
}
