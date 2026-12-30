#include <stdio.h>
__attribute__((noinline)) int count_setjmp(int x) { return x + 1; }
__attribute__((noinline)) int pass(int x) { __attribute__((musttail)) return count_setjmp(x * 2); }
int main(void) { printf("%d\n", pass(4)); return 0; }
