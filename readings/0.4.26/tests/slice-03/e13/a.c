#include <immintrin.h>
int find(const char *s, __m128i set) {
  return _mm_cmpistri(set, _mm_loadu_si128((const __m128i *)s), _SIDD_CMP_EQUAL_ANY);
}
int has(const char *s, __m128i set, int n) {
  return _mm_cmpestrc(set, n, _mm_loadu_si128((const __m128i *)s), 16, _SIDD_CMP_EQUAL_ANY);
}
