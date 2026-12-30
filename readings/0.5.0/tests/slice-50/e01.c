#include <math.h>
#include <stdio.h>
#include <string.h>
static float (*volatile sf)(float) = sinf;
static float (*volatile cf)(float) = cosf;
static double (*volatile sd)(double) = sin;
static double (*volatile cd)(double) = cos;
/* how many float results are not the rounded double result */
int main(void) {
  int bs = 0, bc = 0, far = 0;
  for (int i = 1; i <= 2000000; i++) {
    float x = (float)i * 0.00137f;
    float a = sf(x), b = (float)sd(x), c = cf(x), d = (float)cd(x);
    bs += a != b, bc += c != d;
    far += fabsf(a - b) > 1.3e-7f || fabsf(c - d) > 1.3e-7f;
  }
  printf("sinf %d cosf %d far %d\n", bs, bc, far);
}
