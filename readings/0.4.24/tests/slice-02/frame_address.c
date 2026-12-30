#include <stdio.h>
__attribute__((noinline)) static void* frame(int n) {
    volatile char buf[256];
    buf[n] = 1;
    char* f = (char*)__builtin_frame_address(0);
    /* the frame address lies above the locals of the function */
    printf("%s\n", f > (char*)buf ? "above the locals" : "below or at the locals");
    return f;
}
int main(void) { return frame(3) == 0; }
