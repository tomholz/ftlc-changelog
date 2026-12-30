#include <immintrin.h>
#include <stdio.h>
__attribute__((__target__("avx2"))) int f(const int* p) {
  __m256i v = _mm256_abs_epi32(_mm256_loadu_si256((const __m256i*)p));
  return _mm256_extract_epi32(v, 3);
}
int main(void) {
  int a[8] = {-1, -2, -3, -4, -5, -6, -7, -8};
  printf("%d\n", f(a));
}
