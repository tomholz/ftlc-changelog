#include <stdio.h>
struct T { int k; union { long x; char y[8]; struct { int p, q; }; }; int z; };
static struct T t = {.p = 5, .q = 6, .k = 3, 2, 4};
static struct T u = {.y = {1, 2, 3, 4, 5, 6}, .k = 3, {7}, 8};
static struct T w = {.q = 9, .k = 3, {}, 8};
int main(void) {
    printf("%d %d %d %d\n", t.k, t.p, t.q, t.z);
    printf("%d %d %d %d\n", u.k, u.p, u.q, u.z);
    printf("%d %d %d %d\n", w.k, w.p, w.q, w.z);
}
