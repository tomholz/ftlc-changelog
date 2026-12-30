#include <stdint.h>
#include <stdio.h>
__attribute__((noinline)) uint64_t f(uint64_t a, uint64_t b, uint64_t s) { return s + (a >= b); }
int main(void) { printf("%d %d\n", (int)f(3, 3, 4), (int)f(2, 3, 4)); }
