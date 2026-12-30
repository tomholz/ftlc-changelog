#include <immintrin.h>
__attribute__((target("avx512f"))) __m512i f(__m512i a) { return _mm512_sll_epi32(a, _mm_cvtsi32_si128(5)); }
__attribute__((target("avx512f"))) __m512i g(__m512i a) { return _mm512_srl_epi64(a, _mm_set1_epi64x(3)); }
void h(__m128i* p, int n) {
    __m128i c = _mm_cvtsi32_si128(7);
    for (int i = 0; i < n; ++i) p[i] = _mm_sll_epi32(p[i], c);
}
