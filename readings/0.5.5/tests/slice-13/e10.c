#define _GNU_SOURCE
#include <stdio.h>
#include <sys/stat.h>
#include <errno.h>
int main(void) {
  int r = lchmod("no-such-file", 0600);
  printf("%d %d\n", r, errno == ENOENT);
}
