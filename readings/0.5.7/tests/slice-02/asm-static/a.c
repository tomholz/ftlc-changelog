#include <stdio.h>
asm(".text\n.globl pick\npick:\n\tmovl $1, %eax\n\tret\n");
extern int pick(void);
int other(void);
int main(void) { printf("%d %d\n", pick(), other()); return 0; }
