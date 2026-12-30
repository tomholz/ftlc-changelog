#include <immintrin.h>
#include <cstdio>
#include <cstring>
static inline __m128i aff(__m128i a, __m128i m, int n) { return _mm_gf2p8affine_epi64_epi8(a, m, n); }
int main() {
    unsigned char x[16], y[16];
    for (int i = 0; i < 16; ++i) x[i] = (unsigned char)(i * 7), y[i] = (unsigned char)(i * i + 3);
    __m128i a, m;
    std::memcpy(&a, x, 16), std::memcpy(&m, y, 16);
    __m128i r = aff(a, m, 0x5a);
    unsigned char o[16];
    std::memcpy(o, &r, 16);
    for (int v : o) std::printf("%d ", v);
    std::puts("");
}
