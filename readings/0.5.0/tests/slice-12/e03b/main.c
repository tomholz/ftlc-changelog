#include <stdio.h>
int v = 7, *pv = &v;
int f(void) { return *pv; }
int (*pf)(void) = f;
int main(void) { printf("%d %d\n", pf(), pv == &v); return 0; }
