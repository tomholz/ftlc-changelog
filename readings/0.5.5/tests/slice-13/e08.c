#define _GNU_SOURCE
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
int main(void) {
  char a[] = "fXXXXXX.txt", b[] = "gXXXXXX.c";
  int f = mkstemps(a, 4), g = mkostemps(b, 2, O_CLOEXEC);
  printf("%d %s\n", f >= 0, a + 7);
  printf("%d %s\n", g >= 0, b + 7);
  unlink(a), unlink(b);
}
