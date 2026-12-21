// WP-139b1: where does a call of interpolate on a tiny SparseGrid (d1 L0, equi) spend its time at 16 threads?
// (a) the whole call (default options), (b) the serial setup of the new code (tools::global_interpolation::getContext),
// (c) an empty parallel region with a dynamic loop of one iteration (the operator's skeleton).
#include <omp.h>
#include <chrono>
#include <cstdio>
#include <sgpp/combigrid/tools/operators/global_interpolation/global_interpolation_tools.hpp>
#include <sgpp_combigrid.hpp>
using namespace sgpp::combigrid;
template <typename F> double us(F&& f) {
  for (int i = 0; i < 20000; i++) f();
  const auto t0 = std::chrono::steady_clock::now();
  const int n = 200000;
  for (int i = 0; i < n; i++) f();
  return std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - t0).count() / n;
}
int main() {
  CompleteSGGenInstr instr(0, 1);
  instr.setNodeFamily(getEquidistantNodes());
  instr.setLvl2GPCntFunc(doublingLvl2GPCntFunction);
  const SparseGrid sg(instr);
  const SourceFunc f([](const sgpp::base::DataVector& x) { return x[0]; });
  const sgpp::base::DataVector p{0.3};
  volatile double sink = 0;
  std::printf("whole call            %.3f us\n", us([&] { sink = sink + interpolate(f, p, sg); }));
#ifdef NEW_CODE
  std::printf("getContext (serial)   %.3f us\n", us([&] { sink = sink + tools::global_interpolation::getContext(sg, true)->methodOfDim.size(); }));
#endif
  std::printf("empty region + loop   %.3f us\n", us([&] {
#pragma omp parallel
    {
#pragma omp for schedule(dynamic) nowait
      for (int i = 0; i < 1; i++) sink = sink + 1;
    }
  }));
}
