#define _GNU_SOURCE
#include <signal.h>
#include <stdio.h>
int main(void) {
  struct sigevent e = {0};
  e._sigev_un._tid = 7;
  printf("%d %d\n", (int)sizeof e, e._sigev_un._tid);
}
