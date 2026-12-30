#include <smmintrin.h>
__attribute__((target("sse4.1"))) int f(__m128i a, __m128i b) { if (_mm_testz_si128(a, b)) return 5; return 9; }
