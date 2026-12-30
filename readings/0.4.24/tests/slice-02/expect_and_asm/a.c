#include <stdio.h>
/* A short-circuit condition inside __builtin_expect, compared with 0 or not. */
__attribute__((noinline)) int f(int a, int b, int c) {
    if (__builtin_expect(!!(a > 3 && b < 7 && c), 0)) return 1;
    return a + b;
}
int main(void) { printf("%d %d\n", f(4, 5, 1), f(1, 2, 3)); }
