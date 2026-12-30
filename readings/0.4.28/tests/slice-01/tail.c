#include <stdio.h>
#include <stdlib.h>
__attribute__((noinline)) int all_below(const unsigned char* p, long n, int limit) {
  if (n == 0) return 1;
  if (p[0] >= limit) return 0;
  if (all_below(p + 1, n - 1, limit)) return 1;
  return 0;
}
int main(void) {
  long n = 20000000;
  unsigned char* p = calloc((size_t)n, 1);
  printf("%d\n", all_below(p, n, 5));
}
