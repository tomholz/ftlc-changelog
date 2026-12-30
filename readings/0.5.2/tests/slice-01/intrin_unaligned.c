#include <stdio.h>
#include <immintrin.h>
int main(void) {
    char buf[32] = {0};
    _mm_store_sd((double*)(buf + 1), _mm_set_sd(2.5));
    printf("%f\n", _mm_cvtsd_f64(_mm_load_sd((double*)(buf + 1))));
}
