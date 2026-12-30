#include <math.h>
#include <stdio.h>
int main(void) {
  volatile double x[] = {-0x1.6ef82e3a1b282p-6, 0x1.6e594294e2d3ep-6, 0x1.d5ce634d2f87cp-6, 0x1p-6, -0x1p-7, 0x1p-40};
  for (int i = 0; i < 6; i++) printf("%a %a\n", x[i], erfc(x[i]));
}
