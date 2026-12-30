#include <immintrin.h>
#include <cstdio>
static inline __m128i sad(__m128i a, __m128i b, int n) { return _mm_mpsadbw_epu8(a, b, n); }
int main() {
    alignas(16) unsigned char x[16], y[16];
    for (int i = 0; i < 16; ++i) x[i] = (unsigned char)(i * 7), y[i] = (unsigned char)(i * i + 3);
    __m128i r = sad(_mm_load_si128((__m128i*)x), _mm_load_si128((__m128i*)y), 5);
    unsigned short o[8];
    _mm_storeu_si128((__m128i*)o, r);
    for (int v : o) std::printf("%d ", v);
    std::puts("");
}
