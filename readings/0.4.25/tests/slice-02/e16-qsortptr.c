#include <stdio.h>
#include <stdlib.h>
int a[6] = {6, 5, 4, 3, 2, 1}, outside;
int cmp(const void* x, const void* y) {
  const int *p = x, *q = y;
  if (p < a || p >= a + 6 || q < a || q >= a + 6) ++outside;
  return (*p > *q) - (*p < *q);
}
int main(void) { qsort(a, 6, sizeof *a, cmp); printf("%d %d %d\n", a[0], a[5], outside); }
