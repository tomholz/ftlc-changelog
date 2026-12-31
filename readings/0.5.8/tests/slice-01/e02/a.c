#include <dlfcn.h>
#include <stdio.h>
static int down(const void* a, const void* b) { return *(const int*)b - *(const int*)a; }
int main(void) {
  void* h = dlopen("libc.so.6", RTLD_NOW);
  if (!h) return puts("dlopen failed"), 1;
  void (*sort)(void*, size_t, size_t, int (*)(const void*, const void*)) =
      (void (*)(void*, size_t, size_t, int (*)(const void*, const void*)))dlsym(h, "qsort");
  int v[] = {2, 5, 1, 4};
  sort(v, 4, sizeof v[0], down);
  printf("%d %d %d %d\n", v[0], v[1], v[2], v[3]);
}
