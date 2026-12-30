#include <immintrin.h>
void s(void* p, __m512i a) { _mm512_stream_si512((__m512i*)p, a); }
void f(float* p, __m512 a) { _mm512_stream_ps(p, a); }
__m256i ins(__m256i a, int x) { return _mm256_insert_epi32(a, x, 5); }
