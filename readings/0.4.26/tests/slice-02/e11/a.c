#include <stdio.h>
typedef struct { double d[4]; } V;
typedef int (*F)(int, V);
typedef int (*G)(int);
static int f(int a, V v) { return a + (int)v.d[0]; }
int call(F p) { G g = (G)p; return g(1); }
int main(int c, char** v) { if (c > 5) return call(f); puts("ok"); return 0; }
