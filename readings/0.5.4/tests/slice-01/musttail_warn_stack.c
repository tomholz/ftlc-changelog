#include <stdio.h>
__attribute__((noinline)) long g(long a, long b, long c, long d, long e, long f, long h, long i) { return a + b + c + d + e + f + h * i; }
__attribute__((noinline)) long f(long a, long b, long c, long d, long e, long x, long h, long i) { __attribute__((musttail)) return g(b, a, c, d, e, x, i, h); }
int main(void) { printf("%ld\n", f(1, 2, 3, 4, 5, 6, 7, 8)); }
