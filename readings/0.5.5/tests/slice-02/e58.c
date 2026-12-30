#include <stdbit.h>
#include <stdio.h>
int main(void) { printf("%d %d\n", _Generic(stdc_bit_floor_ull(5), unsigned long long: 1, default: 0), _Generic(stdc_bit_ceil_ul(5), unsigned long: 1, default: 0)); return 0; }
