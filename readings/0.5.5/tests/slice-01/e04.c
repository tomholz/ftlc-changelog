/* Assembled, not executed (argc is 1): the {vex} prefix. */
#include <stdio.h>
int main(int argc, char **argv) {
    (void)argv;
    if (argc > 5) __asm__ volatile("%{vex%} vpdpbusd %%ymm1, %%ymm2, %%ymm3\n\t%{vex%} vpaddd %%ymm1, %%ymm2, %%ymm3" : : : "xmm3");
    puts("ok");
    return 0;
}
