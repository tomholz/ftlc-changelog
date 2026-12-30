#include <stdio.h>
int main(void) {
  volatile double a = 1e-30, b = 5e-324, c = 1e-20;
  printf("%.3f %.0f %.19f %f\n", a, b, c, -a);
}
