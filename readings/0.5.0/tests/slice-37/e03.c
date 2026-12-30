/* Two pairs of 64-bit stores through pointers that overlap: the later store must win. */
#include <stdio.h>
__attribute__((noinline)) void f(long *p, long *q, const long *x, int n) {
    for (int i = 0; i < n; i++) {
        long a = x[0], b = x[1], c = x[2], d = x[3];
        a = ((a + 10) ^ 5) + 1, b = ((b + 20) ^ 6) + 2, c = ((c + 30) ^ 7) + 3, d = ((d + 40) ^ 8) + 4;
        p[0] = a, p[1] = b, q[0] = c, q[1] = d;
        x += 4;
    }
}
int main(void) {
    long x[4] = {100, 200, 300, 400}, a[3] = {0, 0, 0}, b[3] = {0, 0, 0};
    f(a, a, x, 1);
    f(b, b + 1, x, 1);
    printf("%ld %ld | %ld %ld %ld\n", a[0], a[1], b[0], b[1], b[2]);
}
