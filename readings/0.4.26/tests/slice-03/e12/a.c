#include <immintrin.h>
int z(__m128i a, __m128i b) { return _mm_testz_si128(a, b); }
int c(__m256i a, __m256i b) { return _mm256_testc_si256(a, b); }
int n(__m256i a, __m256i b) { return _mm256_testnzc_si256(a, b); }
