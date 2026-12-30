#pragma GCC target("avx512f,avx512vl,avx512bw,avx512dq,avx512vbmi,avx2,fma")
#include <immintrin.h>
__m256i t_mm256_srav_epi16(__m256i x0, __m256i x1) { return _mm256_srav_epi16(x0, x1); }
__m128i t_mm_srav_epi16(__m128i x0, __m128i x1) { return _mm_srav_epi16(x0, x1); }
__m256i t_mm256_sra_epi64(__m256i x0, __m128i x1) { return _mm256_sra_epi64(x0, x1); }
__m256i t_mm256_maskz_permutexvar_epi8(__mmask32 x0, __m256i x1, __m256i x2) { return _mm256_maskz_permutexvar_epi8(x0, x1, x2); }
__m256 t_mm256_permutex2var_ps(__m256 x0, __m256i x1, __m256 x2) { return _mm256_permutex2var_ps(x0, x1, x2); }
__m128d t_mm_permutex2var_pd(__m128d x0, __m128i x1, __m128d x2) { return _mm_permutex2var_pd(x0, x1, x2); }
__m256 t_mm256_maskz_fmsub_ps(__mmask8 x0, __m256 x1, __m256 x2, __m256 x3) { return _mm256_maskz_fmsub_ps(x0, x1, x2, x3); }
__m256d t_mm256_maskz_fnmadd_pd(__mmask8 x0, __m256d x1, __m256d x2, __m256d x3) { return _mm256_maskz_fnmadd_pd(x0, x1, x2, x3); }
__m128d t_mm_rcp14_sd(__m128d x0, __m128d x1) { return _mm_rcp14_sd(x0, x1); }
__m128d t_mm_rsqrt14_sd(__m128d x0, __m128d x1) { return _mm_rsqrt14_sd(x0, x1); }
__m256 t_mm256_scalef_ps(__m256 x0, __m256 x1) { return _mm256_scalef_ps(x0, x1); }
__m256d t_mm256_scalef_pd(__m256d x0, __m256d x1) { return _mm256_scalef_pd(x0, x1); }
__m256d t_mm256_permutexvar_pd(__m256i x0, __m256d x1) { return _mm256_permutexvar_pd(x0, x1); }
void t_mm512_mask_cvtusepi64_storeu_epi8(void* x0, __mmask8 x1, __m512i x2) { return _mm512_mask_cvtusepi64_storeu_epi8(x0, x1, x2); }
__m256i t_mm256_cvttps_epu32(__m256 x0) { return _mm256_cvttps_epu32(x0); }
__m256 t_mm256_cvtepu32_ps(__m256i x0) { return _mm256_cvtepu32_ps(x0); }
__m256d t_mm256_cvtepu32_pd(__m128i x0) { return _mm256_cvtepu32_pd(x0); }
__m256i t_mm256_mask_set1_epi32(__m256i x0, __mmask8 x1, int x2) { return _mm256_mask_set1_epi32(x0, x1, x2); }
__m128i t_mm_maskz_set1_epi8(__mmask16 x0, char x1) { return _mm_maskz_set1_epi8(x0, x1); }
__m256i t_mm256_maskz_set1_epi64(__mmask8 x0, long long x1) { return _mm256_maskz_set1_epi64(x0, x1); }
__m128 t_mm_mask_blend_ps(__mmask8 x0, __m128 x1, __m128 x2) { return _mm_mask_blend_ps(x0, x1, x2); }
__m128d t_mm_mask_blend_pd(__mmask8 x0, __m128d x1, __m128d x2) { return _mm_mask_blend_pd(x0, x1, x2); }
__m256 t_mm256_mask_blend_ps(__mmask8 x0, __m256 x1, __m256 x2) { return _mm256_mask_blend_ps(x0, x1, x2); }
