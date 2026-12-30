#include <signal.h>
#include <stdio.h>
#include <unistd.h>
static void on(int s) { (void)s; write(1, "SIGSEGV\n", 8); _exit(0); }
int (*volatile fp)(int);
int main(void) {
  signal(SIGSEGV, on);
  int r = fp(3);
  printf("returned %d\n", r);
  return 1;
}
