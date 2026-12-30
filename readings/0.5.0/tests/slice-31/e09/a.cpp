// the sign-bit tests of float and double vectors
#include <immintrin.h>
int f(__m256 a, __m256 b) { return _mm256_testz_ps(a, b); }
int g(__m128d a, __m128d b) { return _mm_testc_pd(a, b); }
