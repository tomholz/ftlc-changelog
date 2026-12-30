#include <stdio.h>
struct T { int p; union { int i; char c[8]; }; int z; };
struct T a = { .c = "abcdefg", .p = 1, 5, 6 };
struct T b = { .i = 5, .p = 1, { .c = "xy" }, 3 };
struct T d = { .p = 1, { .c = "abcdefg" }, .p = 2, { .i = 9 }, 4 };
int main(void) { printf("%d %d %d %d\n", a.i, a.c[4], a.z, a.p); printf("%d %d %d\n", b.c[0], b.c[2], b.z); printf("%d %d %d %d\n", d.i, d.c[4], d.z, d.p); return 0; }
