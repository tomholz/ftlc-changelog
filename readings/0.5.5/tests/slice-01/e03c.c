/* Assembled, not executed (argc is 1): vmovd and vmovq with a register above xmm15. */
#include <stdio.h>
int main(int argc, char **argv) {
    (void)argv;
    if (argc > 5) __asm__ volatile("vmovd %%eax, %%xmm17\n\tvmovq %%xmm17, %%rax" : : : "rax");
    puts("ok");
    return 0;
}
