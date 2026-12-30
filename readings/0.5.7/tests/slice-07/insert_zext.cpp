#include <immintrin.h>
#include <cstdio>
int main() {
  __m256i a = _mm256_setzero_si256();
  a = _mm256_insert_epi32(a, 7, 5);
  a = _mm256_insert_epi8(a, 9, 31);
  a = _mm256_insert_epi16(a, 3, 2);
  a = _mm256_insert_epi64(a, 11, 1);
  int r[8];
  _mm256_storeu_si256((__m256i*)r, a);
  __m256 z = _mm256_zextps128_ps256(_mm_set1_ps(2));
  float f[8];
  _mm256_storeu_ps(f, z);
  for (int v : r) std::printf("%x ", v);
  std::printf("%g %g\n", f[3], f[4]);
}
