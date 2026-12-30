/* values of the counting loops, compared with loops the optimizer cannot rewrite */
#include <stdio.h>
#define N __attribute__((noinline))
typedef unsigned long u64;
#define FAM(name, T, S, COND, START) \
    N int name(T x, T* rest) { int n = START; while (COND) { x >>= S; ++n; } *rest = x; return n; } \
    N int name##_d(T x, T* rest) { int n = START; do { x >>= S; ++n; } while (COND); *rest = x; return n; } \
    N int name##_r(T x, T* rest) { volatile int n = START; while (COND) { x >>= S; n = n + 1; } *rest = x; return n; } \
    N int name##_dr(T x, T* rest) { volatile int n = START; do { x >>= S; n = n + 1; } while (COND); *rest = x; return n; }
FAM(a, unsigned, 1, x, 0)
FAM(b, unsigned, 3, x, 5)
FAM(c, u64, 7, x >= 128, 1)
FAM(d, u64, 1, x > 15, 0)
FAM(e, int, 2, x > 0, 0)
FAM(g, long, 5, x > 7, 0)
FAM(h, u64, 63, x, 0)
FAM(i, int, 31, x > 0, 0)
N int kern(u64 x) { int n = 0; while (x) { x &= x - 1; ++n; } return n; }
N int kernd(u64 x) { int n = 0; do { x &= x - 1; ++n; } while (x); return n; }
N int kernr(u64 x) { volatile int n = 0; while (x) { x &= x - 1; n = n + 1; } return n; }
N int skern(int x) { int n = 0; while (x > 0) { x = x & (x - 1); n += 3; } return n; }
N int skernr(int x) { volatile int n = 0; while (x > 0) { x = x & (x - 1); n = n + 3; } return n; }
N u64 low(u64 x, int* t) { u64 n = 0; int k = 0; while (x) { n += x & 1; x >>= 1; ++k; } *t = k; return n; }
N u64 lowr(u64 x, int* t) { volatile u64 n = 0; int k = 0; while (x) { n = n + (x & 1); x >>= 1; ++k; } *t = k; return n; }
int bad;
#define CHK(f, T) { T p = 0, q = 0; int m = f((T)v, &p), k = f##_r((T)v, &q); if (m != k || p != q) ++bad, printf(#f " %lx\n", v); \
    m = f##_d((T)v, &p), k = f##_dr((T)v, &q); if (m != k || p != q) ++bad, printf(#f "_d %lx\n", v); }
void one(u64 v) {
    CHK(a, unsigned) CHK(b, unsigned) CHK(c, u64) CHK(d, u64) CHK(h, u64)
    if ((int)v >= 0) { CHK(e, int) CHK(i, int) }
    if ((long)v >= 0) CHK(g, long)
    int s, t;
    if (kern(v) != kernr(v) || kernd(v) != (v ? kernr(v) : 1)) ++bad, printf("kern %lx\n", v);
    if (skern((int)v) != skernr((int)v)) ++bad, printf("skern %lx\n", v);
    if (low(v, &s) != lowr(v, &t) || s != t) ++bad, printf("low %lx\n", v);
}
int main(void) {
    for (int k = 0; k < 64; ++k)
        for (int d = -2; d <= 2; ++d) one((1ul << k) + (u64)(long)d);
    u64 r = 88172645463325252ul;
    for (int k = 0; k < 2000; ++k) { r ^= r << 13; r ^= r >> 7; r ^= r << 17; one(r >> (k & 63)); }
    printf("bad %d\n", bad);
    return bad != 0;
}
