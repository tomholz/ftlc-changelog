// An exception that passes through a function defined by file-scope assembly.
#include <cstdio>
extern "C" int thrower(int x) { if (x > 1) throw x; return x; }
extern "C" int tramp(int);
asm(".text\n.globl tramp\n.type tramp, @function\ntramp:\n.cfi_startproc\nsubq $8, %rsp\n.cfi_adjust_cfa_offset 8\n"
    "call thrower\naddq $8, %rsp\n.cfi_adjust_cfa_offset -8\nret\n.cfi_endproc\n.size tramp, .-tramp\n");
int main(int argc, char**) {
    try { std::printf("%d\n", tramp(argc)); std::printf("%d\n", tramp(argc + 4)); }
    catch (int x) { std::printf("caught %d\n", x); }
}
