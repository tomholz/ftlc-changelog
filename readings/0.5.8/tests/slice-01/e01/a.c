#include <dlfcn.h>
#include <stdio.h>
int main(void) {
  void* h = dlopen("libm.so.6", RTLD_NOW);
  if (!h) return puts("dlopen failed"), 1;
  double (*c)(double) = (double (*)(double))dlsym(h, "cos");
  printf("%.1f\n", c(0.0));
  return dlclose(h);
}
