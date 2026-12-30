#include <stdio.h>
union U { struct { int a, b; } s; int i; long l; };
struct T { int k; union { int x; char y[4]; }; int z; };
int main(void) {
    union U u = {.s.b = 7, .i = 3};
    struct T t = {1, .x = 0x01020304, .y = {5}, 9};
    static union U v = {.l = -1, .i = 2};
    printf("%d %d %d %d %d %ld\n", u.i, t.k, t.y[0], t.z, v.i, (long)v.i);
}
