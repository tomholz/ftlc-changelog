#include <immintrin.h>
#include <stdio.h>
__attribute__((noinline)) __m128i f(__m128i a, long k) {
    __m128i r;
    __asm__("vpaddd %1, %1, %0\n\tadd $1, %2" : "=x"(r), "+x"(a), "+r"(k));
    return r;
}
int main(void) { printf("%d\n", _mm_cvtsi128_si32(f(_mm_set1_epi32(4), 1))); }
