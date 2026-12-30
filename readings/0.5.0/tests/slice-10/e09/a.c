#include <immintrin.h>
int f(__m256 a, __m256 b) { return _mm256_testz_ps(a, b); }
int g(__m256d a, const __m256d *b) { return _mm256_testc_pd(a, *b); }
