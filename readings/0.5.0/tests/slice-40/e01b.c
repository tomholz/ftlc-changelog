#include <stdint.h>
#include <stdio.h>
/* The same loop with 32-bit integers: 32 elements. */
__attribute__((noinline)) void bump(uint64_t base, uint64_t s, uint64_t e) {
    for (uint64_t i = s; i != e; i += 4) *(int*)(base + i) += 1;
}
int main(void) {
    static int a[4096];
    volatile uint64_t top = UINT64_C(1) << 63;
    uint64_t s = top - 124, e = top + 4;
    bump((uint64_t)(uintptr_t)a - s, s, e);
    int changed = 0;
    for (int i = 0; i < 4096; ++i) changed += a[i] == 1;
    printf("%d elements changed\n", changed);
    return changed != 32;
}
