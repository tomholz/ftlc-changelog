#include <stdio.h>
struct T { int k; union { long x; char y[8]; struct { int p, q; }; }; int z; };
union V { int a[2]; char c; };
static struct T t = {1, .x = -1, 9, .p = 5};
static struct T u = {.q = 7, .x = 2, 4};
static struct T w = {.x = 2, .k = 3, {.p = 8}, 6};
static union V v[2] = {[0].a = {1, 2}, [0].c = 5, [1] = {.c = 3, .a[1] = 4}};
int main(void) {
    printf("%d %d %d %d\n", t.k, t.p, t.q, t.z);
    printf("%d %d %d %d\n", u.k, u.p, u.q, u.z);
    printf("%d %d %d %d\n", w.k, w.p, w.q, w.z);
    printf("%d %d %d %d\n", v[0].c, v[0].a[1], v[1].a[0], v[1].a[1]);
}
