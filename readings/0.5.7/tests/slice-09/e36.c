#include <stdio.h>
#include <unistd.h>
int main(void) {
  char b[256];
  int r = getlogin_r(b, sizeof b);
  puts(r >= 0 ? "called" : "negative");
  return 0;
}
