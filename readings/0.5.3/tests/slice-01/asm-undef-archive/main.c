#include <stdio.h>
__asm__(".text\n.globl viaasm\nviaasm:\n  jmp helper\n");
int viaasm(void);
int main(void) { printf("%d\n", viaasm()); }
