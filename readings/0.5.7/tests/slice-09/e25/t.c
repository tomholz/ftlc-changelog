#include <math.h>
#include <stdio.h>
int main(void) {
  long double (*volatile next)(long double, long double) = nextafterl;
  long double (*volatile ld)(long double, int) = ldexpl;
  long double (*volatile fr)(long double, int*) = frexpl;
  long double (*volatile cs)(long double, long double) = copysignl;
  long double (*volatile md)(long double, long double*) = modfl;
  long double v = 1.0L + 0x1p-60L, i;
  int e;
  printf("%La\n", next(1.0L, 2.0L));
  printf("%La\n", ld(v, 3));
  printf("%La\n", fr(v, &e));
  printf("%La\n", cs(v, -1.0L));
  printf("%La\n", md(v, &i));
  return 0;
}
