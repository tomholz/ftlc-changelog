#include <stdio.h>
#pragma GCC push_options
#pragma GCC target("avx512f")
int inner(void) { return 1; }
#pragma GCC pop_options
#ifdef __AVX512F__
int after = 1;
#else
int after = 0;
#endif
int main(void) { printf("%d %d\n", inner(), after); }
