#include <fenv.h>
#include <math.h>
#include <stdio.h>
int main(void) {
  volatile double x = 10, y = 3;
  int q;
  feclearexcept(FE_ALL_EXCEPT);
  volatile double r = remquo(x, y, &q);
  int f = fetestexcept(FE_INEXACT);
  printf("%g %d inexact raised: %d\n", r, q, f != 0);
}
