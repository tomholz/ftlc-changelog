#include <cstdio>
extern "C" int five();
asm(".text\n.globl five\nfive:\n movl $5,%eax\n ret\n.end\nthis is not assembly\n");
int main() { printf("%d\n", five()); }
