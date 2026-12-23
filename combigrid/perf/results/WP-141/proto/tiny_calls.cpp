// WP-141: time per operator call on tiny grids (us, median of 5 blocks of 4000 calls). One line "case us" per case.
// Usage: OMP_NUM_THREADS=n tiny_calls [case-substring]
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#include <sgpp_combigrid.hpp>
using namespace sgpp::combigrid;
static const char* filter = "";
template <typename F> void time(const std::string& name, F f) {
  if (!strstr(name.c_str(), filter)) return;
  for (int i = 0; i < 2000; i++) f();
  double t[5];
  for (double& x : t) {
    const auto t0 = std::chrono::steady_clock::now();
    for (int i = 0; i < 4000; i++) f();
    x = std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - t0).count() / 4000;
  }
  std::sort(t, t + 5);
  std::printf("%s %.3f\n", name.c_str(), t[2]);
}
int main(int argc, char** argv) {
  if (argc > 1) filter = argv[1];
  struct Cfg { size_t d; int L; bool equi; };
  volatile double sink = 0;
  for (const Cfg c : {Cfg{1, 0, true}, Cfg{1, 1, false}, Cfg{2, 1, true}, Cfg{2, 1, false}, Cfg{2, 2, false}, Cfg{3, 1, false}, Cfg{5, 1, false}, Cfg{10, 1, false}}) {
    CompleteSGGenInstr instr(c.L, c.d);
    if (c.equi) instr.setNodeFamily(EquidistantNodes()); else instr.setNodeFamily(ClenshawCurtisNodes());
    instr.setLvl2GPCntFunc(doublingLvl2GPCntFunction);
    instr.setBoundaryLevelOffset(c.d <= 3 ? 0 : 1);
    const SparseGrid sg(instr); const DeltasSparseGrid dsg(instr);
    const SourceFunc f([](const sgpp::base::DataVector& x) { return x[0]; });
    const VectorSourceFunc vf([](const sgpp::base::DataVector& x, std::span<double> o) { for (auto& v : o) v = x[0]; }, 4);
    const sgpp::base::DataVector p(c.d, 0.3);
    std::vector<double> out(4);
    GlobalInterpolationOptions off; off.useCrossCallOperatorDataCache = false;
    const std::string s = std::string(c.equi ? "equi" : "cc") + "/d" + std::to_string(c.d) + "/L" + std::to_string(c.L);
    time("interp_sg/" + s, [&] { sink = sink + interpolate(f, p, sg); });
    time("interp_sg_m4/" + s, [&] { interpolate(vf, p, sg, out); });
    time("interp_sg_off/" + s, [&] { sink = sink + interpolate(f, p, sg, off); });
    time("quad_sg/" + s, [&] { sink = sink + quadrature(f, sg); });
    if (c.d < 10) time("interplin_sg/" + s, [&] { sink = sink + interpolateLinear(f, p, sg); });
    time("interp_dsg/" + s, [&] { sink = sink + interpolate(f, p, dsg); });
  }
}
