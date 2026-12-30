#include <fenv.h>
#include <stdio.h>
#include <math.h>
int main(void) {
  volatile double src = 1.5, big = 1e300;
  double d = src, e = big;
  feclearexcept(FE_ALL_EXCEPT);
  __asm__ volatile("" : : "x"(d) : "memory");
  int a = fetestexcept(FE_INEXACT) != 0;
  __asm__ volatile("" : : "x"(e) : "memory");
  int b = fetestexcept(FE_INVALID) != 0;
  printf("inexact %d invalid %d\n", a, b);
}
