#include <cstdint>
#include <cstdio>
alignas(8192) int big[4] = {1, 2, 3, 4};
int main() { std::printf("%d %d\n", int(reinterpret_cast<std::uintptr_t>(big) % 8192), big[2]); }
