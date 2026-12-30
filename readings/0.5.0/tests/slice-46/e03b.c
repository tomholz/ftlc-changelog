#include <stdio.h>
int main(void) {
  unsigned long a = 0;
  __asm__ volatile("movq $1f, %0\n1:" : "=r"(a));
  printf("%d\n", a != 0);
  return 0;
}
