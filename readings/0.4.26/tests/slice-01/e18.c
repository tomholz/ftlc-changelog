#include <stdio.h>
struct S { int a[5]; };
struct T { char c[3]; };
_Atomic struct S s;
_Atomic struct T t;
int take(struct S x) { return x.a[4]; }
int main(void) {
    struct S v = {{1, 2, 3, 4, 5}}, w;
    s = v; w = s;
    printf("%d %d %d %d\n", w.a[4], take(s), _Generic(&s, struct S *: 2, default: 1), _Generic(&t, struct T *: 2, default: 1));
}
