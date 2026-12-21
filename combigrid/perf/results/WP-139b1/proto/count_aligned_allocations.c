#define _GNU_SOURCE
#include <dlfcn.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdatomic.h>
static atomic_long hist[64];
static int (*real)(void**, size_t, size_t);
int posix_memalign(void** p, size_t a, size_t s) {
  if (!real) real = dlsym(RTLD_NEXT, "posix_memalign");
  int b = 0; size_t t = s; while (t > 1) { t >>= 1; b++; }
  atomic_fetch_add(&hist[b], 1);
  return real(p, a, s);
}
__attribute__((destructor)) static void dump(void) {
  for (int i = 0; i < 64; i++) if (hist[i]) fprintf(stderr, "size 2^%d..: %ld\n", i, (long)hist[i]);
}
