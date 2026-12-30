#include <immintrin.h>
__m256d add(__m256d s, __mmask8 k, __m256d a, __m256d b) { return _mm256_mask_add_pd(s, k, a, b); }
__m128 divz(__mmask8 k, __m128 a, __m128 b) { return _mm_maskz_div_ps(k, a, b); }
__m256i cvt(__mmask8 k, __m256 a) { return _mm256_maskz_cvttps_epi32(k, a); }
__m128i sll(__m128i s, __mmask8 k, __m128i a) { return _mm_mask_slli_epi32(s, k, a, 3); }
__m256i avg(__m256i s, __mmask32 k, __m256i a, __m256i b) { return _mm256_mask_avg_epu8(s, k, a, b); }
__m256 load(__mmask8 k, const float *p) { return _mm256_maskz_loadu_ps(k, p); }
void store(double *p, __mmask8 k, __m128d a) { _mm_mask_storeu_pd(p, k, a); }
__m256i load64(__m256i s, __mmask8 k, const long long *p) { return _mm256_mask_loadu_epi64(s, k, p); }
__m512d load512(__mmask8 k, const double *p) { return _mm512_maskz_load_pd(k, p); }
int main(void) { return 0; }
