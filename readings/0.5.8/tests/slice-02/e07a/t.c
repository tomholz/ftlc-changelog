#include <dlfcn.h>
#include <stdio.h>
#include <stdlib.h>
typedef ldiv_t (*divide_t)(long, long);
int main(void) {
  void *h = dlopen("libc.so.6", RTLD_NOW);
  if (!h) { puts("not loaded"); return 1; }
  divide_t f = (divide_t)dlsym(h, "ldiv");
  puts("calling");
  fflush(stdout);
  ldiv_t r = f(17, 5);
  printf("%ld %ld\n", r.quot, r.rem);
  return 0;
}
