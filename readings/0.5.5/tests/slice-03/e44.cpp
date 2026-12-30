#include <cstdio>
extern "C" void thrower() { throw 5; }
extern "C" void tramp();
asm(".text\n.globl tramp\n.type tramp, @function\ntramp:\n.cfi_startproc\nsub $8, %rsp\n.cfi_adjust_cfa_offset 8\ncall thrower\nadd $8, %rsp\n.cfi_adjust_cfa_offset -8\nret\n.cfi_endproc\n.size tramp, .-tramp\n");
int main() { try { tramp(); std::puts("returned"); } catch (int i) { std::printf("caught %d\n", i); } }
