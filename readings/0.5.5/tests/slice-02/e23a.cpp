#include <cstdio>
extern "C" const int table[2];
extern "C" int from_text() asm("from_text");
asm(".text\n.globl table\n.type table,@object\n.align 4\ntable:\n .long 11\n .long 22\n.size table,8\n"
    ".globl from_text\n.type from_text,@function\nfrom_text:\n movl $5,%eax\n ret\n");
int main() { printf("%d %d %d\n", table[0], table[1], from_text()); }
