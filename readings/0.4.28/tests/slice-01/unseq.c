#include <stdio.h>
static int n;
__attribute__((noinline)) int next(void) [[unsequenced]];
int next(void) { return ++n; }
[[unsequenced]] int next2(void);
__attribute__((noinline)) int next2(void) { return ++n; }
int main(void) {
  int a = next(), b = next();
  int c = next2(), d = next2();
  printf("%d %d %d %d\n", a, b, c, d);
}
