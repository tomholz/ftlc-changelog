#define _GNU_SOURCE
#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <sys/ioctl.h>
#include <unistd.h>
int main(void) {
  signal(SIGHUP, SIG_IGN);
  int m = open("/dev/ptmx", O_RDWR | O_NOCTTY);
  int zero = 0, n = 0;
  char name[32];
  ioctl(m, 0x40045431, &zero); /* TIOCSPTLCK */
  ioctl(m, 0x80045430, &n);    /* TIOCGPTN */
  snprintf(name, sizeof name, "/dev/pts/%d", n);
  FILE* f = fopen(name, "w");
  if (!f) return puts("no terminal"), 0;
  int a = fputs("one\n", f);
  close(m);
  int b = fputs("two\n", f);
  printf("%d %d %d\n", a >= 0, b >= 0, ferror(f) != 0);
}
