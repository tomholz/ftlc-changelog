#include <immintrin.h>
__m256i a(__mmask16 k) { return _mm256_movm_epi16(k); }
__m256i b(__mmask8 k) { return _mm256_movm_epi32(k); }
__m256i c(__mmask8 k) { return _mm256_movm_epi64(k); }
__m128i d(__mmask8 k) { return _mm_movm_epi16(k); }
__m128i e(__mmask8 k) { return _mm_movm_epi32(k); }
__m128i f(__mmask8 k) { return _mm_movm_epi64(k); }
int main() {}
