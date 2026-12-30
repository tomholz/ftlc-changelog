#include <stdio.h>
int main(void) {
  unsigned short s = 0xffff;
  __asm__("fninit\n\tfnstsw" : "=a"(s));
  printf("%u\n", s);
}
