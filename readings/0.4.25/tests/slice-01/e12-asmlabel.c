#include <stdio.h>
int answer(void) __asm__("the_answer");
__asm__(".text\n.globl the_answer\nthe_answer:\n\tmovl $42, %eax\n\tret\n");
int main(void) { printf("%d\n", answer()); }
