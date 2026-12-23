// WP-141: every heap allocation of one operator call on a tiny grid, per thread, in the order made: sizes in bytes.
// Usage: OMP_NUM_THREADS=n list_allocations [d] [L]. Interposes posix_memalign / malloc / aligned_alloc in the executable.
#include <dlfcn.h>
#include <omp.h>
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <sgpp_combigrid.hpp>
static std::atomic<bool> recording{false};
static thread_local int nRec = 0;
static int counts[64];
static long sizes[64][256];
static void record(size_t n) {
  if (!recording.load(std::memory_order_relaxed)) return;
  const int t = omp_get_thread_num();
  if (counts[t] < 256) sizes[t][counts[t]] = static_cast<long>(n);
  counts[t]++;
}
extern "C" void* malloc(size_t n) { static auto real = (void* (*)(size_t))dlsym(RTLD_NEXT, "malloc"); record(n); return real(n); }
extern "C" int posix_memalign(void** p, size_t a, size_t n) { static auto real = (int (*)(void**, size_t, size_t))dlsym(RTLD_NEXT, "posix_memalign"); record(n); return real(p, a, n); }
extern "C" void* aligned_alloc(size_t a, size_t n) { static auto real = (void* (*)(size_t, size_t))dlsym(RTLD_NEXT, "aligned_alloc"); record(n); return real(a, n); }
using namespace sgpp::combigrid;
template <typename F> void show(const char* name, F f) {
  for (int i = 0; i < 100; i++) f();
  for (int t = 0; t < 64; t++) counts[t] = 0;
  recording = true; f(); recording = false;
  int total = 0; for (int t = 0; t < 64; t++) total += counts[t];
  std::printf("%-36s total %d\n", name, total);
  for (int t = 0; t < omp_get_max_threads() && t < 2; t++) {
    std::printf("   t%d: %2d [", t, counts[t]);
    for (int i = 0; i < counts[t] && i < 256; i++) std::printf(" %ld", sizes[t][i]);
    std::printf(" ]\n");
  }
}
int main(int argc, char** argv) {
  const size_t d = argc > 1 ? atoi(argv[1]) : 2; const int L = argc > 2 ? atoi(argv[2]) : 1;
  CompleteSGGenInstr instr(L, d); instr.setNodeFamily(ClenshawCurtisNodes());
  instr.setLvl2GPCntFunc(doublingLvl2GPCntFunction); instr.setBoundaryLevelOffset(0);
  const SparseGrid sg(instr); const DeltasSparseGrid dsg(instr);
  const SourceFunc f([](const sgpp::base::DataVector& x) { return x[0]; });
  const VectorSourceFunc vf([](const sgpp::base::DataVector& x, std::span<double> o) { for (auto& v : o) v = x[0]; }, 4);
  const sgpp::base::DataVector p(d, 0.3);
  std::vector<double> out(4);
  GlobalInterpolationOptions off; off.useCrossCallOperatorDataCache = false;
  std::printf("== d%zu L%d, %d threads, nTG %zu\n", d, L, omp_get_max_threads(), (size_t)sg.nTG());
  show("SG interpolate", [&] { interpolate(f, p, sg); });
  show("SG interpolate, m = 4", [&] { interpolate(vf, p, sg, out); });
  show("SG interpolate, option off", [&] { interpolate(f, p, sg, off); });
  show("SG quadrature", [&] { quadrature(f, sg); });
  show("SG interpolateLinear", [&] { interpolateLinear(f, p, sg); });
  show("DSG interpolate", [&] { interpolate(f, p, dsg); });
  show("DSG interpolateLinear", [&] { interpolateLinear(f, p, dsg); });
  show("DSG quadrature", [&] { quadrature(f, dsg); });
}
