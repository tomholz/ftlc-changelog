#include <stdio.h>
#include <immintrin.h>
__attribute__((noinline)) int f(int* x) { x[0] = 1; _mm_store_ss((float*)x, _mm_set_ss(2.0f)); return x[0]; }
__attribute__((noinline)) float g(int* x, float* y) { *y = 0; x[0] = 0x40400000; return _mm_cvtss_f32(_mm_load_ss((float*)x)); }
__attribute__((noinline)) long h(long* x) { x[0] = 1; _mm_storel_pd((double*)x, _mm_set_sd(2.0)); return x[0]; }
int main(void) { int a = 0; float b; long c = 0; printf("%x %f %lx\n", f(&a), g(&a, &b), h(&c)); }
