#include <errno.h>
#include <stdio.h>
int main(void) {
  volatile int p = 2147483640;
  errno = 0; int a = snprintf(0, 0, "%.*d", p, 1); int ea = errno == EOVERFLOW;
  errno = 0; int b = snprintf(0, 0, "%.*f", p, 1.0); int eb = errno == EOVERFLOW;
  int c = snprintf(0, 0, "%d", 12);
  printf("%d %d %d %d %d\n", a, ea, b, eb, c);
}
