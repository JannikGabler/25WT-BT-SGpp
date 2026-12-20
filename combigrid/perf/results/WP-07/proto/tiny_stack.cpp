// WP-07: does the cost of interpolate on a 1-tensor-grid cc grid at 16 threads depend on the
// position of the caller's stack frame in its cache line (false sharing on the stack between the
// master's locals and the variables the team reads), or on the heap addresses? Public API only.
#include <alloca.h>
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <memory>
#include <sgpp_combigrid.hpp>
#include <vector>
namespace cg = sgpp::combigrid;
using Clock = std::chrono::steady_clock;
[[gnu::noinline]] double measure(const cg::SourceFunc& f, const sgpp::base::DataVector& p,
                                 const cg::SparseGrid& grid, const size_t shift) {
  volatile char* const pad = static_cast<volatile char*>(alloca(shift + 16));
  pad[0] = 0;
  std::vector<double> samples;
  for (int s = 0; s < 11; s++) {
    const auto t0 = Clock::now();
    for (int i = 0; i < 3000; i++) {
      volatile double r = cg::interpolate(f, p, grid);
      (void)r;
    }
    samples.push_back(std::chrono::duration<double, std::micro>(Clock::now() - t0).count() / 3000);
  }
  std::ranges::nth_element(samples, samples.begin() + 5);
  return samples[5];
}
int main() {
  cg::CompleteSGGenInstr instr(0, 1);
  instr.setNodeFamily(cg::getClenshawCurtisNodes());
  instr.setLvl2GPCntFunc(cg::doublingLvl2GPCntFunction);
  instr.setBoundaryLevelOffset(0);
  const cg::SparseGrid grid(instr);
  const cg::SourceFunc f([](const sgpp::base::DataVector& x) { return x[0]; });
  const sgpp::base::DataVector p(1, 0.3141);
  measure(f, p, grid, 0);
  std::printf("stack shift 0 16 ... 112 B:");
  for (size_t shift = 0; shift < 128; shift += 16) std::printf(" %5.2f", measure(f, p, grid, shift));
  std::printf("\nheap shift (k held 32 B blocks, k = 0 ... 7):");
  std::vector<std::unique_ptr<char[]>> held;
  for (int k = 0; k < 8; k++) {
    std::printf(" %5.2f", measure(f, p, grid, 0));
    held.emplace_back(new char[24]);
  }
  std::printf("\n");
}
