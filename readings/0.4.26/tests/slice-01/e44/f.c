#include <stdio.h>
struct Big { long a[4]; };
typedef int (*F)(struct Big);
typedef int (*G)(int);
int use(struct Big b) { return (int)b.a[0]; }
__attribute__((noinline)) G conv(F f) { return (G)f; }
int main(int c, char **v) { G g = conv(use); if (c > 40) printf("%d\n", g(3)); puts("end"); }
