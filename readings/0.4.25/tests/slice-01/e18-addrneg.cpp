#include <cstdint>
#include <cstdio>
char pad, g[40];
constexpr uintptr_t neg = -(uintptr_t)&g[5];
int main() { volatile uintptr_t a = (uintptr_t)&g[5]; std::printf("%d\n", neg == -a); }
