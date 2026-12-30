#include <stdio.h>
enum A { a0 }; enum B { b0 };
int main(void) {
    _Atomic int x = 0; enum A e = a0; (void)x; (void)e;
    printf("%d %d\n", _Generic(&x, int*: 1, _Atomic int*: 2, default: 3), _Generic(&e, enum B*: 1, enum A*: 2, default: 3));
}
