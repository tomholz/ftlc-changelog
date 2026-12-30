#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <sys/resource.h>
int main(void) {
  struct rlimit r = {0, 0};
  double v[3];
  setrlimit(RLIMIT_NOFILE, &r); /* no file can be opened from here on */
  printf("%d\n", getloadavg(v, 3));
}
