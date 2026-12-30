#include <stdio.h>
#include <stdatomic.h>
volatile _Atomic int i = 1;
_Atomic volatile unsigned char c = 250;
volatile _Atomic double d = 1.5;
struct P { long a, b, c; };
volatile _Atomic struct P p;
int main(void) {
    i += 2; i++; i |= 8; c += 10; d += 1; d *= 2;
    struct P q = {1, 2, 3};
    p = q;
    struct P r = p;
    printf("%d %d %g %ld\n", i, c, d, r.a + r.b + r.c);
    return 0;
}
