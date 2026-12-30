#include <math.h>
#include <stdio.h>
#include <string.h>
static double (*volatile rd)(double, double) = remainder;
int main(void) {
  unsigned long long h = 14695981039346656037ull;
  for (int i = -1000; i <= 1000; i++)
    for (int j = 1; j < 300; j++) {
      double r = rd(i * (j & 1 ? 0.75 : 1e200), (j - 150.5) * (j & 2 ? 0.5 : 1e-300));
      unsigned long long u;
      memcpy(&u, &r, 8);
      h = (h ^ u) * 1099511628211ull;
    }
  printf("%llx %d %g %g\n", h, isnan(rd(1, 0)) != 0, rd(5e-324, 1e-323), rd(1.7e308, -1.1e308));
}
