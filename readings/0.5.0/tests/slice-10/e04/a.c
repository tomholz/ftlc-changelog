#include <immintrin.h>
#include <string.h>
void f(__m128i *to, const __m256i *p, const __m256i *q) {
    union { __m256i all; __m128i half[2]; } u;
    u.all = _mm256_add_epi32(*p, *q);
    *to = u.half[1];
}
