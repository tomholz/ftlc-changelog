#include <stdio.h>
static inline __attribute__((always_inline)) int kind(int x) {
    if (__builtin_constant_p(x)) return 1;
    return 2;
}
static inline __attribute__((always_inline)) int pick(int x) { return __builtin_constant_p(x) ? 1 : 2; }
int main(void) { printf("%d %d\n", kind(5), pick(5)); return 0; }
