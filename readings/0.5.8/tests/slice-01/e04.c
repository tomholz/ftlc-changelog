#include <stdio.h>
static int twice(int x) { return 2 * x; }
int main(void) {
  int (*p)(int) = __builtin_ftl_callback(twice);
  printf("%d %d\n", (unsigned long)p >= 0x10000, p(21));
}
