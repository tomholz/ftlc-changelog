#include <stdio.h>
#include <time.h>
int main(void) {
  volatile time_t a = 0x7fffffffffffffffL, b = -0x7fffffffffffffffL;
  printf("%.0f %.0f\n", difftime(a, b), difftime(b, a));
  return 0;
}
