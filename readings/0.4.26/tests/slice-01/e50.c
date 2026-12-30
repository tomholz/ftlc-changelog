#include <stdio.h>
struct S { _BitInt(9) x : 7; unsigned _BitInt(40) y : 20; };
int main(void) {
    struct S s = {3, 4};
    printf("%d %d\n", _Generic(s.x + s.x, int: 1, _BitInt(9): 2, default: 3), _Generic(+s.y, int: 1, unsigned _BitInt(40): 2, default: 3));
}
