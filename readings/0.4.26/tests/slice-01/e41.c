#include <stdio.h>
struct In { int a, b, c; };
struct Out { struct In in; int z; };
int main(void) {
    struct Out o = {.in = {1, 2, 3}, .in.b = 9, .z = 4};
    struct Out q = {{1, 2, 3}, .in.c = 8, 5};
    struct In r[2] = {[0] = {1, 2, 3}, [0].b = 7, 6};
    struct Out s = {.in.c = 3, .in = 5, 6};
    printf("%d %d %d %d | %d %d %d %d | %d %d %d %d | %d %d %d\n", o.in.a, o.in.b, o.in.c, o.z, q.in.a, q.in.b, q.in.c, q.z,
           r[0].a, r[0].b, r[0].c, r[1].a, s.in.a, s.in.b, s.in.c);
}
