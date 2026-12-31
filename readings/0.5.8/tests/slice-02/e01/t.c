#define _GNU_SOURCE
#include <dlfcn.h>
#include <stdio.h>
int main(void) {
  void *h = dlopen("libm.so.6", RTLD_NOW);
  if (!h) { printf("not loaded, message: %d\n", dlerror() != 0); return 1; }
  double (*cube_root)(double) = (double (*)(double))dlsym(h, "cbrt");
  if (!cube_root) { puts("no cbrt"); return 2; }
  printf("cbrt(27)=%.1f\n", cube_root(27.0));
  Dl_info i;
  printf("dladdr found: %d\n", dladdr(dlsym(h, "cbrt"), &i) != 0 && i.dli_fname != 0);
  printf("missing symbol: %d", dlsym(h, "no_such_name_here") == 0);
  printf(" message: %d\n", dlerror() != 0);
  printf("missing library: %d\n", dlopen("libno_such_library.so.9", RTLD_NOW) == 0);
  printf("closed: %d\n", dlclose(h));
  return 0;
}
