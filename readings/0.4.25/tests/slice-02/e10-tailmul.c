#include <stdio.h>
__attribute__((noinline)) unsigned prod(unsigned n) { if (n == 0) return 1; return (n | 1) * prod(n - 1); }
__attribute__((noinline)) unsigned mix(unsigned n) { if (n == 0) return 5; return (n * 7) ^ mix(n - 1); }
int main(void) { volatile unsigned n = 50000000; printf("%u %u\n", prod(n), mix(n)); }
