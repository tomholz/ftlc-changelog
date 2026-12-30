/* Reductions and per-element work on 8- and 16-bit data, for many lengths, against the same work done one element at a time. */
#include <stdio.h>
#define N 300
unsigned char a[N], b[N], d[N], e[N];
short p[N], q[N];
#define EACH(name, T, init, body) \
    __attribute__((noinline)) T name(long n) { T s = init; for (long i = 0; i < n; ++i) { body; } return s; } \
    __attribute__((noinline)) T name##_1(long n) { T s = init; for (volatile long j = 0; j < n; j = j + 1) { long i = j; body; } return s; }
EACH(sum8, unsigned, 5, s += a[i])
EACH(sumw, long long, -3, s += p[i] * q[i])
EACH(diff, int, 1, s -= p[i] * 3 - q[i])
EACH(max8, int, 0, s = a[i] > s ? a[i] : s)
EACH(min16, int, 99, s = p[i] < s ? p[i] : s)
EACH(xor8, int, 0, s ^= a[i])
EACH(and16, int, -1, s &= p[i])
EACH(cnt, int, 0, s += a[i] <= b[i])
EACH(cnt16, long long, 0, s += p[i] >= q[i])
#define MAP(name, expr) \
    __attribute__((noinline)) void name(unsigned char *restrict r, long n) { for (long i = 0; i < n; ++i) { int x = a[i], y = b[i]; r[i] = expr; } } \
    __attribute__((noinline)) void name##_1(unsigned char *restrict r, long n) { for (volatile long j = 0; j < n; j = j + 1) { long i = j; int x = a[i], y = b[i]; r[i] = expr; } }
MAP(avg, (x + y + 1) >> 1)
MAP(shr, x >> 3)
MAP(shl, x << 2)
MAP(mul, x * y)
MAP(scale, (x * y) >> 8)
MAP(gt, x > y ? 9 : y)
MAP(le, x <= y ? x : 200)
int bad;
#define C(f) if (f(n) != f##_1(n)) ++bad, printf("%s %ld\n", #f, n);
#define M(f) f(d, n), f##_1(e, n); for (long i = 0; i < n; ++i) if (d[i] != e[i]) { ++bad; printf("%s %ld\n", #f, n); break; }
int main(void) {
    unsigned r = 12345;
    for (int t = 0; t < 4; ++t) {
        for (int i = 0; i < N; ++i) {
            r = r * 1103515245u + 12345u, a[i] = r >> 16, b[i] = t & 1 ? a[i] : r >> 24;
            p[i] = t == 2 ? -32768 : (short)(r >> 13), q[i] = t == 2 ? -32768 : (short)(r >> 9);
        }
        for (long n = 0; n < N && bad < 5; ++n) {
            C(sum8) C(sumw) C(diff) C(max8) C(min16) C(xor8) C(and16) C(cnt) C(cnt16)
            M(avg) M(shr) M(shl) M(mul) M(scale) M(gt) M(le)
        }
    }
    printf("%d differences\n", bad);
    return bad != 0;
}
