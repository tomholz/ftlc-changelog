#include <immintrin.h>
int f(__m256 a, __m256d b, __m512 c, __m512d d, __mmask8 k) {
    return _mm256_fpclass_ps_mask(a, 1) + _mm256_fpclass_pd_mask(b, 1) + _mm256_mask_fpclass_ps_mask(k, a, 1)
        + _mm256_mask_fpclass_pd_mask(k, b, 1) + _mm512_mask_fpclass_ps_mask(k, c, 1) + _mm512_mask_fpclass_pd_mask(k, d, 1);
}
__m256i g(__mmask16 k, __m256i a, __m256i b) { return _mm256_maskz_dbsad_epu8(k, a, b, 0); }
