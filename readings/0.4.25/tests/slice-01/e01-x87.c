#include <stdio.h>
int main(void) {
  double pi, r, a = 9.0; short cw = 0;
  __asm__("fldpi\n\tfstpl %0" : "=m"(pi));
  __asm__("fldl %1\n\tfsqrt\n\tfld1\n\tfaddp %%st, %%st(1)\n\tfstpl %0" : "=m"(r) : "m"(a));
  __asm__("fstcw %0" : "=m"(cw));
  printf("%.6f %.1f %d\n", pi, r, cw != 0);
}
