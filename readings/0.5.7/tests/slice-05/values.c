#include <stdio.h>
#define N __attribute__((noinline))
typedef unsigned long ul;
typedef unsigned char uc;
N unsigned mulr(const unsigned* a, long n) { unsigned p = 1; for (long i = 0; i < n; i++) p *= a[i]; return p; }
N uc mul8(const uc* a, long n) { uc p = 1; for (long i = 0; i < n; i++) p *= a[i]; return p; }
N unsigned cand(const unsigned* a, const int* c, long n) { unsigned p = ~0u; for (long i = 0; i < n; i++) if (c[i] > 3) p &= a[i]; return p; }
N unsigned csub(const unsigned* a, const int* c, long n) { unsigned p = 9; for (long i = 0; i < n; i++) if (c[i] > 3) p -= a[i]; return p; }
N ul csub64(const ul* a, const long* c, long n) { ul p = 9; for (long i = 0; i < n; i++) if (c[i] > 3) p -= a[i]; return p; }
N int cnt64(const long* a, long n) { int k = 0; for (long i = 0; i < n; i++) k += a[i] > 5; return k; }
N void bits(int* restrict o, const int* a, long n) { for (long i = 0; i < n; i++) if (a[i] & 4) o[i] = a[i] + 5; }
N unsigned ucmp(const unsigned* a, unsigned m, long n) { unsigned p = 0; for (long i = 0; i < n; i++) if (a[i] >= m) p += a[i]; return p; }
N void ptr(int* p, int* e) { for (; p < e; p++) *p += 7; }
N void dptr(int* p, int* e) { do *p++ += 9; while (p < e); }
N void tou(unsigned* restrict o, const float* a, long n) { for (long i = 0; i < n; i++) o[i] = (unsigned)a[i]; }
N void ne(int* a, int s, int n) { for (int i = s; i != n; i++) a[i] += 3; }
N unsigned two(const unsigned* a) { unsigned s = 0, j = 5; for (int i = 0; i < 37; i++, j++) s += a[i] * j; return s ^ j; }
N void sh4(unsigned* restrict o, const unsigned* a, const unsigned* b) { o[0] = a[0] << b[0]; o[1] = a[1] << b[1]; o[2] = a[2] << b[2]; o[3] = a[3] << b[3]; }
N void sar4(int* restrict o, const int* a, const int* b) { o[0] = a[0] >> b[0]; o[1] = a[1] >> b[1]; o[2] = a[2] >> b[2]; o[3] = a[3] >> b[3]; }
N void mul4(ul* restrict o, const ul* a) { o[0] = a[0] * 0x9E3779B1; o[1] = a[1] * 0x85EBCA77; o[2] = a[2] * 0xC2B2AE3D; o[3] = a[3] * 0x27D4EB2F; }
N void swap4(ul* restrict o, const ul* a) { for (int i = 0; i < 1; i++) { o[0] = __builtin_bswap64(a[0]); o[1] = __builtin_bswap64(a[1]); o[2] = __builtin_bswap64(a[2]); o[3] = __builtin_bswap64(a[3]); } }
N void neg4(int* restrict o, const int* a) { o[0] = -a[0]; o[1] = -a[1]; o[2] = -a[2]; o[3] = -a[3]; }
N void not4(ul* restrict o, const ul* a) { o[0] = ~a[0]; o[1] = ~a[1]; o[2] = ~a[2]; o[3] = ~a[3]; }
N void umax4(unsigned* restrict o, const unsigned* a, const unsigned* b) { o[0] = a[0] > b[0] ? a[0] : b[0]; o[1] = a[1] > b[1] ? a[1] : b[1]; o[2] = a[2] > b[2] ? a[2] : b[2]; o[3] = a[3] > b[3] ? a[3] : b[3]; }
N void abs4(float* restrict o, const float* a) { o[0] = __builtin_fabsf(a[0]); o[1] = __builtin_fabsf(a[1]); o[2] = __builtin_fabsf(a[2]); o[3] = __builtin_fabsf(a[3]); }
N void nabs2(double* restrict o, const double* a) { o[0] = -a[0]; o[1] = -a[1]; o[2] = __builtin_fabs(a[2]); o[3] = __builtin_fabs(a[3]); }
static ul h = 1469598103934665603ul;
static void mix(const void* p, ul n) { for (ul i = 0; i < n; i++) h = (h ^ ((const uc*)p)[i]) * 1099511628211ul; }
#define SHOW(name) printf(name " %lx\n", h), h = 1469598103934665603ul
int main(void) {
  static unsigned a[101], o[101]; static int c[101]; static ul la[101], lo[101]; static long lc[101]; static float f[101], fo[4]; static uc b[101]; static double d[4], dd[4];
  unsigned x = 12345, r; ul l; uc q;
  for (int i = 0; i < 101; i++) {
    x = x * 1664525 + 1013904223; a[i] = x | 1; c[i] = (int)(x >> 7) % 9 - 1; la[i] = (ul)x * x + i; lc[i] = (long)(x >> 5) % 11 - 2;
    f[i] = (float)(x >> 1) * 1.99f; b[i] = (uc)(x >> 9) | 1;
  }
  for (long n = 0; n < 101; n++) r = mulr(a, n), mix(&r, 4), q = mul8(b, n), mix(&q, 1); SHOW("mul");
  for (long n = 0; n < 101; n++) r = cand(a, c, n), mix(&r, 4); SHOW("and");
  for (long n = 0; n < 101; n++) r = csub(a, c, n), mix(&r, 4), l = csub64(la, lc, n), mix(&l, 8); SHOW("sub");
  for (long n = 0; n < 101; n++) r = (unsigned)cnt64(lc, n), mix(&r, 4); SHOW("count");
  for (long n = 0; n < 101; n++) bits((int*)o, (int*)a, n), mix(o, sizeof o); SHOW("bits");
  for (long n = 0; n < 101; n++) r = ucmp(a, 0x80000000u, n), mix(&r, 4); SHOW("ucmp");
  for (long n = 0; n < 101; n++) ptr((int*)o + 1, (int*)o + n), dptr((int*)o + 1, (int*)o + n), ptr((int*)o, (int*)((char*)o + n * 4 - (n ? 2 : 0))), mix(o, sizeof o); SHOW("ptr");
  for (long n = 0; n < 101; n++) tou(o, f, n), mix(o, sizeof o); SHOW("float-to-unsigned");
  for (int n = 0; n < 101; n++) ne((int*)o, n / 3, n), mix(o, sizeof o); SHOW("ne");
  r = two(a), mix(&r, 4); SHOW("two");
  unsigned s[4] = {1, 31, 0, 17};
  sh4(o, a, s), mix(o, 16), sar4((int*)o, (int*)a, (int*)s), mix(o, 16); SHOW("shift");
  mul4(lo, la), mix(lo, 32), swap4(lo, la), mix(lo, 32), not4(lo, la), mix(lo, 32); SHOW("lanes64");
  neg4((int*)o, (int*)a), mix(o, 16), umax4(o, a, a + 4), mix(o, 16); SHOW("lanes32");
  float g[4] = {-1, 2, -0.0f, -7}; abs4(fo, g), mix(fo, 16); for (int i = 0; i < 4; i++) d[i] = g[i]; nabs2(dd, d), mix(dd, 32); SHOW("float-lanes");
}
