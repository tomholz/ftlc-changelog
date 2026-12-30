#include <stdio.h>
volatile long long far = 1LL << 32;
int main(void) {
  volatile int one = 1;
  int r = one << far;
  (void)r;
  puts("done");
  return 0;
}
