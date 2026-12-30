#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(void) {
  size_t n = 3000000, k = 100000;
  char *h = (char *)malloc(n + 1), *m = (char *)malloc(k + 1);
  memset(h, 'a', n); h[n] = 0;
  memset(m, 'A', k); m[k - 1] = 'b'; m[k] = 0;
  printf("%d\n", strcasestr(h, m) == 0);
  h[n - 1] = 'B';
  printf("%ld\n", (long)(strcasestr(h, m) - h));
}
