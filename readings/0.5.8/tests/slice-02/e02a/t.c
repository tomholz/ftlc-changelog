#include <dlfcn.h>
#include <stdio.h>
#include <stddef.h>
typedef int (*cmp_t)(const void *, const void *);
typedef void (*sort_t)(void *, size_t, size_t, cmp_t);
static int calls;
static int down(const void *a, const void *b) {
  calls++;
  return *(const int *)b - *(const int *)a;
}
int main(void) {
  void *h = dlopen("libc.so.6", RTLD_NOW);
  if (!h) { puts("not loaded"); return 1; }
  sort_t sort = (sort_t)dlsym(h, "qsort");
  int v[5] = {3, 9, 1, 7, 5};
  sort(v, 5, sizeof v[0], down);
  for (int k = 0; k < 5; k++) printf("%d ", v[k]);
  printf("called back: %d\n", calls > 0);
  return 0;
}
