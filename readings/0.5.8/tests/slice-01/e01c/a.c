#include <dlfcn.h>
#include <stdio.h>
#include <stdlib.h>
int main(void) {
  void* h = dlopen("libc.so.6", RTLD_NOW);
  if (!h) return puts("dlopen failed"), 1;
  div_t (*d)(int, int) = (div_t (*)(int, int))dlsym(h, "div");
  div_t r = d(7, 2);
  printf("%d %d\n", r.quot, r.rem);
}
