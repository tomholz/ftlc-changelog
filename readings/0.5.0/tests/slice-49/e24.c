#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
static float mk(uint32_t u) { float f; memcpy(&f, &u, 4); return f; }
int main(void) {
  int ds = 0, dc = 0, n = 0;
  for (uint32_t u = 0x39800000; u < 0x7f800000; u += 997) {
    float x = mk(u);
    ds += sinf(x) != (float)sin((double)x);
    dc += cosf(x) != (float)cos((double)x);
    n++;
  }
  printf("of %d arguments, not correctly rounded: sinf %d cosf %d\n", n, ds, dc);
}
