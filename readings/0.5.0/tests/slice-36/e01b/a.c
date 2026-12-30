#include <stdio.h>
volatile int out;
__attribute__((noinline)) int work(int n) {
  int s = 0;
  for (int i = 0; i < n; i++) {
    if (i % 3 == 0) out = i;
    else if (i % 5 == 0) out = -i, s++;
    else s += 2;
#ifdef CHANGED
    if (i == 900) out = 7, puts("nine hundred");
#endif
    if (s > 100000) puts("large");
  }
  return s;
}
int main(void) {
  printf("%d\n", work(1000));
  return 0;
}
