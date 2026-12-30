#define _GNU_SOURCE 1
#include <stdio.h>
#include <stdlib.h>
int main(void) {
  int (*a)(int) = posix_openpt;
  int (*b)(int) = grantpt;
  int (*c)(int) = unlockpt;
  char* (*d)(int) = ptsname;
  printf("%d\n", a && b && c && d);
  return 0;
}
