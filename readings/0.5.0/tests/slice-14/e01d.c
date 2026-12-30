#include <immintrin.h>
#include <stdio.h>
#include <string.h>
__attribute__((noinline)) static __m256i sad(__m256i a, __m256i b, int n) { return _mm256_mpsadbw_epu8(a, b, n); }
int main() {
    unsigned char x[32], y[32];
    for (int i = 0; i < 32; ++i) x[i] = (unsigned char)(i * 7), y[i] = (unsigned char)(i * i + 3);
    __m256i a, b;
    memcpy(&a, x, 32), memcpy(&b, y, 32);
    for (int n = 0; n < 3; ++n) {
        __m256i r = sad(a, b, n * 9);
        unsigned short o[16];
        memcpy(o, &r, 32);
        for (int i = 0; i < 16; ++i) printf("%d ", o[i]);
        puts("");
    }
}
