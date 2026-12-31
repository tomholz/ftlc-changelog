#include <dlfcn.h>
#include <stdio.h>
struct two { int a, b; };
typedef int (*sum_t)(struct two);
typedef int (*apply_t)(sum_t, int);
static int sum(struct two t) { return t.a + t.b; }
int main(void) {
  void *h = dlopen("./liba.so", RTLD_NOW);
  if (!h) { puts("not loaded"); return 1; }
  apply_t apply = (apply_t)dlsym(h, "apply");
  puts("calling");
  fflush(stdout);
  printf("%d\n", apply(sum, 4));
  return 0;
}
