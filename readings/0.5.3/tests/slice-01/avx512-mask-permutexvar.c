#include <immintrin.h>
#include <stdio.h>
__attribute__((target("avx512f"))) static float go(void) {
    __m512 a = _mm512_set1_ps(2), r = _mm512_maskz_permutexvar_ps(1, _mm512_setzero_si512(), a);
    __m512d b = _mm512_set1_pd(3), q = _mm512_mask_permutexvar_pd(b, 1, _mm512_setzero_si512(), b);
    float x[16]; double y[8]; _mm512_storeu_ps(x, r); _mm512_storeu_pd(y, q);
    return x[0] + x[1] + y[0];
}
int main(void) { if (__builtin_cpu_supports("avx512f")) printf("%g\n", go()); else puts("not run"); }
