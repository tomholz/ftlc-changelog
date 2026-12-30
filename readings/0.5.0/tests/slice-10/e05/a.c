#include <immintrin.h>
__m256i shuf(const __m256i *p) { return _mm256_shuffle_epi32(_mm256_loadu_si256(p), 0x1B); }
__m256d dup(const __m256d *p) { return _mm256_movedup_pd(_mm256_loadu_pd((const double *)p)); }
__m256i perm(__m256i a, const __m256i *p) { return _mm256_permute2x128_si256(a, _mm256_loadu_si256(p), 0x21); }
__m256i ab(const __m256i *p) { return _mm256_abs_epi32(_mm256_loadu_si256(p)); }
