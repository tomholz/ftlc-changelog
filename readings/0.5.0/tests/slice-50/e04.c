#include <math.h>
#include <stdio.h>
#include <string.h>
typedef double (*D)(double);
typedef long double (*L)(long double);
static volatile D d[5] = {asinh, acosh, atanh, log10, log1p};
static volatile L l[5] = {asinhl, acoshl, atanhl, log10l, log1pl};
/* per function: how many double results are not the rounded long double result, and a hash of the results */
int main(void) {
  for (int k = 0; k < 5; k++) {
    int bad = 0;
    unsigned long long h = 14695981039346656037ull, u;
    for (int i = 1; i <= 200000; i++) {
      double x = k == 2 ? i / 200001.0 : k == 1 ? 1 + i * 0.0021 : i * 0.00029;
      double r = d[k](x);
      bad += r != (double)l[k](x);
      memcpy(&u, &r, 8);
      h = (h ^ u) * 1099511628211ull;
    }
    printf("%d:%d:%llx ", k, bad, h);
  }
  puts("");
}
