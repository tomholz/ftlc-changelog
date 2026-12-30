#include <immintrin.h>
__m128i f(__m128i a) {
  for (int i = 0; i < 4; ++i) a = _mm_xor_si128(a, _mm_sll_epi32(a, _mm_cvtsi32_si128(2 * i + 1)));
  return a;
}
