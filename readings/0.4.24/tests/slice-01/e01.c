#include <stdio.h>
__attribute__((noinline)) static int f(int n) {
    volatile char buf[256];
    buf[n] = 1;
    void **fp = (void **)__builtin_frame_address(0);
    /* with a frame pointer the return address is stored just above it */
    return fp[1] == __builtin_return_address(0) && (char *)fp > (char *)buf;
}
int main(void) { printf("%d\n", f(3)); return 0; }
