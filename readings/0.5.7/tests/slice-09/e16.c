#include <signal.h>
#include <stdio.h>
int main(void) {
  sig_t h = SIG_DFL;
  puts(h == SIG_DFL ? "ok" : "no");
  return 0;
}
