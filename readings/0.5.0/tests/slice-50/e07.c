#include <fenv.h>
#include <stdio.h>
#include <string.h>
int main(void) {
  unsigned long long h = 14695981039346656037ull, s = 88172645463325252ull;
  int modes[4] = {FE_TONEAREST, FE_UPWARD, FE_DOWNWARD, FE_TOWARDZERO};
  for (int i = 0; i < 400000; i++) {
    fesetround(modes[i & 3]);
    unsigned long long w[4];
    for (int j = 0; j < 4; j++) s ^= s << 13, s ^= s >> 7, s ^= s << 17, w[j] = s;
    if (i & 4) w[3] = (w[1] & 0xffff000000000000ull) + ((unsigned long long)(i % 120) << 48) ^ (w[3] >> 16);
    volatile __float128 a, b;
    memcpy((void*)&a, w, 16), memcpy((void*)&b, w + 2, 16);
    double dd;
    memcpy(&dd, w, 8);
    __float128 r[5] = {a + b, a - b, a * b, a / b, dd};
    for (int j = 0; j < 5; j++) {
      unsigned long long u[2];
      if (r[j] != r[j]) continue;
      memcpy(u, &r[j], 16);
      h = (h ^ u[0]) * 1099511628211ull, h = (h ^ u[1]) * 1099511628211ull;
    }
  }
  fesetround(FE_TONEAREST);
  printf("%llx\n", h);
}
