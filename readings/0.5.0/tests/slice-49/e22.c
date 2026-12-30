#include <math.h>
#include <stdint.h>
#include <stdio.h>
static uint64_t s = 88172645463325252ull;
static uint64_t rnd(void) { s ^= s << 13; s ^= s >> 7; s ^= s << 17; return s; }
int main(void) {
  double worst = 0;
  int differ = 0;
  for (int i = 0; i < 200000; i++) {
    double x = ldexp((double)(rnd() >> 11), -53 - (int)(rnd() % 12));
    if (i & 1) x = -x;
    if (x <= -1) continue;
    double y = log1p(x);
    long double t = log1pl((long double)x);
    double u = nextafter(fabs(y), INFINITY) - fabs(y);
    double e = (double)(fabsl((long double)y - t) / u);
    if (e > worst) worst = e;
    differ += y != (double)t;
  }
  printf("largest error below 0.6 ulp: %d; more than 2%% not correctly rounded: %d\n", worst < 0.6, differ > 4000);
}
