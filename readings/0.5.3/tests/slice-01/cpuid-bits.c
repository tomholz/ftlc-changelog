#include <cpuid.h>
#include <stdio.h>
int main(void) { printf("%d %d %d %d\n", bit_PCLMULQDQ, bit_GFNI, bit_VAES, bit_AVX512VNNI); }
