#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
static uint64_t x = 88172645463325252ull;
static uint64_t rnd(void) { x ^= x << 13; x ^= x >> 7; x ^= x << 17; return x; }
static double mk(uint64_t u) { double d; memcpy(&d, &u, 8); return d; }
static uint64_t bits(double d) { uint64_t u; memcpy(&u, &d, 8); return d != d ? 1 : u; }
int main(void) {
  /* the low three bits of the quotient of a = k*b + small are those of k */
  int wrong = 0;
  for (int i = 0; i < 200000; i++) {
    int64_t k = (int64_t)(rnd() % 1000000), b = 3 + (int64_t)(rnd() % 1000000000);
    int64_t r = (int64_t)(rnd() % (uint64_t)b) - b / 2;
    if (2 * r == b || 2 * r == -b || k * b + r < 0) continue;
    int q;
    double v = remquo((double)(k * b + r), (double)b, &q);
    wrong += v != (double)r || (q & 7) != (k & 7);
  }
  printf("wrong results with integers: %s\n", wrong ? "some" : "none");
  uint64_t h = 7, hq = 7;
  for (int i = 0; i < 200000; i++) {
    double a = mk(rnd()), b = i % 2 ? mk(rnd()) : a * (double)(rnd() % 4096) / 512.0;
    int q = 99;
    double v = remquo(a, b, &q);
    h = h * 31 + bits(v);
    if (v == v) hq = hq * 31 + (uint64_t)(q & 7);
  }
  printf("random bits: remainder %016llx quotient %016llx\n", (unsigned long long)h, (unsigned long long)hq);
  double t[] = {0x1p-1074, 0x3p-1074, 0x5p-1074, 0x1p1023, 0x1.8p1023, 0x1.fffffffffffffp1023, 1.0, -0.0, 0x1p-1022};
  for (int i = 0; i < 9; i++) {
    for (int j = 0; j < 9; j++) {
      int q = 99;
      double v = remquo(t[i], t[j], &q);
      if (v == v) h = h * 31 + bits(v), hq = hq * 31 + (uint64_t)(q & 7);
    }
  }
  printf("extremes: remainder %016llx quotient %016llx\n", (unsigned long long)h, (unsigned long long)hq);
}
