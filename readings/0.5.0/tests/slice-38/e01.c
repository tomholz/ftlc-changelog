#include <stdio.h>
/* the tested value i + 0x10000010 passes INT_MAX in the first round; the counter i itself does not */
unsigned seen[64];
__attribute__((noinline)) unsigned run(void) {
    unsigned i = 0x6ffffff8u, n = 0;
    int go;
    do {
        seen[n & 63] = i;
        n++;
        go = (int)(i + 0x10000010u) < 100;
        i += 0x10000000u;
    } while (go);
    return n;
}
int main(void) {
    unsigned n = run();
    printf("%u %x %x\n", n, seen[0], seen[1]);
}
