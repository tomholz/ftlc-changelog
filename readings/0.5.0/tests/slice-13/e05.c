#include <stdio.h>
__attribute__((noinline)) int f(int a[static 4]) { return a == 0 ? 1 : 2; }
int main(void) { int v[4] = {0}; printf("%d\n", f(v)); }
