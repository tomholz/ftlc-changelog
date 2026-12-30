#include <emmintrin.h>
void l(void) { _mm_lfence(); }
void s(void) { _mm_sfence(); }
