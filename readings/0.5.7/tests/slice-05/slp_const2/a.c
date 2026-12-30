#include <stdio.h>
/* four float sums, each with its own factor, in a loop that is not in the first block */
__attribute__((noinline)) void f(float* restrict out, const float* a, int n, int m) {
  for (int j = 0; j < m; j++) {
    float s0 = 0, s1 = 0, s2 = 0, s3 = 0;
    for (int i = 0; i < n; i++) {
      s0 += a[4 * i + 0] * 9.0f;
      s1 += a[4 * i + 1] * 3.0f;
      s2 += a[4 * i + 2] * 5.0f;
      s3 += a[4 * i + 3] * 7.0f;
    }
    out[4 * j] = s0; out[4 * j + 1] = s1; out[4 * j + 2] = s2; out[4 * j + 3] = s3;
  }
}
int main(void) {
  float a[64], o[8];
  for (int i = 0; i < 64; i++) a[i] = i;
  f(o, a, 16, 2);
  for (int i = 0; i < 8; i++) printf("%g ", o[i]);
  puts("");
}
