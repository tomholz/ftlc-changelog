#include <stdio.h>
int value = 7;
int main(void) {
  unsigned long a = 0;
  __asm__ volatile("movq %1, %0" : "=r"(a) : "i"(&value));
  printf("%d\n", a != 0);
  return 0;
}
