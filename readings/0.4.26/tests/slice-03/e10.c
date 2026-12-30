#include <immintrin.h>
__m512 a(float x) { return _mm512_setr4_ps(x, 1, 2, 3); }
__m512d b(double x) { return _mm512_set4_pd(3, 2, 1, x); }
__m512i c(int x) { return _mm512_setr4_epi32(x, 1, 2, 3); }
__m512i d(long long x) { return _mm512_setr4_epi64(x, 1, 2, 3); }
__m512 e(void) { return _mm512_setzero(); }
__m512 f(void) { return _mm512_undefined(); }
int main(void) { return 0; }
