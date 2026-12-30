#include <stdio.h>
struct S { unsigned a : 3; unsigned long b : 20; };
#define KIND(x) _Generic((x), int: 1, unsigned: 2, unsigned long: 3, default: 4)
int main(void) {
    struct S s = {0};
    printf("%d %d %d\n", KIND(+(unsigned)s.a), KIND((unsigned)s.a + 0), (unsigned)(s.a = 0) - 1 < 0);
    printf("%d %d\n", KIND((unsigned long)s.b - 1), (unsigned long)s.b - 1 < 0);
    printf("%d\n", (unsigned)s.a++ - 1 < 0);
    return 0;
}
