#include <stdint.h>
#include <stdio.h>
/* The byte offset runs from below 2^63 to above it; unsigned arithmetic, 16 elements. */
__attribute__((noinline)) void scale(uint64_t base, uint64_t s, uint64_t e) {
    for (uint64_t i = s; i != e; i += 8) *(double*)(base + i) *= 2.0;
}
int main(void) {
    static double a[4096];
    for (int i = 0; i < 4096; ++i) a[i] = 1.0;
    volatile uint64_t top = UINT64_C(1) << 63;
    uint64_t s = top - 120, e = top + 8;
    scale((uint64_t)(uintptr_t)a - s, s, e);
    int changed = 0;
    for (int i = 0; i < 4096; ++i) changed += a[i] == 2.0;
    printf("%d elements doubled\n", changed);
    return changed != 16;
}
