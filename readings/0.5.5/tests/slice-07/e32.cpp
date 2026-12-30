#include <cstdint>
#include <cstdio>
alignas(8192) char zero[100];
alignas(8192) static int counters[4];
int main() {
    counters[1] = zero[2] = 1;
    std::printf("%d %d\n", int(reinterpret_cast<std::uintptr_t>(zero) % 8192), int(reinterpret_cast<std::uintptr_t>(counters) % 8192));
}
