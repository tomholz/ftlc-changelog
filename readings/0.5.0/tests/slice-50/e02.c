#include <math.h>
#include <stdio.h>
typedef float (*F)(float);
typedef double (*D)(double);
static volatile F f[9] = {sinhf, coshf, tanhf, expm1f, log1pf, log10f, asinhf, acoshf, atanhf};
static volatile D d[9] = {sinh, cosh, tanh, expm1, log1p, log10, asinh, acosh, atanh};
/* how many float results are not the rounded double result */
int main(void) {
  for (int k = 0; k < 9; k++) {
    int bad = 0;
    for (int i = 1; i <= 300000; i++) {
      float x = k == 8 ? i / 300001.0f : k == 7 ? 1 + i * 0.0021f : i * 0.00029f;
      bad += f[k](x) != (float)d[k](x);
      if (k != 5 && k != 7 && k != 4) bad += f[k](-x) != (float)d[k](-x);
    }
    printf("%d:%d ", k, bad);
  }
  puts("");
}
