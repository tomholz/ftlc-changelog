#include <stdio.h>
int impl(int x) __asm__("impl_sym");
int impl(int x) { return x + 1; }
int tramp(int x);
__asm__(".text\n.globl tramp\ntramp:\n\tjmp impl_sym\n");
int main(void) { printf("%d\n", tramp(41)); }
