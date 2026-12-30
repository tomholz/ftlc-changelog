#include <stdio.h>
void kernel_only(void *p) {
    unsigned a = 0, d = 0;
    __asm__ volatile("cli\n\tsti\n\tswapgs\n\tclts\n\tinvd\n\twbinvd");
    __asm__ volatile("rdmsr" : "=a"(a), "=d"(d) : "c"(0x10));
    __asm__ volatile("wrmsr" : : "a"(a), "d"(d), "c"(0x10));
    __asm__ volatile("lgdt %0" : : "m"(*(char *)p));
    __asm__ volatile("lidt %0" : : "m"(*(char *)p));
    __asm__ volatile("sgdt %0" : "=m"(*(char *)p));
    __asm__ volatile("invlpg (%0)" : : "r"(p) : "memory");
    __asm__ volatile("ltr %w0" : : "r"(a));
    __asm__ volatile("iretq");
}
int main(int c, char **v) {
    if (c > 50) kernel_only(v);
    puts("ok");
}
