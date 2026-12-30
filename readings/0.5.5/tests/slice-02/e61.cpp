#include <cstdio>
extern "C" { void thrower(); void via(); }
void thrower() { throw 7; }
asm(".text\n.globl via\n.type via,@function\nvia:\n .cfi_startproc\n subq $8,%rsp\n .cfi_adjust_cfa_offset 8\n call thrower\n addq $8,%rsp\n .cfi_adjust_cfa_offset -8\n ret\n .cfi_endproc\n");
int main() { try { via(); puts("returned"); } catch (int e) { printf("caught %d\n", e); } }
