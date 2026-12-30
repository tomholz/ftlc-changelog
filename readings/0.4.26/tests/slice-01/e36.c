#include <stdio.h>
struct In { int k, l; };
struct S { long pad[4]; int a[3]; struct In in; };
int take(struct In v, const int *a) { return v.k * 10 + a[1]; }
int main(int c, char **v) {
    struct S x = {{0}, {1, 2, 3}, {4, 5}}, y = {{0}, {6, 7, 8}, {9, 3}};
    struct In t = (c > 5 ? x : y).in;
    int r = take((c ? x : y).in, (c > 3 ? x : y).a);
    int s = 0;
    for (int i = 0; i < 3; ++i) s = s * 10 + (i & 1 ? x : y).a[i];
    (c ? x : y).a[0] = 77;
    printf("%d %d %d %d %d\n", t.k, r, s, x.a[0], (int)sizeof((c ? x : y).a));
}
