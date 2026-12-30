#include <stdio.h>
static inline void never_called(void) { __asm__ volatile("fnstsw %ebx"); }
int main(void) { puts("ok"); }
