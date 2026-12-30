#include <math.h>
#include <stdio.h>
#include <string.h>
static double (*volatile sd)(double) = sin;
static double (*volatile cd)(double) = cos;
int main(void) {
  unsigned long long h = 14695981039346656037ull;
  for (int i = 1; i <= 1000000; i++) {
    double x = i * 0.0317, r[2] = {sd(x), cd(-x)};
    unsigned long long u[2];
    memcpy(u, r, 16);
    h = (h ^ u[0]) * 1099511628211ull;
    h = (h ^ u[1]) * 1099511628211ull;
  }
  printf("%llx\n", h);
}
