#include <stdio.h>
struct S { int a, b; };
int main(void) {
    _Atomic auto x = 5L;
    struct S s = {1, 2};
    _Atomic auto y = s;
    static _Atomic auto z = 2.5;
    x += 2;
    printf("%ld %d %d %d\n", (long)x, _Generic(&x, long *: 2, default: 1), _Generic(&y, struct S *: 2, default: 1), _Generic(&z, double *: 2, default: 1));
}
