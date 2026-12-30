#include <immintrin.h>
__attribute__((noinline)) void ones(int* p) { _mm256_storeu_si256((__m256i*)p, _mm256_set1_epi32(-1)); }
__attribute__((noinline)) void same(float* p, float x) { _mm256_storeu_ps(p, _mm256_set1_ps(x * 2)); }
__attribute__((noinline)) void samed(double* p, double x) { _mm256_storeu_pd(p, _mm256_set1_pd(x * 2)); }
__attribute__((noinline)) void zero(float* p) { _mm256_storeu_ps(p, _mm256_set1_ps(0.0f)); }
int main(void) {
  int a[8]; float b[8]; double c[4];
  ones(a), same(b, 1), samed(c, 1), zero(b);
  return 0;
}
