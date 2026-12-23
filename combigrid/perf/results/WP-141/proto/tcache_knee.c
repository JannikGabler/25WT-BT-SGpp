// WP-141: ns per (allocate + free) of k chunks of the same size held at once (all allocated, then all freed): shows after how
// many chunks per size class glibc's tcache overflows, for malloc and posix_memalign(64).
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
static double now(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec * 1e9 + t.tv_nsec; }
int main(void) {
  const size_t sizes[] = {16, 24, 40, 64, 128};
  for (int al = 0; al < 2; al++) for (int s = 0; s < 5; s++) {
    printf("%s size %3zu:", al ? "posix_memalign(64)" : "malloc            ", sizes[s]);
    for (int k = 1; k <= 24; k++) {
      void* p[24]; const int n = 50000;
      const double t0 = now();
      for (int i = 0; i < n; i++) {
        for (int j = 0; j < k; j++) { if (al) { if (posix_memalign(&p[j], 64, sizes[s])) return 1; } else p[j] = malloc(sizes[s]); __asm__ volatile("" : : "r"(p[j]) : "memory"); }
        for (int j = 0; j < k; j++) free(p[j]);
      }
      printf(" %d:%.0f", k, (now() - t0) / n / k);
    }
    printf("\n");
  }
}
