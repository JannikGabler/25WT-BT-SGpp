// WP-141: LD_PRELOAD shim, measurement only: base's operator new aligned to 64 bytes for allocations of at least MIN_ALIGNED
// bytes only, plain malloc (16 bytes) below (WP-33, option (c)). Build: gcc -O2 -shared -fPIC -DMIN_ALIGNED=1024 ... -ldl
#define _GNU_SOURCE
#include <dlfcn.h>
#include <errno.h>
#include <stdlib.h>
static int (*real)(void**, size_t, size_t);
__attribute__((constructor)) static void init(void) { real = dlsym(RTLD_NEXT, "posix_memalign"); }
int posix_memalign(void** p, size_t a, size_t s) {
  if (s < MIN_ALIGNED && a <= 64) { *p = malloc(s); return *p ? 0 : ENOMEM; }
  if (!real) init();
  return real(p, a, s);
}
