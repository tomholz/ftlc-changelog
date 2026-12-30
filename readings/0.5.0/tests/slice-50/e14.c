#include <fenv.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
typedef float (*F)(float);
static volatile F f[9] = {sinhf, coshf, tanhf, expm1f, log1pf, log10f, asinhf, acoshf, atanhf};
/* one hash per function and rounding mode, over all magnitudes */
int main(void) {
  int modes[3] = {FE_UPWARD, FE_DOWNWARD, FE_TOWARDZERO};
  for (int k = 0; k < 9; k++) {
    for (int m = 0; m < 3; m++) {
      unsigned h = 2166136261u;
      fesetround(modes[m]);
      for (unsigned u = 1; u < 0xff800000u; u += 40009) {
        float x, r;
        memcpy(&x, &u, 4);
        r = f[k](x);
        unsigned w = 0;
        if (r == r) memcpy(&w, &r, 4);
        h = (h ^ w) * 16777619u;
      }
      fesetround(FE_TONEAREST);
      printf("%x ", h);
    }
  }
  puts("");
}
