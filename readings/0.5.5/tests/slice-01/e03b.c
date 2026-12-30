/* Assembled, not executed (argc is 1): permute, shuffle, align and byte-shift instructions in EVEX form. */
#include <stdio.h>
int main(int argc, char **argv) {
    (void)argv;
    if (argc > 5)
        __asm__ volatile("vpermq $27, %%zmm1, %%zmm2\n\tvpermd %%zmm1, %%zmm2, %%zmm3\n\t"
                         "vshufi64x2 $1, %%zmm1, %%zmm2, %%zmm3\n\tvpshufd $27, %%zmm1, %%zmm2\n\t"
                         "valignq $1, %%zmm1, %%zmm2, %%zmm3\n\tvpslldq $4, %%zmm1, %%zmm2\n\t"
                         "vaesenc %%zmm1, %%zmm2, %%zmm3" : : : "xmm2", "xmm3");
    puts("ok");
    return 0;
}
