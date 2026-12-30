#include <immintrin.h>
#include <cstdio>
__attribute__((noinline)) int z(__m256 a, __m256 b) { return _mm256_testz_ps(a, b); }
__attribute__((noinline)) int c(__m256d a, __m256d b) { return _mm256_testc_pd(a, b); }
int main() {
    std::printf("%d%d%d ", z(_mm256_set1_ps(1), _mm256_set1_ps(1)), z(_mm256_set1_ps(-1), _mm256_set1_ps(-1)),
                c(_mm256_set1_pd(1), _mm256_set1_pd(-1)));
}
