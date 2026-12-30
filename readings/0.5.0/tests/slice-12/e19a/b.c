#include <stdio.h>
#include <stdlib.h>
__attribute__((noinline)) int f(int n) { int s = 0; for (int i = 0; i < n; ++i) if (i % 3) s += i; return s; }
__attribute__((noinline)) int g(int n) { return n > 5 ? n * 3 : n - 1; }
int main(int c, char** v) { (void)v; printf("%d %d\n", f(c * 1000), g(c)); return 0; }
