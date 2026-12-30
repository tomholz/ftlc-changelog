#include <stdio.h>
__attribute__((noinline)) int f(int n, int p[][n]) { n = 1; return (int)(sizeof(*p) / sizeof(int)) * 100 + p[1][0]; }
int main(void) { int a[2][3] = {{1, 2, 3}, {4, 5, 6}}; printf("%d\n", f(3, a)); }
