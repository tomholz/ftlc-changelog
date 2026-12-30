#include <complex.h>
#include <stdio.h>
int main(void) {
  int inexact = 0;
  for (int a = 1; a < 40; a++)
    for (int b = 1; b < 40; b++)
      for (int c = 1; c < 40; c++) {
        volatile double complex p = CMPLX(a, b), q = CMPLX(c, a + 7);
        volatile double complex m = CMPLX(a * c - b * (a + 7), a * (a + 7) + b * c);
        double complex r = m / q;
        inexact += creal(r) != creal(p) || cimag(r) != cimag(p);
      }
  printf("quotients that should be exact and are not: %s\n", inexact ? "some" : "none");
}
