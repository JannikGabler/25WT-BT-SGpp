// WP-139b2: heap allocations per operator call on tiny grids (all operator new / malloc variants, 1 thread).
// -DOLD_API for libraries before WP-139b2. Preloads nothing: counts through the malloc hooks below.
#include <dlfcn.h>
#include <atomic>
#include <cstdio>
#include <sgpp_combigrid.hpp>
static std::atomic<long> count{0};
extern "C" void* malloc(size_t n) { static auto real = (void* (*)(size_t))dlsym(RTLD_NEXT, "malloc"); count++; return real(n); }
extern "C" int posix_memalign(void** p, size_t a, size_t n) { static auto real = (int (*)(void**, size_t, size_t))dlsym(RTLD_NEXT, "posix_memalign"); count++; return real(p, a, n); }
extern "C" void* aligned_alloc(size_t a, size_t n) { static auto real = (void* (*)(size_t, size_t))dlsym(RTLD_NEXT, "aligned_alloc"); count++; return real(a, n); }
using namespace sgpp::combigrid;
template <typename F> void run(const char* name, F f) { for (int i = 0; i < 10; i++) f(); const long before = count; for (int i = 0; i < 1000; i++) f(); std::printf("%-34s %.1f\n", name, (count - before) / 1000.0); }
int main() {
  CompleteSGGenInstr instr(1, 2);
#ifdef OLD_API
  instr.setNodeFamily(getEquidistantNodes());
#else
  instr.setNodeFamily(EquidistantNodes());
#endif
  const SparseGrid sg(instr); const DeltasSparseGrid dsg(instr);
  const SourceFunc f([](const sgpp::base::DataVector& x) { return x[0]; });
  const sgpp::base::DataVector p(2, 0.3);
  GlobalInterpolationOptions off; off.useCrossCallOperatorDataCache = false;
  run("SG interpolate, kept weights", [&] { interpolate(f, p, sg); });
  run("SG interpolate, option off", [&] { interpolate(f, p, sg, off); });
  run("DSG interpolate, option off", [&] { interpolate(f, p, dsg, off); });
  run("SG quadrature (default: off)", [&] { quadrature(f, sg); });
  run("SparseGrid construction d2 L1", [&] { const SparseGrid g(instr); });
}
