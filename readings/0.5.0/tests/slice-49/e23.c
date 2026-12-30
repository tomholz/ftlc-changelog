#define _GNU_SOURCE
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
static uint64_t s = 88172645463325252ull, h = 7;
static uint64_t rnd(void) { s ^= s << 13; s ^= s >> 7; s ^= s << 17; return s; }
static void mix(_Float128 v) { uint64_t u[2]; memcpy(u, &v, 16); h = (h * 31 + u[0]) * 31 + u[1]; }
int main(void) {
  for (int f = 0; f < 3; f++) {
    h = 7;
    for (int e = 50; e < 125; e++)
      for (int i = 0; i < 40; i++) {
        _Float128 x = ((_Float128)rnd() * 0x1p64 + (_Float128)rnd()) * 0x1p-128;
        x = scalbnf128(x, -e);
        mix(f == 0 ? sinf128(x) : f == 1 ? cosf128(x) : tanf128(x));
      }
    printf("%s %016llx\n", f == 0 ? "sin" : f == 1 ? "cos" : "tan", (unsigned long long)h);
  }
}
