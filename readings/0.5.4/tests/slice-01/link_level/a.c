#include <stdio.h>
int sum(const int* p, int n) { int s = 0; for (int i = 0; i < n; i++) s += p[i]; return s; }
int main(void) { int a[5] = {1, 2, 3, 4, 5}; printf("%d\n", sum(a, 5)); }
