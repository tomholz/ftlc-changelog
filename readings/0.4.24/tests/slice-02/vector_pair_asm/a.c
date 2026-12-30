#include <immintrin.h>
#include <stdio.h>
/* A structure of two vectors: copied with instructions for aligned addresses. */
struct Two { __m128 a, b; };
__attribute__((noinline)) void copy(struct Two* d, const struct Two* s) { *d = *s; }
int main(void) {
    struct Two x = {_mm_set1_ps(1), _mm_set1_ps(2)}, y;
    copy(&y, &x);
    printf("%d\n", (int)(_mm_cvtss_f32(y.a) + _mm_cvtss_f32(y.b)));
}
