#include <stdio.h>
int main(void) {
  long n, m;
  unsigned v;
  __asm__("1: movl $5, %%eax\n2:\n .set d1, 2b-1b\n movq $(2b-1b), %0\n movl %%eax, %1"
          : "=r"(n), "=r"(v) : : "rax");
  __asm__("3: movl $5, %%r9d\n4: movq $(4b-3b), %0" : "=r"(m) : : "r9");
  printf("%ld %ld %u\n", n, m, v);
}
