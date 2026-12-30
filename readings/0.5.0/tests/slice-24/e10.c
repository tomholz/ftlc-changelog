#include <stdio.h>
__attribute__((always_inline)) static inline int which(int n) {
    int r = 2;
    if (__builtin_constant_p(n) && n > 3) r = 1;
    return r;
}
int main(int argc, char** argv) { (void)argv; printf("%d %d\n", which(5), which(argc + 9)); return 0; }
