#include <stdio.h>
__attribute__((noinline)) void f(float* p, float* q, const float* c) {
  float c0 = c[0], c1 = c[1], c2 = c[2], c3 = c[3];
  q[0] = c0 * 3; q[1] = c1 * 3; q[2] = c2 * 3; q[3] = c3 * 3;
  p[0] = p[0] * 2; p[1] = p[1] * 2; p[2] = p[2] * 2; p[3] = p[3] * 2;
}
int main(void) {
  float a[4] = {100, 200, 300, 400}, c[4] = {1, 2, 3, 4};
  f(a, a, c);
  printf("%g %g %g %g\n", a[0], a[1], a[2], a[3]);
}
