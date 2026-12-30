#define _GNU_SOURCE
#include <errno.h>
#include <locale.h>
#include <stdio.h>
int main(void) {
  locale_t a = newlocale(LC_ALL_MASK, "C.UTF-8", (locale_t)0);
  errno = 0;
  locale_t b = newlocale(LC_ALL_MASK, "xx_NOWHERE", (locale_t)0);
  printf("%d %d %d\n", a != (locale_t)0, b != (locale_t)0, errno == ENOENT);
  return 0;
}
