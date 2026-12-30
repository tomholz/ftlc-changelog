#include <cstdio>
extern "C" { long hidaddr(); int (*volatile slot)(int); void fill(); }
asm(".text\n.type hid,@function\nhid:\n leal 3(%rdi),%eax\n ret\n.globl fill\n.type fill,@function\nfill:\n leaq hid(%rip),%rax\n movq %rax,slot(%rip)\n ret\n");
static int one(int x) { return x; }
int main() { slot = one; int a = slot(4); fill(); printf("%d %d\n", a, slot(4)); }
