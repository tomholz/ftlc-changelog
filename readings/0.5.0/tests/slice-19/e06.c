#include <stdio.h>
static inline int f(int x) {
    if (__builtin_constant_p(x)) return 1;
    return 2;
}
int main(int argc, char** argv) {
    printf("%d %d\n", f(5), f(argc));
    return 0;
}
