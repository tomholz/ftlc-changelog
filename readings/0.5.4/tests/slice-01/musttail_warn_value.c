#include <stdio.h>
int f(int x) { __attribute__((musttail)) return x + 1; }
int main(void) { printf("%d\n", f(1)); }
