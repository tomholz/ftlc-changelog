/* A function pointer that inline assembly in one function makes from a label, called through a pointer of its type. */
#include <stdio.h>
int own(int x) { return x; }
__asm__(".text\n.type add1, @function\nadd1:\nleal 1(%rdi), %eax\nret\n"
        ".globl store\n.type store, @function\nstore:\nleaq add1(%rip), %rax\nmovq %rax, (%rdi)\nret\n");
void store(void* where);
int main(void) { int (*p)(int) = own; int a = p(1); store(&p); printf("%d %d\n", a, p(1)); return 0; }
