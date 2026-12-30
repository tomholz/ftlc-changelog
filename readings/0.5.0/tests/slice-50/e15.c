#include <math.h>
#include <stdio.h>
typedef __float128 Q;
static double (*volatile f[3])(double) = {log1p, log10, acosh};
static double (*volatile lg)(double) = log;
/* logarithm in 128-bit arithmetic: one Newton step from the double result */
static Q qlog(Q v) {
  double y = lg((double)v);
  Q t = (Q)y / 1024, e = 1, term = 1;
  for (int i = 1; i < 16; i++) term = term * t / i, e += term;
  for (int i = 0; i < 10; i++) e *= e;
  Q d = (v - e) / e;
  return y + d - d * d / 2;
}
static Q qsqrt(Q v) {
  Q r = sqrt((double)v);
  for (int i = 0; i < 3; i++) r = (r + v / r) / 2;
  return r;
}
/* how many results are not the correctly rounded ones */
int main(void) {
  for (int k = 0; k < 3; k++) {
    int bad = 0;
    for (int i = 1; i <= 20000; i++) {
      double x = k == 2 ? 1.5 + i * 0.0021 : k == 1 ? i * 0.0137 : i * 0.00029;
      Q r = k == 0 ? qlog((Q)1 + x) : k == 1 ? qlog(x) * ((Q)0x1.bcb7b1526e50ep-2 + 0x1.95355baaafad4p-57)
                                       : qlog(x + qsqrt((Q)x * x - 1));
      bad += f[k](x) != (double)r;
    }
    printf("%d:%d ", k, bad);
  }
  puts("");
}
