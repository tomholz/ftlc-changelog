#include <nmmintrin.h>
#include <stdio.h>
__attribute__((target("sse4.2"), noinline)) int f(__m128i a, __m128i b) { return _mm_cmpistri(a, b, 0x0c); }
int main(void) {
    printf("%d\n", f(_mm_setr_epi8('c','d',0,0,0,0,0,0,0,0,0,0,0,0,0,0), _mm_setr_epi8('a','b','c','d',0,0,0,0,0,0,0,0,0,0,0,0)));
}
