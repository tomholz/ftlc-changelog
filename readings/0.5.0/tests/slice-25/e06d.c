#include <stdio.h>
struct P { long a, b, c; };
volatile _Atomic struct P p;
int main(void) {
    struct P q = {1, 2, 3};
    p = q;
    struct P r = p;
    printf("%ld\n", r.a + r.b + r.c);
    return 0;
}
