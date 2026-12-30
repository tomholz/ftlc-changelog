#include <cstdio>
extern "C" { int hits = 0; void bump() { ++hits; } }
asm(".section .init,\"ax\",@progbits\n call bump\n .text\n");
int main() { printf("%d\n", hits); }
