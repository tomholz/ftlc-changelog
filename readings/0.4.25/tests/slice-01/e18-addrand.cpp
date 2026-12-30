#include <cstdint>
#include <cstdio>
char pad = 1, g[200] = {1};
constexpr uintptr_t down = (uintptr_t)&g[77] & ~uintptr_t(63);
int main() { volatile uintptr_t a = (uintptr_t)&g[77]; std::printf("%d\n", down == (a & ~uintptr_t(63))); }
