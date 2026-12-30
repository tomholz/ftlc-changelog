#include <stdio.h>
struct z { int a[0]; };
struct z src, dst;
__attribute__((noinline)) struct z give(struct z *p) { return *p; }
int main(void) {
    struct z local = src;
    dst = local;
    dst = give(&local);
    printf("%d\n", (int)sizeof local);
    return 0;
}
