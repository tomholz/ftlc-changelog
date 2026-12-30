#include <stdio.h>
#include <stdlib.h>
__attribute__((noinline)) int f(int n) { int s = 0; for (int i = 0; i < n; ++i) { if (i % 3) s += i; if (i % 7 == 2) s -= 2; } return s; }
int main(int c, char** v) { (void)v; printf("%d\n", f(c * 1000)); return 0; }
