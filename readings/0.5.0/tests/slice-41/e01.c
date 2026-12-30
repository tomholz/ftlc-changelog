/* A loop over byte offsets that ends on "!=" and whose offsets pass 2^63. */
#include <stdint.h>
#include <stdio.h>
__attribute__((noinline)) void fill(uintptr_t base, uint64_t from, uint64_t to, double v) {
    for (uint64_t off = from; off != to; off += 8) *(double *)(base + off) = v;
}
double room[256];
int main(void) {
    volatile uint64_t start = 0x7fffffffffffff80u;
    uint64_t from = start, to = from + 18 * 8;
    fill((uintptr_t)&room[8] - from, from, to, 1.0);
    int n = 0;
    for (int i = 0; i < 256; ++i) n += room[i] == 1.0;
    printf("%d written, neighbours %g %g\n", n, room[7], room[26]);
    return 0;
}
