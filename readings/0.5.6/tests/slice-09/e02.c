#include <float.h>
#include <math.h>
#include <stdio.h>

int main(void) {
  volatile long double x = LDBL_MAX, y = 0x1.8p+16383L;
  printf("%La %La\n", cbrtl(x), cbrtl(y));
  return 0;
}
