#include <immintrin.h>
#include <stdio.h>
__attribute__((target("sse4.1"), noinline)) int f(__m128i a, __m128i b, int x) {
    if (_mm_testz_si128(a, b)) return x * 3;
    return x + 7;
}
int main(void) { printf("%d\n", f(_mm_set1_epi32(1), _mm_set1_epi32(2), 5)); }
