#include <immintrin.h>
__m256 a(__m256 x) { return _mm256_rcp14_ps(x); }
__m128d b(__mmask8 k, __m128d x) { return _mm_maskz_rsqrt14_pd(k, x); }
__m128 c(__m128 s, __mmask8 k, __m128 x) { return _mm_mask_rcp14_ps(s, k, x); }
int main(void) { return 0; }
