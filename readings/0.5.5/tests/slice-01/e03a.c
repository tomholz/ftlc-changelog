/* Assembled, not executed (argc is 1): vector insert, extract and broadcast in EVEX form. */
#include <stdio.h>
int main(int argc, char **argv) {
    (void)argv;
    if (argc > 5)
        __asm__ volatile("vextracti32x4 $1, %%zmm1, %%xmm2\n\tvinserti64x4 $1, %%ymm3, %%zmm1, %%zmm2\n\t"
                         "vbroadcastss %%xmm1, %%zmm2\n\tvpbroadcastd %%xmm17, %%ymm18" : : : "xmm1", "xmm2");
    puts("ok");
    return 0;
}
