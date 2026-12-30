#include <immintrin.h>
#include <stdio.h>
__attribute__((noinline)) void f(__m128i *d, __m256i a, __m256i b) {
    __m256i s = _mm256_mullo_epi32(a, b);
    _mm_storeu_si128(d, _mm256_castsi256_si128(s));
    _mm_storeu_si128(d + 1, _mm256_extracti128_si256(s, 1));
}
int main(int c, char **v) { __m128i r[2]; f(r, _mm256_set1_epi32(c), _mm256_set1_epi32(c + 1)); printf("%d\n", _mm_cvtsi128_si32(r[1])); }
